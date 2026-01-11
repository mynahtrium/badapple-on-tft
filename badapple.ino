// Bad Apple 24 FPS - ESP32 + ILI9341
// Resolution: 96x72 with 2x Scaling (Result 192x144)
// Baud: 500,000 (Max Stability Mode)

#include <TFT_eSPI.h>

TFT_eSPI tft = TFT_eSPI();

// Source video dimensions
#define V_WIDTH 96
#define V_HEIGHT 72
#define FRAME_SIZE (V_WIDTH * V_HEIGHT / 8) // 864 bytes

// Display dimensions
#define D_WIDTH 320
#define D_HEIGHT 240

// Scale factor
#define SCALE 2

// Resulting Visual dimensions: 192x144
#define S_WIDTH (V_WIDTH * SCALE)
#define S_HEIGHT (V_HEIGHT * SCALE)

// Centering offsets
#define X_OFF ((D_WIDTH - S_WIDTH) / 2)   // (320-192)/2 = 64
#define Y_OFF ((D_HEIGHT - S_HEIGHT) / 2) // (240-144)/2 = 48

uint8_t frameBuffer[FRAME_SIZE];
uint16_t rowBuffer[S_WIDTH];

const char header[] = "FRAME";

void setup() {
  tft.init();
  tft.setRotation(1);
  tft.fillScreen(TFT_BLACK);

  tft.setTextColor(TFT_WHITE, TFT_BLACK);
  tft.setTextSize(2);
  tft.setCursor(20, 100);
  tft.println("24 FPS Max Stable...");

  Serial.begin(500000);
  Serial.setTimeout(1000);

  // Handshake
  while (true) {
    if (Serial.available() > 0) {
      String msg = Serial.readStringUntil('\n');
      if (msg.indexOf("PING") >= 0) {
        Serial.println("READY");
        break;
      }
    }
    delay(10);
  }

  tft.fillScreen(TFT_BLACK);
  tft.drawRect(X_OFF - 1, Y_OFF - 1, S_WIDTH + 2, S_HEIGHT + 2, TFT_DARKGREY);
}

void loop() {
  if (Serial.available() >= 5) {
    if (Serial.find((char *)header)) {
      size_t read = Serial.readBytes(frameBuffer, FRAME_SIZE);

      if (read == FRAME_SIZE) {
        tft.startWrite();

        for (int y = 0; y < V_HEIGHT; y++) {
          uint8_t *srcRow = &frameBuffer[y * (V_WIDTH / 8)];
          int pixelIdx = 0;

          for (int i = 0; i < V_WIDTH / 8; i++) {
            uint8_t b = srcRow[i];
            for (int bit = 7; bit >= 0; bit--) {
              uint16_t color = (b & (1 << bit)) ? TFT_WHITE : TFT_BLACK;
              rowBuffer[pixelIdx++] = color;
              rowBuffer[pixelIdx++] = color;
            }
          }

          tft.setAddrWindow(X_OFF, Y_OFF + (y * SCALE), S_WIDTH, SCALE);
          tft.pushPixels(rowBuffer, S_WIDTH); // First scanline
          tft.pushPixels(rowBuffer, S_WIDTH); // Second scanline
        }

        tft.endWrite();
      }
    }
  }
}
