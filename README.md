# HandSight

**HandSight** is an assistive sensory system designed for **blind and visually impaired users**.  
The system captures visual information and translates it into **touch-based feedback**, enabling non-visual spatial perception through active exploration.

---

## ♿ Purpose

HandSight bridges the gap between vision and perception by converting visual intensity information into **touch-based feedback**.  
The user explores a scene through touch, while the system provides corresponding **vibratory feedback**, allowing perception of visual structures via non-visual modalities.

---

## 🧠 Concept

HandSight follows a **sensory substitution** approach:

- Vision → Image processing
- Touch → Active exploration
- Feedback → Vibratory perception

The user interacts via touch on a screen, while the system conveys the underlying visual information through **vibration**.

---

## 🧩 System Architecture

Camera (Visual Scene)
↓
JPEG Capture
↓
Grayscale Conversion
↓
Downscaling
↓
Sharpness Selection (Laplacian Variance)
↓
Histogram Normalization
↓
Touch-Based Local Sampling
↓
Discrete Intensity Encoding
↓
PWM Output
↓
Vibratory Feedback

---

## 🛠️ Hardware

- **ESP32-S3 CAM development board**
- Camera module (compatible with ESP32-S3)
- 320×240 TFT touchscreen (used for touch-based exploration)
- Push button (scene capture)
- Vibration motor (LRA or similar) for tactile feedback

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
- Human–machine interfaces
- Educational tactile systems

---

## ⚠️ Disclaimer

HandSight is an experimental assistive technology prototype and is not intended to replace certified mobility or navigation aids.

---

## 📄 License

MIT License

