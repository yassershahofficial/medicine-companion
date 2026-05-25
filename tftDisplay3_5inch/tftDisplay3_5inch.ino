#include <Arduino_GFX_Library.h>

#define BLACK 0x0000
#define WHITE 0xFFFF

// ---------------- SPI BUS (your custom pins) ----------------
Arduino_DataBus *bus = new Arduino_ESP32SPI(
    4,   // DC  -> GPIO 4
    33,  // CS  -> GPIO 33
    13,  // SCK -> GPIO 13
    32,  // MOSI-> GPIO 32
    GFX_NOT_DEFINED // MISO (not used)
);

// ---------------- DISPLAY DRIVER_ST7796 ----------------
Arduino_GFX *gfx = new Arduino_ST7796(
    bus,
    5,    // RST -> GPIO 5
    1,    // rotation
    false,
    320,
    480
);

// ---------------- DISPLAY DRIVER ILI9488 ----------------
//Arduino_GFX *gfx = new Arduino_ILI9488(
//    bus,
//    5,   // RST
//    1,   // rotation
//    true // IPS mode (keep true for now)
//);

// ---------------- DISPLAY DRIVER ST7789 ----------------
//Arduino_GFX *gfx = new Arduino_ST7789(
//    bus,
//    5,
//    1,
//    true,
//    320,
//    480
//);

// ---------------- BACKLIGHT ----------------
#define TFT_BL 15

void setup()
{
    pinMode(TFT_BL, OUTPUT);
    digitalWrite(TFT_BL, HIGH);

    gfx->begin();
    gfx->fillScreen(0x0000);
    gfx->drawBitmap(50, 50, img, 16, 16, 0xFFFF);
    
//    gfx->setRotation(2);
//    gfx->fillScreen(BLACK);
//
//    gfx->setCursor(20, 20);
//    gfx->setTextColor(WHITE);
//    gfx->println("HELLO TFT");
}

void loop()
{
//    gfx->fillScreen(0xF800); // RED
//    delay(5000);
//    gfx->fillScreen(0x07E0); // GREEN
//    delay(5000);
//    gfx->fillScreen(0x001F); // BLUE
//    delay(5000);
}
