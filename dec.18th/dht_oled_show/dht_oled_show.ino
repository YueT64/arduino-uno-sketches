#include <DHT.h>
#include <Wire.h>
#include <U8x8lib.h>

U8X8_SSD1306_128X64_NONAME_HW_I2C oled(U8X8_PIN_NONE);

DHT dht(4, DHT11);
unsigned long lastRead = 0;

void setup() {
  Serial.begin(9600);
  dht.begin();
  oled.setI2CAddress(0x3C * 2);  // U8x8 使用 8 位地址
  oled.begin();                 // 初始化并清屏
  oled.setFont(u8x8_font_chroma48medium8_r);  // 8×8 字体

  oled.drawString(0, 0, "Light:");
  oled.drawString(0, 2, "Temp:  ...");
  oled.drawString(0, 4, "Humi:  ...");
}

void loop() {
  // 取 5 次平均，减少光照读数跳动
  int sum = 0;
  for (int i = 0; i < 5; i++) {
    sum += analogRead(A1);
    delay(2);
  }
  int light = sum / 5;
  oled.setCursor(7, 0);
  oled.print(light);
  oled.print("   ");  // 擦掉上次多余的数字

  // DHT11 每两秒读一次，等待期间光照仍然刷新
  if (millis() - lastRead >= 1000) {
    lastRead = millis();
    float t = dht.readTemperature();
    float h = dht.readHumidity();

    if (isnan(t) || isnan(h)) {
      oled.drawString(7, 2, "ERR     ");
      oled.drawString(7, 4, "ERR     ");
      Serial.println("Check DHT11 on D4");
    } else {
      oled.setCursor(7, 2);
      oled.print(t, 1);
      oled.print(" C  ");
      oled.setCursor(7, 4);
      oled.print(h, 1);
      oled.print(" %  ");

      Serial.print("Light=");
      Serial.print(light);
      Serial.print("  T=");
      Serial.print(t, 1);
      Serial.print(" C  RH=");
      Serial.print(h, 1);
      Serial.println(" %");
    }
  }
  delay(50);
}
