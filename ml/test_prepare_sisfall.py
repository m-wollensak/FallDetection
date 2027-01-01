import numpy as np

from prepare_sisfall import (TEST, VAL, WINDOW, convert, find_impact, get_label,
                             get_trial_name, load_raw, process_file)


def make_raw(seconds):
    # person standing still, 1 g on the y axis
    raw = np.zeros((seconds * 200, 9), dtype=int)
    raw[:, 1] = -256
    return raw


def save_raw(path, raw):
    path.parent.mkdir(exist_ok=True)
    with open(path, "w") as f:
        for row in raw:
            f.write(", ".join(str(v) for v in row) + ";\n")


def test_load_raw(tmp_path):
    raw = np.arange(-45, 45).reshape(10, 9)
    path = tmp_path / "SA01" / "D01_SA01_R01.txt"
    save_raw(path, raw)
    assert (load_raw(path) == raw).all()


def test_wrong_subject_in_filename(tmp_path):
    assert get_trial_name(tmp_path / "SA15" / "D17_SE15_R01.txt") == "D17_SA15_R01"


def test_convert():
    raw = make_raw(4)
    raw[:, 3] = 1437
    signal = convert(raw)
    assert signal.shape == (200, 6)
    assert np.allclose(signal[:, 1], -1, atol=0.01)
    assert np.allclose(signal[:, 3], 99.97, atol=0.01)


def test_lowpass():
    # 45 Hz would show up as 5 Hz without the filter
    raw = make_raw(4)
    t = np.arange(800) / 200
    raw[:, 0] = 1000 * np.sin(2 * np.pi * 45 * t)
    assert np.abs(convert(raw)[20:-20, 0]).max() < 0.05


def test_clipping():
    raw = make_raw(4)
    raw[:, 0] = 4500
    raw[:, 3] = 32767
    signal = convert(raw)
    assert np.allclose(signal[:, 0], 16)
    assert np.allclose(signal[:, 3], 2000)


def test_find_impact():
    signal = np.zeros((600, 6))
    signal[:, 1] = -1
    signal[100, 1] = -7  # hard step
    signal[400:420:2, 0] = 5
    signal[401:420:2, 0] = -5
    signal[410, 0] = 6.5
    assert find_impact(signal) == 410


def test_labels():
    assert get_label(0, None) == 0
    assert get_label(197, 400) == 0
    assert get_label(198, 400) is None  # too close to the fall
    assert get_label(297, 400) is None
    assert get_label(298, 400) == 1
    assert get_label(375, 400) == 1
    assert get_label(376, 400) is None
    assert get_label(500, 400) is None  # lying on the ground


def test_process_file(tmp_path):
    raw = make_raw(15)
    raw[1600:1610, 0] = 1500
    raw[1610:1620, 0] = -1500

    fall = tmp_path / "SA01" / "F01_SA01_R01.txt"
    save_raw(fall, raw)
    name, windows, labels, starts = process_file(fall)
    assert name == "F01_SA01_R01"
    assert len(windows) == len(labels) == len(starts)
    assert 0 in labels and 1 in labels
    for window, label in zip(windows, labels):
        assert window.shape == (WINDOW, 6)
        assert (np.abs(window[:, 0]).max() > 3) == (label == 1)

    adl = tmp_path / "SA01" / "D01_SA01_R01.txt"
    save_raw(adl, raw)
    assert set(process_file(adl)[2]) == {0}


def test_split():
    assert not set(VAL) & set(TEST)
