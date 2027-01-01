# Converts the raw SisFall files to labelled 50 Hz windows
# usage: python ml/prepare_sisfall.py --raw <path to SisFall_dataset>

import argparse
import json
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

import numpy as np
from scipy.signal import resample_poly

RAW_HZ = 200
HZ = 50  # same as on the BMI270

ACC_SCALE = 32 / 8192      # ADXL345, +-16 g, 13 bit
GYRO_SCALE = 1 / 14.375    # ITG3200 datasheet (formula in the SisFall readme is too small)

WINDOW = 128  # 2.56 s
STRIDE = 32

VAL = ["SA01", "SA13", "SA14", "SA19", "SE09", "SE13"]
TEST = ["SA02", "SA07", "SA17", "SA20", "SA23", "SE10", "SE11", "SE15"]


def get_split(subject):
    if subject in VAL:
        return "val"
    if subject in TEST:
        return "test"
    return "train"


def get_trial_name(path):
    # subject from the folder, because 5 files in SA15 are named SE15
    activity, _, rep = path.stem.split("_")
    return activity + "_" + path.parent.name + "_" + rep


def load_raw(path):
    text = path.read_text().replace(" ", "").replace("\n", "")
    values = text.strip(";").replace(";", ",").split(",")
    return np.array(values, dtype=int).reshape(-1, 9)


def convert(raw):
    acc = raw[:, 0:3] * ACC_SCALE
    gyro = raw[:, 3:6] * GYRO_SCALE

    # includes the low pass filter (decimate() changes the amplitude by 1 %)
    acc = resample_poly(acc, 1, RAW_HZ // HZ, axis=0, padtype="edge")
    gyro = resample_poly(gyro, 1, RAW_HZ // HZ, axis=0, padtype="edge")

    # limits of the BMI270
    acc = np.clip(acc, -16, 16)
    gyro = np.clip(gyro, -2000, 2000)
    return np.hstack([acc, gyro]).astype(np.float32)


def find_impact(signal):
    acc = signal[:, 0:3].astype(float)

    # look for the second with the most movement first, the highest peak alone
    # is sometimes just a step (jogging in F05)
    var = [acc[i:i + HZ].var(axis=0).sum() for i in range(len(acc) - HZ + 1)]
    start = int(np.argmax(var))

    magnitude = np.linalg.norm(acc[start:start + HZ], axis=1)
    return start + int(np.argmax(magnitude))


def get_label(start, impact):
    """1 = fall, 0 = no fall, None = don't use this window"""
    end = start + WINDOW
    if impact is None:
        return 0
    if start <= impact - 25 and end > impact + 25:  # 0.5 s before and after the impact
        return 1
    if end <= impact - 75:  # at least 1.5 s before the impact
        return 0
    return None


def process_file(path):
    name = get_trial_name(path)
    signal = convert(load_raw(path))
    impact = find_impact(signal) if name.startswith("F") else None

    windows, labels, starts = [], [], []
    for start in range(0, len(signal) - WINDOW + 1, STRIDE):
        label = get_label(start, impact)
        if label is not None:
            windows.append(signal[start:start + WINDOW])
            labels.append(label)
            starts.append(start)
    return name, windows, labels, starts


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--raw", required=True, help="folder with SA01 ... SE15")
    parser.add_argument("--out", default=Path(__file__).parent / "data")
    args = parser.parse_args()

    files = sorted(Path(args.raw).glob("S*/*_R*.txt"))
    if not files:
        parser.error("no SisFall files found in " + args.raw)

    out = Path(args.out)
    out.mkdir(parents=True, exist_ok=True)

    data = {s: {"X": [], "y": [], "trial": [], "start": []} for s in ["train", "val", "test"]}
    with ProcessPoolExecutor() as pool:
        for name, windows, labels, starts in pool.map(process_file, files, chunksize=32):
            d = data[get_split(name.split("_")[1])]
            d["X"] += windows
            d["y"] += labels
            d["trial"] += [name] * len(labels)
            d["start"] += starts

    meta = {"hz": HZ, "window": WINDOW, "stride": STRIDE}
    for split, d in data.items():
        X = np.array(d["X"])
        y = np.array(d["y"], dtype=np.int8)
        np.savez(out / (split + ".npz"), X=X, y=y, trial=d["trial"], start=d["start"])
        print(split, X.shape, "falls:", (y == 1).sum(), "no falls:", (y == 0).sum())

        if split == "train":  # only from the training data
            meta["mean"] = X.mean(axis=(0, 1), dtype=float).tolist()
            meta["std"] = X.std(axis=(0, 1), dtype=float).tolist()

    with open(out / "meta.json", "w") as f:
        json.dump(meta, f, indent=2)


if __name__ == "__main__":
    main()
