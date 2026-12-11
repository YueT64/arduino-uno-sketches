const int buzzerPin = 5;
const float threshold_1 = 29.0;
const float threshold_2=27.0;
const int red=9;
const int green=10;
const int blue = 11;

float readTemperature() {
  const int sampleCount = 10;
  long sum = 0;
  int highest = 0;
  int lowest = 1023;

  for (int i = 0; i < sampleCount; i++) {
    int reading = analogRead(A2);
    sum = sum + reading;

    if (reading > highest) {
      highest = reading;
    }
    if (reading < lowest) {
      lowest = reading;
    }

    if (i < sampleCount - 1) {
      delay(10);
    }
  }

  // 从总和里减掉最高和最低的读数，再除以剩下的个数。
  float average = (sum - highest - lowest) / (sampleCount - 2.0);
  float voltage = average * 5.0 / 1024.0;
  return voltage * 100.0;
}
void setup() {
  Serial.begin(9600);
  pinMode(buzzerPin, OUTPUT);
  pinMode(red,OUTPUT);
  pinMode(blue,OUTPUT);
  pinMode(green,OUTPUT);
  
}

void loop() {
  float temperature = readTemperature();

  Serial.print("Temp: ");
  Serial.print(temperature, 1);
  Serial.println(" C");

  if (temperature > threshold_1) {
  // 大于 30 °C：红灯，响。
  tone(buzzerPin, 2000);
  digitalWrite(red, HIGH);
  digitalWrite(green, LOW);
  digitalWrite(blue, LOW);
  } else if (temperature >= threshold_2) {
    // 25 到 30 °C（含两端）：红绿同亮，显示黄色，停响。
    noTone(buzzerPin);
    digitalWrite(red, HIGH);
    digitalWrite(green, HIGH);
    digitalWrite(blue, LOW);
  } else {
    // 低于 25 °C：绿灯，停响。
    noTone(buzzerPin);
    digitalWrite(red, LOW);
    digitalWrite(green, HIGH);
    digitalWrite(blue, LOW);
  }

  delay(400);
}