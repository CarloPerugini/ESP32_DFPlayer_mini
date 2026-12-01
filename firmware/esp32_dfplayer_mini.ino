# ESP32 DFPlayer Mini firmware

#include <HardwareSerial.h>
#include <DFRobotDFPlayerMini.h>

namespace {
constexpr uint8_t kDfRxPin = 16;
constexpr uint8_t kDfTxPin = 17;
constexpr uint8_t kPowerLedPin = 25;
constexpr uint8_t kActivityLedPin = 26;

struct TrackButton {
  uint8_t gpio;
  uint8_t track;
};

constexpr TrackButton kButtons[] = {
  {4, 1}, {5, 2}, {13, 3}, {14, 4}, {18, 5},
  {19, 6}, {21, 7}, {22, 8}, {23, 9}, {27, 10}
};

HardwareSerial dfPlayerSerial(2);
DFRobotDFPlayerMini dfPlayer;

bool buttonPressed(uint8_t gpio) {
  if (digitalRead(gpio) != LOW) {
    return false;
  }

  delay(25);
  if (digitalRead(gpio) != LOW) {
    return false;
  }

  while (digitalRead(gpio) == LOW) {
    delay(5);
  }

  return true;
}
}

void setup() {
  Serial.begin(115200);

  pinMode(kPowerLedPin, OUTPUT);
  pinMode(kActivityLedPin, OUTPUT);
  digitalWrite(kPowerLedPin, HIGH);
  digitalWrite(kActivityLedPin, LOW);

  for (const TrackButton& button : kButtons) {
    pinMode(button.gpio, INPUT_PULLUP);
  }

  dfPlayerSerial.begin(9600, SERIAL_8N1, kDfRxPin, kDfTxPin);

  Serial.println("Starting DFPlayer Mini...");
  if (!dfPlayer.begin(dfPlayerSerial, false)) {
    Serial.println("DFPlayer initialization failed");
    for (;;) {
      digitalWrite(kActivityLedPin, !digitalRead(kActivityLedPin));
      delay(200);
    }
  }

  dfPlayer.volume(20);
  dfPlayer.outputDevice(DFPLAYER_DEVICE_SD);
  dfPlayer.EQ(DFPLAYER_EQ_NORMAL);

  Serial.println("Ready");
}

void loop() {
  for (const TrackButton& button : kButtons) {
    if (!buttonPressed(button.gpio)) {
      continue;
    }

    Serial.printf("Playing MP3 %u\n", button.track);
    dfPlayer.playMp3Folder(button.track);

    digitalWrite(kActivityLedPin, HIGH);
    delay(100);
    digitalWrite(kActivityLedPin, LOW);
  }

  if (dfPlayer.available()) {
    uint8_t type = dfPlayer.readType();
    int value = dfPlayer.read();

    if (type == DFPlayerPlayFinished) {
      Serial.printf("Playback finished: %d\n", value);
    }
  }

  delay(10);
}
