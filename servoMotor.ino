// Motor A (Right motor) - MX1508 IN1 / IN2
#define A1 9  // Connect to Arduino pin 9
#define A2 6  // Connect to Arduino pin 6

// Motor B (Left motor) - MX1508 IN3 / IN4
#define B1 5  // Connect to Arduino pin 5
#define B2 3  // Connect to Arduino pin 3

// Function prototypes
void Full_speed_forward(void);
void Full_speed_backward(void);
void From_0_to_100_forward(void);
void From_100_to_0_backward(void);
void brake(void);

void setup() {
  Serial.begin(9600);
  pinMode(A1, OUTPUT);
  pinMode(A2, OUTPUT);
  pinMode(B1, OUTPUT);
  pinMode(B2, OUTPUT);
  brake();
}

void loop() {
  Full_speed_forward();
  brake();
  delay(1000);

  Full_speed_backward();
  brake();
  delay(1000);

  From_0_to_100_forward();
  brake();
  delay(1000);

  From_100_to_0_backward();
  brake();
  delay(1000);
}

void Full_speed_forward(void) {
  Serial.println("Full speed forward");
  analogWrite(A1, 255);
  digitalWrite(A2, LOW);
  analogWrite(B1, 255);
  digitalWrite(B2, LOW);
  delay(2000);
}

void Full_speed_backward(void) {
  Serial.println("Full speed backward");
  digitalWrite(A1, LOW);
  analogWrite(A2, 255);
  digitalWrite(B1, LOW);
  analogWrite(B2, 255);
  delay(2000);
}

void From_0_to_100_forward(void) {
  Serial.println("Ramp 0 to 100% forward");
  digitalWrite(A2, LOW);
  digitalWrite(B2, LOW);
  for (int duty = 0; duty <= 255; duty++) {
    analogWrite(A1, duty);
    analogWrite(B1, duty);
    delay(15);
  }
  delay(1000);
}

void From_100_to_0_backward(void) {
  Serial.println("Ramp 100% to 0 backward");
  digitalWrite(A1, LOW);
  digitalWrite(B1, LOW);
  for (int duty = 255; duty >= 0; duty--) {
    analogWrite(A2, duty);
    analogWrite(B2, duty);
    delay(15);
  }
  delay(1000);
}

void brake(void) {
  Serial.println("Brake");
  digitalWrite(A1, HIGH);
  digitalWrite(A2, HIGH);
  digitalWrite(B1, HIGH);
  digitalWrite(B2, HIGH);
  delay(500);
}