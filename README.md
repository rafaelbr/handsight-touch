# HandSight

**HandSight** is an open-source project aimed at improving accessibility for **blind and visually impaired users**. 
The system captures visual information and translates it into **touch-based feedback**, enabling non-visual spatial perception through active exploration.

A **HandSight visual perception simulation** is available at:  
https://rafaelbr.github.io/handsight/  
On this page, you can **test images** and see how HandSight converts visual information into **tactile perception**.

---

## ♿ Purpose

HandSight converts visual intensity information into **touch-based feedback**, helping users perceive scenes non-visually.  
The user explores a scene through touch, while the system provides corresponding **vibratory feedback**, allowing perception of visual structures via non-visual modalities.

---

## 👁️ From Vision to Touch

The comparison below illustrates how a visual scene is transformed into a perceptible representation by the system, and how finger-based and stylus-based interaction methods influence the resulting perceptual resolution.

<table>
  <tr>
    <td align="center">
      <img src="images/scene_original.png" width="250" alt="Original visual scene"/><br>
      <b>Original Scene</b>
    </td>
    <td align="center">
      <img src="images/scene_finger.png" width="250" alt="HandSight finger-based exploration"/><br>
      <b>HandSight – Finger Exploration</b>
    </td>
    <td align="center">
      <img src="images/scene_stylus.png" width="250" alt="HandSight stylus-based exploration"/><br>
      <b>HandSight – Stylus Exploration</b>
    </td>
  </tr>
</table>

In both HandSight representations, visual intensity is mapped into discrete levels that are accessed through touch and conveyed via vibratory feedback.  
The stylus-based interaction provides higher spatial precision, resulting in a more detailed perceptual representation.

Explore how visual scenes are transformed into tactile representations. You can **test your own images using the Handsight HTML simulation** at:  
https://rafaelbr.github.io/handsight/
> Note: The HandSight output is a conceptual visualization intended to illustrate the information accessible through touch and vibration, not a direct visual experience.

---

## 🧠 Concept

HandSight follows a **sensory substitution** approach:

- Vision → Image processing
- Touch → Active exploration
- Feedback → Vibratory perception

The user interacts via touch on a screen, while the system conveys the underlying visual information through **vibration**.

---

## ⚙️ How HandSight Works

1. The camera captures the visual scene when the user presses the capture button.
2. The frame is converted to grayscale, downscaled, and the sharpness of the frame is automatically verified using Laplacian variance. If the image is not sharp enough, the system automatically captures new frames until the sharpest one is found.
3. Histogram normalization is calculated on the processed image to ensure consistent intensity levels across the scene, and to compensate for very bright or very dark images.
4. The user touches the screen to explore local regions of the scene.
5. The system samples the touched area and encodes the intensity into discrete levels, taking into account the size of the touch region (kernel) and the number of grayscale levels defined in the program.
6. Hardware PWM output drives the vibration motor, providing tactile feedback proportional to the local intensity.

---

## 🚀 Applications

- Assistive technology for blind users
- Sensory substitution research
- Educational tactile systems

---

## 🛠️ Hardware

- **ESP32-S3 CAM development board**
- Display module TFT LCD 2.4” ILI9341 with touchscreen (used for touch-based exploration)
- Push button (scene capture)
- Vibration motor for tactile feedback

---

## 🔌 Pinout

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

## ⚠️ Disclaimer

HandSight is an experimental assistive technology prototype.

---

## 📄 License

This project is licensed under the **MIT License**. See the [LICENSE](LICENSE) file for details.
