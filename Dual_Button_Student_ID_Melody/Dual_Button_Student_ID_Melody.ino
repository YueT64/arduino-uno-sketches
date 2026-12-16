const int SW1 = 2;
const int SW2 = 3;
const int buzzer = 5;

// 数字0到9对应的频率
int music[] = {196, 262, 294, 330, 349, 392, 440, 494, 523, 587};

// 公开版使用两组示例数字。可在本地替换为自己的学号，每组 10 位。
int student1[] = {1,2,3,4,5,6,7,8,9,0};
int student2[] = {1,2,3,4,5,6,7,0,9,0};

void setup() {
  pinMode(SW1, INPUT);
  pinMode(SW2, INPUT);
  pinMode(buzzer, OUTPUT);

  Serial.begin(9600);
}

void loop() {

  // 按下SW1播放学号1
  if (digitalRead(SW1) == LOW) {
    delay(10);

    if (digitalRead(SW1) == LOW) {

      Serial.print("SW1: ");

      for (int i = 0; i < 10; i++) {
        int number = student1[i];

        Serial.print(number);
        tone(buzzer, music[number]);
        delay(300);
        noTone(buzzer);
        delay(100);
      }

      Serial.println();
      while (digitalRead(SW1) == LOW) {
        delay(1);
      }
    }
  }

  // 按下SW2播放学号2
  if (digitalRead(SW2) == LOW) {
    delay(10);

    if (digitalRead(SW2) == LOW) {

      Serial.print("SW2: ");

      for (int i = 0; i < 10; i++) {
        int number = student2[i];

        Serial.print(number);
        tone(buzzer, music[number]);
        delay(300);
        noTone(buzzer);
        delay(100);
      }

      Serial.println();
      while (digitalRead(SW2) == LOW) {
        delay(1);
      }
    }
  }
}