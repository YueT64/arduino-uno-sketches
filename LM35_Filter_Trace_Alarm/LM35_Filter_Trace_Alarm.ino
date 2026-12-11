const int buzzerPin = 5;
const float threshold_1 = 28.7;
const float threshold_2 = 27.0;
const int red = 9;
const int green = 10;
const int blue = 11;

void setup() {
  Serial.begin(9600);
  pinMode(buzzerPin, OUTPUT);
  pinMode(red, OUTPUT);
  pinMode(green, OUTPUT);
  pinMode(blue, OUTPUT);
}

void loop() {
  const int sampleCount = 10;
  const unsigned long sampleInterval = 10;
  const float degreesPerCount = 500.0 / 1024.0;

  int readings[sampleCount];
  long sum = 0;
  int highest = 0;
  int lowest = 1023;
  unsigned long batchStart = millis();

  for (int i = 0; i < sampleCount; i++) {
    // 在本组开始后的 0、10、20……90 毫秒采样。
    unsigned long sampleOffset = i * sampleInterval;
    while (millis() - batchStart < sampleOffset) {
      delay(1);
    }

    int reading = analogRead(A2);
    readings[i] = reading;
    sum = sum + reading;

    if (reading > highest) {
      highest = reading;
    }
    if (reading < lowest) {
      lowest = reading;
    }
  }

  // 去掉一个最高值和一个最低值，对剩下的 8 个求平均。
  float averageReading = (sum - highest - lowest) / 8.0;
  float temperature = averageReading * degreesPerCount;

  if (temperature > threshold_1) {
    tone(5, 262, 200);  // 哆，响 200 毫秒
    delay(230);         // 等 230 毫秒，给下一个音留 30 毫秒空隙

    tone(5, 330, 200);  // 咪
    delay(230);

    tone(5, 392, 400);  // 嗦，响 400 毫秒
    delay(430);;
    digitalWrite(red, HIGH);
    digitalWrite(green, LOW);
    digitalWrite(blue, LOW);
  } else if (temperature >= threshold_2) {
    noTone(buzzerPin);
    digitalWrite(red, HIGH);
    digitalWrite(green, HIGH);
    digitalWrite(blue, LOW);
  } else {
    noTone(buzzerPin);
    digitalWrite(red, LOW);
    digitalWrite(green, HIGH);
    digitalWrite(blue, LOW);
  }

  // 先打印 10 个采样温度，打印完 Avg 才换行。
  for (int i = 0; i < sampleCount; i++) {
    Serial.print("T");
    Serial.print(i * sampleInterval);
    Serial.print("ms:");
    Serial.print(readings[i] * degreesPerCount, 1);
    Serial.print('\t');
  }
  Serial.print("Avg:");
  Serial.println(temperature, 1);

  // 从本组开始算满 500 毫秒，再进入下一组。
  unsigned long elapsed = millis() - batchStart;
  if (elapsed < 500) {
    delay(500 - elapsed);
  }
}