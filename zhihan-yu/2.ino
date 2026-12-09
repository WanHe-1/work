
#include <Wire.h>
#include <PN532_I2C.h>
#include <PN532.h>

PN532_I2C pn532i2c(Wire);
PN532 nfc(pn532i2c);

#define OUTPUT_PIN 9

uint8_t correctUID[] = {
  0x0A, 0x98, 0x65, 0x9D
};

const uint8_t correctUIDLength = 4;

void setup() {
  Serial.begin(9600);

  pinMode(OUTPUT_PIN, OUTPUT);
  digitalWrite(OUTPUT_PIN, LOW);

  Wire.begin();
  Wire.setClock(100000);

  nfc.begin();

  uint32_t version = nfc.getFirmwareVersion();

  if (!version) {
    Serial.println("PN532 初始化失败！");
    while (1) {
      digitalWrite(OUTPUT_PIN, LOW);
    }
  }

  nfc.SAMConfig();
  Serial.println(" NFC...");
}

void loop() {
  uint8_t uid[7];
  uint8_t uidLength;

  bool success = nfc.readPassiveTargetID(
    PN532_MIFARE_ISO14443A,
    uid,
    &uidLength,
    300
  );

  if (success) {

    bool validCard = false;

    // 判断 UID 长度
    if (uidLength == correctUIDLength) {
      validCard = true;

      // 逐字节比较 UID
      for (uint8_t i = 0; i < uidLength; i++) {
        if (uid[i] != correctUID[i]) {
          validCard = false;
          break;
        }
      }
    }

    if (validCard) {
      digitalWrite(OUTPUT_PIN, HIGH);
      Serial.println("1");
    } 
    else {
      digitalWrite(OUTPUT_PIN, LOW);
      Serial.println("2");
    }

  } else {
    // 没有检测到卡片
    digitalWrite(OUTPUT_PIN, LOW);
  }
}
