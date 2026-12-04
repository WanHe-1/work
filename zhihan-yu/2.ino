
#include <Wire.h>
#include <PN532_I2C.h>
#include <PN532.h>

PN532_I2C pn532i2c(Wire);
PN532 nfc(pn532i2c);

#define OUTPUT_PIN 9

// 指定卡片 UID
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

  Serial.println("正在初始化 PN532...");

  nfc.begin();

  uint32_t version = nfc.getFirmwareVersion();

  if (!version) {
    Serial.println("PN532 初始化失败！");
    while (1) {
      digitalWrite(OUTPUT_PIN, LOW);
    }
  }

  nfc.SAMConfig();

  Serial.println("PN532 初始化成功！");
  Serial.println("等待 NFC 卡片...");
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

  bool validCard = false;

  if (success) {
    // 判断 UID 是否完全匹配
    if (uidLength == correctUIDLength) {
      validCard = true;

      for (uint8_t i = 0; i < uidLength; i++) {
        if (uid[i] != correctUID[i]) {
          validCard = false;
          break;
        }
      }
    }

    if (validCard) {
      digitalWrite(OUTPUT_PIN, HIGH);
      Serial.println("正确卡片！D9 = HIGH");
    } else {
      digitalWrite(OUTPUT_PIN, LOW);
      Serial.println("错误卡片！D9 = LOW");
    }

  } else {
    // 没有检测到卡片
    digitalWrite(OUTPUT_PIN, LOW);
  }
}
