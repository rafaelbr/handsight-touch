/******************************************************************************
 * HandSight – an assistive system translating visual information into touch-based feedback
 * 
 * Author: Rafael Galvão Barros
 * Year: 2026
 * Platform: ESP32-S3 CAM
 * 
 * Description:
 *   Captures visual information and translates it into touch-based feedback
 *   (vibration) on a TFT touchscreen for blind or visually impaired users.
 *
 * License: MIT License
 ******************************************************************************/

#include "esp_camera.h"
#include "img_converters.h"
#include <TFT_eSPI.h>

TFT_eSPI tft;

// =============================================================
// SYSTEM CONFIGURATION
// =============================================================

/* Display resolution */
const int TFT_W = 320;
const int TFT_H = 240;

/* User input */
#define BUTTON_PIN 1

/* PWM output (brightness / power control) */
#define BRIGHTNESS_PIN 42
#define BRIGHTNESS_PWM_FREQ 5000
#define BRIGHTNESS_PWM_RES  8
#define BRIGHTNESS_MIN_OUTPUT 30

/* Image analysis parameters */
#define NUM_LEVELS 10
#define MAX_CAPTURE_TRIES 5
#define MIN_FOCUS_SCORE 150.0

// =============================================================
// DEBUG VISUALIZATION (OVERLAYS ONLY)
// =============================================================

/*
 * Enables on-screen debug overlays.
 * This flag does not affect system logic.
 */
#define DEBUG_VISUAL 0   // 0 = disabled | 1 = enabled

#if DEBUG_VISUAL
  #define DBG(x) x
#else
  #define DBG(x)
#endif

// =============================================================
// GLOBAL STATE
// =============================================================

/* Image buffers (PSRAM) */
uint8_t *grayImg = nullptr;        // Full-resolution grayscale image
uint8_t *scaledGRAY = nullptr;     // Downscaled grayscale image (TFT size)

/* Original capture resolution */
int origW = 0, origH = 0;

/* Touch input */
uint16_t touchX = 0, touchY = 0;
bool touchDetected = false;

/* Analysis results */
uint8_t currentLevel = 1;
float focusScore = 0;

/* Button state */
bool lastButtonState = HIGH;

/* Histogram data */
int imgHist[256];
uint8_t imgMin = 0;
uint8_t imgMax = 255;

// =============================================================
// COLOR CONVERSION
// =============================================================

/* Converts 24-bit RGB to RGB565 */
uint16_t rgb888_to_rgb565(uint8_t r, uint8_t g, uint8_t b) {
    return ((r & 0xF8) << 8) | ((g & 0xFC) << 3) | (b >> 3);
}

// =============================================================
// PROCESSING STATUS INDICATOR
// =============================================================

/* Displays a small visual marker during processing */
void processingIndicator() {
    tft.fillRect(300, 10, 10, 10, TFT_RED);
}

// =============================================================
// IMAGE SHARPNESS METRIC (LAPLACIAN VARIANCE)
// =============================================================

/*
 * Computes a focus metric based on the variance of the Laplacian.
 * Higher values indicate sharper images.
 */
float blurScoreLaplacian(uint8_t *img, int w, int h) {
    long sum = 0, sumSq = 0;
    int count = 0;

    for (int y = 1; y < h - 1; y++) {
        for (int x = 1; x < w - 1; x++) {
            int i = y * w + x;
            int lap = -img[i-w] - img[i-1] + 4*img[i]
                      - img[i+1] - img[i+w];
            sum += lap;
            sumSq += lap * lap;
            count++;
        }
    }

    float mean = (float)sum / count;
    return (float)sumSq / count - mean * mean;
}

// =============================================================
// TFT INITIALIZATION
// =============================================================

void initTFT() {
    tft.init();
    tft.setRotation(1);
    tft.fillScreen(TFT_BLACK);
    tft.setTextSize(2);

    /* Touch calibration parameters */
    uint16_t calData[5] = { 236, 3563, 277, 3567, 1 };
    tft.setTouch(calData);
}

// =============================================================
// CAMERA INITIALIZATION
// =============================================================

bool initCamera() {
    camera_config_t config;

    config.ledc_channel = LEDC_CHANNEL_0;
    config.ledc_timer   = LEDC_TIMER_0;

    config.pin_pwdn  = -1;
    config.pin_reset = -1;
    config.pin_xclk  = 15;
    config.pin_pclk  = 13;
    config.pin_vsync = 6;
    config.pin_href  = 7;
    config.pin_sscb_sda = 4;
    config.pin_sscb_scl = 5;

    config.pin_d0 = 11;
    config.pin_d1 = 9;
    config.pin_d2 = 8;
    config.pin_d3 = 10;
    config.pin_d4 = 12;
    config.pin_d5 = 18;
    config.pin_d6 = 17;
    config.pin_d7 = 16;

    config.xclk_freq_hz = 20000000;
    config.pixel_format = PIXFORMAT_JPEG;
    config.frame_size   = FRAMESIZE_XGA;
    config.jpeg_quality = 10;
    config.fb_count     = 1;

    return esp_camera_init(&config) == ESP_OK;
}

/* Captures a single frame and updates original resolution */
camera_fb_t* captureFrame() {
    camera_fb_t *fb = esp_camera_fb_get();
    if (!fb) return nullptr;

    origW = fb->width;
    origH = fb->height;
    return fb;
}

// =============================================================
// IMAGE CONVERSION AND SCALING
// =============================================================

/*
 * Converts a JPEG frame to grayscale.
 * Allocates image buffers in PSRAM.
 */
bool jpegToGray(camera_fb_t *fb) {
    if (grayImg) free(grayImg);
    if (scaledGRAY) free(scaledGRAY);

    grayImg = (uint8_t*)ps_malloc(origW * origH);
    scaledGRAY = (uint8_t*)ps_malloc(TFT_W * TFT_H);
    uint8_t *rgb = (uint8_t*)ps_malloc(origW * origH * 3);

    if (!grayImg || !scaledGRAY || !rgb) return false;

    fmt2rgb888(fb->buf, fb->len, PIXFORMAT_JPEG, rgb);

    /* Luma-based grayscale conversion */
    for (int i = 0; i < origW * origH; i++)
        grayImg[i] = (77*rgb[i*3] + 150*rgb[i*3+1] + 29*rgb[i*3+2]) >> 8;

    free(rgb);
    return true;
}

/* Nearest-neighbor grayscale scaling */
void scaleGray(uint8_t *src, int ow, int oh,
               uint8_t *dst, int dw, int dh) {
    float xr = (float)ow / dw;
    float yr = (float)oh / dh;

    for (int y = 0; y < dh; y++)
        for (int x = 0; x < dw; x++)
            dst[y*dw+x] = src[(int)(y*yr)*ow + (int)(x*xr)];
}

/* Displays a grayscale image on the TFT */
void showGray(uint8_t *img) {
    tft.startWrite();
    tft.setAddrWindow(0, 0, TFT_W, TFT_H);

    for (int i = 0; i < TFT_W * TFT_H; i++)
        tft.pushColor(rgb888_to_rgb565(img[i], img[i], img[i]));

    tft.endWrite();
}

// =============================================================
// HISTOGRAM ANALYSIS
// =============================================================

/*
 * Computes histogram and dynamic intensity range.
 * Used for relative normalization.
 */
void computeImageHistogramMinMax(uint8_t *img, int w, int h) {
    memset(imgHist, 0, sizeof(imgHist));
    imgMin = 255;
    imgMax = 0;

    for (int i = 0; i < w * h; i++) {
        uint8_t p = img[i];
        imgHist[p]++;
        if (p < imgMin) imgMin = p;
        if (p > imgMax) imgMax = p;
    }

    if (imgMax <= imgMin) imgMax = imgMin + 1;
}

// =============================================================
// LOCAL REGION ANALYSIS
// =============================================================

/* Computes the mean intensity of a square region */
uint8_t regionMean(uint8_t *img, int w, int h, int cx, int cy, int size) {
    int r = size / 2;
    uint32_t sum = 0;
    int count = 0;

    for (int y = max(0, cy - r); y <= min(h - 1, cy + r); y++)
        for (int x = max(0, cx - r); x <= min(w - 1, cx + r); x++) {
            sum += img[y*w + x];
            count++;
        }

    return sum / count;
}

/* Maps a mean intensity value to a discrete level */
uint8_t levelFromMean(uint8_t mean) {
    float step = (float)(imgMax - imgMin) / NUM_LEVELS;
    int level = (mean - imgMin) / step + 1;
    return constrain(level, 1, NUM_LEVELS);
}

// =============================================================
// TOUCH HANDLING
// =============================================================

void readTouch() {
    touchDetected = tft.getTouch(&touchX, &touchY);
}

/* Performs local analysis at the touch position */
void handleTouchAnalysis() {
    if (!touchDetected) return;

    uint8_t mean = regionMean(scaledGRAY, TFT_W, TFT_H, touchX, touchY, 12);
    currentLevel = levelFromMean(mean);

    DBG( tft.drawCircle(touchX, touchY, 5, TFT_RED); )
}

// =============================================================
// PWM OUTPUT CONTROL
// =============================================================

void handleBrightnessOutput() {
    if (!touchDetected) {
        ledcWrite(BRIGHTNESS_PIN, 0);
        return;
    }

    ledcWrite(BRIGHTNESS_PIN,
        map(currentLevel, 1, NUM_LEVELS,
            BRIGHTNESS_MIN_OUTPUT, 255));
}

// =============================================================
// IMAGE CAPTURE WITH AUTO-RETRY
// =============================================================

/*
 * Captures multiple frames and keeps the sharpest one
 * according to the Laplacian focus metric.
 */
void captureNewImageAutoRetry() {
    float bestScore = -1;
    uint8_t *bestImg = nullptr;

    for (int i = 0; i < MAX_CAPTURE_TRIES; i++) {
        processingIndicator();

        camera_fb_t *fb = captureFrame();
        if (!fb) continue;

        jpegToGray(fb);
        esp_camera_fb_return(fb);

        scaleGray(grayImg, origW, origH, scaledGRAY, TFT_W, TFT_H);

        float s = blurScoreLaplacian(scaledGRAY, TFT_W, TFT_H);

        if (s > bestScore) {
            bestScore = s;
            if (!bestImg)
                bestImg = (uint8_t*)ps_malloc(TFT_W * TFT_H);
            memcpy(bestImg, scaledGRAY, TFT_W * TFT_H);
        }

        if (s >= MIN_FOCUS_SCORE) break;
        delay(150);
    }

    if (bestImg) {
        memcpy(scaledGRAY, bestImg, TFT_W * TFT_H);
        free(bestImg);
    }

    showGray(scaledGRAY);
    computeImageHistogramMinMax(scaledGRAY, TFT_W, TFT_H);
    focusScore = bestScore;
}

// =============================================================
// BUTTON HANDLING
// =============================================================

void handleButton() {
    bool state = digitalRead(BUTTON_PIN);
    if (state == LOW && lastButtonState == HIGH)
        captureNewImageAutoRetry();
    lastButtonState = state;
}

// =============================================================
// MAIN APPLICATION
// =============================================================

void setup() {
    Serial.begin(115200);
    pinMode(BUTTON_PIN, INPUT_PULLUP);

    ledcAttach(BRIGHTNESS_PIN,
               BRIGHTNESS_PWM_FREQ,
               BRIGHTNESS_PWM_RES);

    initTFT();
    initCamera();

    delay(1000);

    camera_fb_t *fb = captureFrame();
    if (fb) esp_camera_fb_return(fb);

    captureNewImageAutoRetry();
}

void loop() {
    readTouch();
    handleTouchAnalysis();
    handleButton();
    handleBrightnessOutput();
    delay(50);
}
