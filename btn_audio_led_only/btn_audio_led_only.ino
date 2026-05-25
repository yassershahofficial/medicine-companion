#include <Arduino.h>
#include <LittleFS.h>

#include "AudioFileSourceLittleFS.h"
#include "AudioGeneratorMP3.h"
#include "AudioOutputI2S.h"

// ---------------- BUTTON ----------------
#define BUTTON_PIN 14
bool lastButtonState = HIGH;

// ---------------- LEDS ----------------
#define LED1 16
#define LED2 17
#define LED3 18
#define LED4 19
#define LED5 21
#define LED6 22
#define LED7 23

int leds[] = {LED1, LED2, LED3, LED4, LED5, LED6, LED7};

// ---------------- DELAY CONTROL ----------------
unsigned long releaseTime = 0;
bool waitToPlay = false;

// ---------------- MAX98357A PINS ----------------
#define I2S_DOUT 25
#define I2S_LRC 26
#define I2S_BCLK 27

// ---------------- AUDIO ----------------
AudioGeneratorMP3 *mp3 = nullptr;
AudioFileSourceLittleFS *mp3File = nullptr;
AudioOutputI2S *audioOut = nullptr;


// =========================================
// STOP MP3
// =========================================
void stopMP3() {

  if (mp3) {
    if (mp3->isRunning())
      mp3->stop();

    delete mp3;
    mp3 = nullptr;
  }

  if (mp3File) {
    delete mp3File;
    mp3File = nullptr;
  }
}


// =========================================
// PLAY MP3
// =========================================
void playOpenMP3() {

  stopMP3();

  if (!LittleFS.exists("/open.mp3")) {
    Serial.println("ERROR: MP3 missing");
    return;
  }

  mp3File = new AudioFileSourceLittleFS("/open.mp3");
  mp3 = new AudioGeneratorMP3();

  if (!mp3->begin(mp3File, audioOut)) {

    Serial.println("MP3 failed");
    stopMP3();

  } else {

    Serial.println("Playing sound");
  }
}


// =========================================
// AUDIO LOOP
// =========================================
void handleMP3() {

  if (mp3 && mp3->isRunning()) {

    if (!mp3->loop()) {

      Serial.println("Finished");
      stopMP3();
    }
  }
}


// =========================================
// LED CONTROL
// =========================================
void setAllLED(bool state) {

  for (int i = 0; i < 7; i++) {
    digitalWrite(leds[i], state);
  }
}


// =========================================
// BUTTON
// =========================================
void handleButton() {

  bool currentState =
      digitalRead(BUTTON_PIN);


  // Button pressed (LOW)
  if (currentState == LOW) {

    setAllLED(HIGH);

  } else {

    setAllLED(LOW);
  }


  // Detect release
  if (lastButtonState == LOW &&
      currentState == HIGH) {

    Serial.println(
      "Released");

    releaseTime =
      millis();

    waitToPlay =
      true;

    Serial.println(
      "Waiting 5 sec");
  }

  lastButtonState =
      currentState;
}


// =========================================
// DELAYED PLAY
// =========================================
void handleDelayedPlay() {

  if (waitToPlay &&
      millis() - releaseTime >= 5000) {

    waitToPlay = false;

    playOpenMP3();
  }
}


// =========================================
// SETUP
// =========================================
void setup() {

  Serial.begin(115200);
  delay(2000);

  pinMode(
    BUTTON_PIN,
    INPUT_PULLUP
  );


  // LED setup
  for (int i=0;i<7;i++) {

    pinMode(
      leds[i],
      OUTPUT
    );

    digitalWrite(
      leds[i],
      LOW
    );
  }


  if (!LittleFS.begin(true)) {

    Serial.println(
      "LittleFS fail"
    );

    return;
  }


  audioOut =
    new AudioOutputI2S();

  audioOut->SetPinout(
      I2S_BCLK,
      I2S_LRC,
      I2S_DOUT
  );

  audioOut->SetGain(1.0);
  audioOut->SetOutputModeMono(true);

  Serial.println("Ready");

  playOpenMP3();
}


// =========================================
// LOOP
// =========================================
void loop() {

  handleMP3();

  handleButton();

  handleDelayedPlay();
}
