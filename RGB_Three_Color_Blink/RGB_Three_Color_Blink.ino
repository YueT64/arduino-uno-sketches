const int led1 = 9;   
const int led2 = 11;
const int led3 = 10;  

void setup() {
  pinMode(led1, OUTPUT);
  pinMode(led2, OUTPUT);
  pinMode(led3, OUTPUT);
}

void loop() {
  for (int i = 0; i < 10; i++) {
    digitalWrite(led1, HIGH);
    delay(300);
    digitalWrite(led1, LOW);
    delay(400);
  }

  for (int i = 0; i < 10; i++) {
    digitalWrite(led2, HIGH);
    delay(300);
    digitalWrite(led2, LOW);
    delay(400);
  }
  for (int i = 0; i < 10; i++) {
    digitalWrite(led3, HIGH);
    delay(300);
    digitalWrite(led3, LOW);
    delay(400);
  }
}