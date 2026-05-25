#include <Arduino.h>
#include <LittleFS.h>

#include "AudioFileSourceLittleFS.h"
#include "AudioGeneratorMP3.h"
#include "AudioOutputI2S.h"

// ---------------- BUTTON ----------------
#define BUTTON_PIN 14

bool lastButtonState = HIGH;

// ---------------- DELAY CONTROL ----------------
unsigned long releaseTime = 0;
bool waitToPlay = false;

// ---------------- MAX98357A PINS ----------------
#define I2S_DOUT 25
#define I2S_LRC  26
#define I2S_BCLK 27

// ---------------- AUDIO ----------------
AudioGeneratorMP3 *mp3 = nullptr;
AudioFileSourceLittleFS *mp3File = nullptr;
AudioOutputI2S *audioOut = nullptr;

// ---------------- STOP MP3 ----------------
void stopMP3() {
  if (mp3) {
    if (mp3->isRunning()) mp3->stop();
    delete mp3;
    mp3 = nullptr;
  }

  if (mp3File) {
    delete mp3File;
    mp3File = nullptr;
  }
}

// ---------------- PLAY MP3 ----------------
void playOpenMP3() {
  stopMP3();

  if (!LittleFS.exists("/open.mp3")) {
    Serial.println("ERROR: /open.mp3 not found!");
    return;
  }

  mp3File = new AudioFileSourceLittleFS("/open.mp3");
  mp3 = new AudioGeneratorMP3();

  if (!mp3->begin(mp3File, audioOut)) {
    Serial.println("ERROR: MP3 failed to start");
    stopMP3();
  } else {
    Serial.println("Playing /open.mp3");
  }
}

// ---------------- AUDIO LOOP ----------------
void handleMP3() {
  if (mp3 && mp3->isRunning()) {
    if (!mp3->loop()) {
      Serial.println("MP3 finished");
      stopMP3();
    }
  }
}

// ---------------- BUTTON ----------------
void handleButton() {
  bool currentState = digitalRead(BUTTON_PIN);

  Serial.print("GPIO14 state: ");
  Serial.println(currentState);

  // detect RELEASE (LOW → HIGH)
  if (lastButtonState == LOW && currentState == HIGH) {
    Serial.println(">>> RELEASE DETECTED");

    releaseTime = millis();
    waitToPlay = true;

    Serial.println(">>> Waiting 5 seconds...");
  }

  lastButtonState = currentState;
}

// ---------------- DELAY HANDLER ----------------
void handleDelayedPlay() {
  if (waitToPlay && millis() - releaseTime >= 5000) {
    waitToPlay = false;

    Serial.println(">>> 5 seconds passed → PLAYING SOUND");
    playOpenMP3();
  }
}

// ---------------- SETUP ----------------
void setup() {
  Serial.begin(115200);
  delay(2000);

  pinMode(BUTTON_PIN, INPUT_PULLUP);

  if (!LittleFS.begin(true)) {
    Serial.println("LittleFS mount failed!");
    return;
  }

  audioOut = new AudioOutputI2S();
  audioOut->SetPinout(I2S_BCLK, I2S_LRC, I2S_DOUT);
  audioOut->SetGain(1.0);
  audioOut->SetOutputModeMono(true);

  Serial.println("System ready");

  // test once
  playOpenMP3();
}

// ---------------- LOOP ----------------
void loop() {
  handleMP3();
  handleButton();
  handleDelayedPlay();
}
