#define PUMP_1 11
#define MOTOR_DIR 2
#define MOTOR_STEP 3

char incomingByte;

int type = 0;

int length = 0;

int interval;

int i = 0;
int j = 0;

void setup() {
  Serial.begin(9600);

  pinMode(MOTOR_DIR, OUTPUT);
  pinMode(MOTOR_STEP, OUTPUT);
  digitalWrite(MOTOR_DIR, LOW);
  digitalWrite(MOTOR_STEP, LOW);


  pinMode(PUMP_1, OUTPUT);
}

void loop() {

  if (Serial.available() > 0) {

    String command = Serial.readStringUntil('\n'); 

    command.trim(); 

    length = command.length();

    if (length > 0) {
      type = command.substring(0, 1).toInt();

      interval = command.substring(2, length).toInt();

    }
  }

  if (type > 0) {
    while (i < 1000) {
      digitalWrite(MOTOR_STEP, HIGH);
      delayMicroseconds(2500);

      digitalWrite(MOTOR_STEP, LOW);
      delayMicroseconds(2500);
      i++;
    }

    digitalWrite(MOTOR_DIR, HIGH);

    while (j < 1000) {

      digitalWrite(MOTOR_STEP, HIGH);
      delayMicroseconds(2500);

      digitalWrite(MOTOR_STEP, LOW);
      delayMicroseconds(2500);
      j++;
    }
  }

  switch (type) {
    case 0:
      digitalWrite(PUMP_1, HIGH);
      break;
    case 1:
      //digitalWrite(GREEN_LED, HIGH);
      delay(interval);
      type = 0;
      break;
    case 2:
      digitalWrite(PUMP_1, LOW);
      delay(interval);
      type = 0;
      break;
  }

  i = 0;
  j = 0;

}