# FallDetection - Project for the UniTrento course "Embedded Software for the Internet of Things" (group 4)

## Description

## 1. What is needed to run the project?
### 1.1 Dataset:
The SisFall dataset is a dataset for fall detection, which was published in 2017 by Angela Sucerquia, José D. López, and Jesús F. Vargas-Bonilla. The Dataset captures movement data using a waist-worn device (with two accelerometers and a gyroscope), operating at a sampling rate of 200 Hz.

Dataset Key Details
- Participants: 38 volunteers, divided into 23 young adults (aged 19–30) and 15 older individuals (aged 60–75).
- Activities & Falls: Includes 19 types of activities of daily living (ADLs) and 15 types of falls.

#### 1.1.1 Where to find the dataset?
How to download the dataset "SisFall":
- (1) Community Mirror Github: [Github](https://github.com/BIng2325/SisFall/releases)
- (2) HuggingFace Mirror: [HuggingFace](https://huggingface.co/datasets/abys7315/Sisfall_Dataset) 
- (3) Original Paper (the dataset isn't online anymore): [Paper](https://pmc.ncbi.nlm.nih.gov/articles/PMC5298771/) 

#### 1.2 How to prepare the dataset

Download the dataset, unzip it and run our script on it:

```
pip install -r ml/requirements.txt
python ml/prepare_sisfall.py --raw <path to SisFall_dataset>
```

This takes about 30 seconds and creates `train.npz`, `val.npz` and `test.npz` in `ml/data` (about 260 MB, so we don't commit them). The mean and std for the normalization are saved in `meta.json`. The tests can be run with `python -m pytest ml`.

What the script does:

(1) Unit Conversion
* The raw files only contain sensor counts, so we convert them to $g$ and °/s. A person standing still should then have around 1 $g$ [see an example here](images/example_fall_and_adl.png).
* For the gyroscope we use the value from the ITG3200 datasheet (14.375 counts per °/s). The formula in the SisFall readme gives values that are too small, we noticed this when we compared the rotation with the direction of gravity.
* Watch out: 5 files in the folder `SA15` are named `SE15` by mistake, so we take the subject from the folder name.

(2) Downsampling to 50 Hz
* SisFall was recorded with 200 Hz, but we run our sensor at 50 Hz. We apply a low-pass filter and then keep every 4th sample.
* The filter makes the peak of an impact a bit smaller, so thresholds should be chosen with the 50 Hz data.
* Everything above ±16 $g$ and ±2000 °/s is cut off, because our sensor can't measure more than that.

(3) Train / Validation / Test Split
* We split by person and not by recording (24 train, 6 validation, 8 test). Otherwise the model could just learn how a certain person moves.
* The mean and std are only calculated from the training data.
* One problem is that SE06 is the only older person who did the falls, and SE06 is in our training set. So we can't really say how well the detection works for older people.

(4) Windows and Labels
* We cut the recordings into windows of 128 samples (2.56 s). A new window starts every 32 samples, so they overlap.
* To find the impact, we look for the second with the most movement and take the highest peak in it. Just taking the highest peak didn't always work, for example when the person was jogging before the fall.
* A window is a fall (1) if the impact is inside, with at least 0.5 s before and after it. ADL windows are 0, and so are windows from before the fall (at least 1.5 s before the impact).
* We don't use the other windows of the fall recordings, because they only show a part of the fall or the person already lying on the ground.


### 1.2 Software requirements:

### 1.3 Hardware requirements:
Just the Ardunino Nano 33 BLE Sense. It has a build-on sensor which accelorometer and gyroscope. 

## 2. Project Layout
### 2.1 Config File:
(1) Configuration of the Sensor: [const uint8_t bmi270_config_file[]](https://github.com/boschsensortec/BMI270_SensorAPI/blob/master/bmi270.c)

## 3. How to build, burn and run the project?

## 4. User Guide:

## 5. Links to powerpoint presentation and to Youtube Video:
### Video:

### Presentation:

## 6. Team Members:
- Mykhailo Lisohorov
- Sigurd Vingelsgaard
- Thanh Nguyen
- Michael Wollensak
