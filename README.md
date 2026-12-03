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

(1) Unit Conversion
* Convert raw sensor counts into physical units ($g$ for acceleration).
* Verify expected sample counts per trial and confirm resting acceleration magnitude sits at **~1.0 $g$** (e.g., verified in `F01_SA01_R01.csv` with a ~13.8 $g$ fall peak and `D01_SA01_R01.csv` with ~0.63–2.02 $g$ ADL range) [see an example here](images/example_fall_and_adl.png).

(2) Downsampling to 50 Hz (to match Arduino's sensor specifications)
* Apply a low-pass filter before decimation (`scipy.signal.decimate(..., 4, axis=0, zero_phase=True)`) to reduce 200 Hz recordings to **50 Hz** without aliasing or attenuating brief fall impact spikes.

(3) Subject-Wise Train / Validation / Test Split
* Group recordings by **subject ID** (`SAxx` / `SExx`) rather than splitting randomly by window or trial. This is important that our model learns fall dynamics rather than individual movement styles (would predict the person then).
* Hold out a fixed **Test set** (~6–8 subjects) and **Validation set** (~5–6 subjects) using stratified group splitting (`StratifiedGroupKFold`), ensuring fall trials are present in every split and fitting normalization scalers strictly on the training set.

(4) Windowing & Hardware Alignment *(#TODO and currently in Progress)*
* Slice time series into fixed-length overlapping windows after splitting and assign consistent impact labels.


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
