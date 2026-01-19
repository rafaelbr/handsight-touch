## TFT_eSPI Library Configuration

HandSight uses the **TFT_eSPI library** to drive the 320×240 touchscreen on the ESP32-S3 CAM.

The main configuration file is `User_Setup.h`.

> **Important:** For the **ESP32-S3 CAM**, the HSPI port must be enabled by adding or uncommenting:  
> ```cpp
> #define USE_HSPI_PORT
> ```  
> This is required because the ESP32-S3 CAM needs HSPI for the TFT display.  
> On the standard ESP32-CAM, this is not necessary.

On Windows, the library is typically located at:  
Documents\Arduino\libraries\TFT_eSPI

Note: Modifications to `User_Setup.h` should be made carefully, as they directly affect the display initialization and touchscreen functionality.
