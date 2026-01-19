# HandSight

**HandSight** is an assistive sensory system designed for **blind and visually impaired users**.  
The system captures visual information and translates it into **touch-based feedback**, enabling non-visual spatial perception through active exploration.

---

## Contents
- [Purpose](#purpose)
- [From Vision to Touch](#from-vision-to-touch)
- [Concept](#concept)
- [System Architecture](#system-architecture)
- [Hardware](#hardware)
- [Pinout](#pinout)
- [Key Features](#key-features)
- [Interaction Model](#interaction-model)
- [Memory Management](#memory-management)
- [Applications](#applications)
- [Disclaimer](#disclaimer)
- [License](#license)
- [Contributing](#contributing--get-involved)

---

## ♿ Purpose

HandSight converts visual intensity information into **touch-based feedback**, helping users perceive scenes non-visually.  
The user explores a scene through touch, while the system provides corresponding **vibratory feedback**, allowing perception of visual structures via non-visual modalities.

---

## 👁️ From Vision to Touch

The comparison below illustrates how a visual scene is transformed into a perceptible representation by the system, and how finger-based and stylus-based interaction methods influence the resulting perceptual resolution.

### Original Visual Scene
![Original Scene](images/scene_original.jpg)

### HandSight – Finger-Based Exploration
![HandSight Finger Exploration](images/scene_finger.png)

### HandSight – Stylus-Based Exploration
![HandSight Stylus Exploration](images/scene_stylus.png)

In both HandSight representations, visual intensity is mapped into discrete levels that are accessed through touch and conveyed via vibratory feedback.  
The stylus-based interaction provides higher spatial precision, resulting in a more detailed perceptual representation.

> Note: The HandSight output is a conceptual visualization intended to illustrate the information accessible through touch and vibration, not a direct visual experience.

---

## 🧠 Concept

HandSight follows a **sensory substitution** approach:

- Vision → Image processing
- Touch → Active exploration
- Feedback → Vibratory perception

The user interacts via touch on a screen, while the system conveys the underlying visual information through **vibration**.

---

## 🧩 System Architecture

1.	Camera (Visual Scene)
2.	JPEG Capture
3.	Grayscale Conversion
4.	Downscaling
5.	Sharpness Selection (Laplacian Variance)
6.	Histogram Normalization
7.	Touch-Based Local Sampling
8.	Discrete Intensity Encoding
9.	PWM Output
10.	Vibratory Feedback

---

## 🛠️ Hardware

- **ESP32-S3 CAM development board**
- Display module TFT LCD 2.4” ILI9341 with touchscreen (used for touch-based exploration)
- Push button (scene capture)
- Vibration motor for tactile feedback

---

## 🔌 HandSight Pinout

The following diagram shows the pinout configuration used in the HandSight prototype, including the ESP32-S3 CAM, TFT touchscreen, pushbutton, and vibration output.

| **Component**       | **Pin Name** | **GPIO / Connection** |
| ------------------- | ------------ | --------------------- |
| **TFT LCD + Touch** | SDI (MOSI)   | 38                    |
|                     | SDO (MISO)   | 40                    |
|                     | SCK          | 39                    |
|                     | CS           | 21                    |
|                     | DC           | 47                    |
|                     | RESET        | 3.3V                  |
|                     | LED          | 3.3V                  |
|                     | T_CS         | 41                    |
|                     | T_CLK        | 39                    |
|                     | T_DIN        | 38                    |
|                     | T_DO         | 40                    |
|                     | T_IRQ        | —                     |
|                     | GND          | GND                   |
| **Push Button**     | Button Input | 1                     |
|                     | GND          | GND                   |
| **Vibration Motor** | PWM Output   | 42                    |
|                     | GND          | GND                   |

> **Note:**  
> - The SPI bus is shared between the TFT display and the touchscreen.  
> - The pushbutton is configured with an internal pull-up resistor.  
> - If the vibration motor draws more current than the ESP32-S3 GPIO can safely supply, an external driver should be used to prevent damage.

---

## ⚙️ Key Features

- Automatic sharpest-frame selection
- Real-time grayscale processing
- Dynamic intensity normalization
- Touch-based spatial probing
- Discrete intensity levels
- Hardware PWM output for vibration
- Optimized for embedded performance

---

## 🖐️ Interaction Model

1. The user touches the screen to explore the scene
2. HandSight reads the touched region and computes its visual intensity
3. The system provides **vibratory feedback** proportional to the local intensity

---

## 🧠 Memory Management

- Image buffers allocated in PSRAM
- Temporary RGB buffers freed immediately
- Processing performed on downscaled images

---

## 🚀 Applications

- Assistive technology for blind users
- Sensory substitution research
- Educational tactile systems

---

## ⚠️ Disclaimer

HandSight is an experimental assistive technology prototype.

---

## 📄 License

MIT License

---

## 🤝 Contributing / Get Involved

HandSight is an open-source project aimed at improving accessibility for blind and visually impaired users.  

We welcome contributions, improvements, and ideas from the community. Whether it's:

- Helping spread awareness of the project
- Optimizing the touch-based feedback system  
- Enhancing the camera processing algorithms  
- Improving the hardware design  

Your contributions will help make HandSight more effective, accessible, and versatile.  

If you want to contribute:

1. Fork this repository  
2. Make your changes in a separate branch  
3. Submit a pull request with a clear description of your improvements  

By collaborating, you are helping advance assistive technology and making HandSight available to people who need it.
