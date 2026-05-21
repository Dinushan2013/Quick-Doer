#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// LCD setup
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Button pins
const int btn1 = 2;
const int btn2 = 3;
const int btn3 = 4;
const int btn4 = 5;
const int btn5 = 6;

// Buzzer pin
const int buzzer = 8;

// Timer variables
unsigned long questionStartTime;
const int questionTime = 12; // 12 seconds

// Game variables
int num1;
int num2;
int correctAnswer;

int option1;
int option2;
int option3;
int option4;
int option5;

int correctButton;

int score = 0;

void setup() {

  lcd.init();
  lcd.backlight();

  // Button setup
  pinMode(btn1, INPUT_PULLUP);
  pinMode(btn2, INPUT_PULLUP);
  pinMode(btn3, INPUT_PULLUP);
  pinMode(btn4, INPUT_PULLUP);
  pinMode(btn5, INPUT_PULLUP);

  // Buzzer setup
  pinMode(buzzer, OUTPUT);

  // Random generator
  randomSeed(analogRead(A0));

  // Welcome screen
  lcd.clear();

  lcd.setCursor(0,0);
  lcd.print(" QUICK DOER ");

  lcd.setCursor(0,1);
  lcd.print("Starting...");

  // Startup beep
  tone(buzzer, 1000);
  delay(300);
  noTone(buzzer);

  delay(2000);

  generateQuestion();
}

void loop() {

  // Remaining time
  int remainingTime = questionTime -
                      ((millis() - questionStartTime) / 1000);

  // Display timer
  lcd.setCursor(13,0);
  lcd.print(remainingTime);
  lcd.print(" ");

  // Time Over
  if(remainingTime <= 0) {

    lcd.clear();

    lcd.setCursor(0,0);
    lcd.print(" TIME OVER! ");

    // Decrease score
    score--;

    // Prevent negative score
    if(score < 0) {
      score = 0;
    }

    lcd.setCursor(0,1);
    lcd.print("Score:");
    lcd.print(score);

    // Timeout buzzer
    tone(buzzer, 400);
    delay(1000);
    noTone(buzzer);

    delay(1500);

    generateQuestion();
  }

  // Button checks
  if(digitalRead(btn1) == LOW) {
    checkAnswer(1);
  }

  if(digitalRead(btn2) == LOW) {
    checkAnswer(2);
  }

  if(digitalRead(btn3) == LOW) {
    checkAnswer(3);
  }

  if(digitalRead(btn4) == LOW) {
    checkAnswer(4);
  }

  if(digitalRead(btn5) == LOW) {
    checkAnswer(5);
  }
}

// ----------------------------
// Generate Question
// ----------------------------
void generateQuestion() {

  num1 = random(1, 20);
  num2 = random(1, 20);

  correctAnswer = num1 + num2;

  // Random correct button
  correctButton = random(1, 6);

  // Generate wrong answers
  option1 = correctAnswer + random(-5, 6);
  option2 = correctAnswer + random(-5, 6);
  option3 = correctAnswer + random(-5, 6);
  option4 = correctAnswer + random(-5, 6);
  option5 = correctAnswer + random(-5, 6);

  // Avoid same correct answer
  if(option1 == correctAnswer) option1 += 1;
  if(option2 == correctAnswer) option2 += 2;
  if(option3 == correctAnswer) option3 += 3;
  if(option4 == correctAnswer) option4 += 4;
  if(option5 == correctAnswer) option5 += 5;

  // Put correct answer randomly
  switch(correctButton) {

    case 1:
      option1 = correctAnswer;
      break;

    case 2:
      option2 = correctAnswer;
      break;

    case 3:
      option3 = correctAnswer;
      break;

    case 4:
      option4 = correctAnswer;
      break;

    case 5:
      option5 = correctAnswer;
      break;
  }

  // Start timer
  questionStartTime = millis();

  showQuestion();
}

// ----------------------------
// Show Question
// ----------------------------
void showQuestion() {

  lcd.clear();

  lcd.setCursor(0,0);
  lcd.print(num1);
  lcd.print("+");
  lcd.print(num2);
  lcd.print("=?");

  lcd.setCursor(10,0);
  lcd.print("S:");
  lcd.print(score);

  lcd.setCursor(0,1);
  lcd.print("1:");
  lcd.print(option1);

  lcd.print(" 2:");
  lcd.print(option2);

  delay(2500);

  lcd.clear();

  lcd.setCursor(0,0);
  lcd.print("3:");
  lcd.print(option3);

  lcd.print(" 4:");
  lcd.print(option4);

  lcd.setCursor(0,1);
  lcd.print("5:");
  lcd.print(option5);
}

// ----------------------------
// Check Answer
// ----------------------------
void checkAnswer(int answer) {

  lcd.clear();

  // CORRECT ANSWER
  if(answer == correctButton) {

    score++;

    // Show Excellent message every 50 score
    if(score % 50 == 0) {

      lcd.setCursor(0,0);
      lcd.print(" EXCELLENT! ");

      lcd.setCursor(0,1);
      lcd.print("Score:");
      lcd.print(score);

      // Special beep
      tone(buzzer, 1500);
      delay(1000);
      noTone(buzzer);

      delay(2000);
    }
    else {

      lcd.setCursor(0,0);
      lcd.print(" Well Done! ");

      lcd.setCursor(0,1);
      lcd.print("Score:");
      lcd.print(score);

      // Happy beep
      tone(buzzer, 1200);
      delay(300);
      noTone(buzzer);

      delay(1500);
    }
  }

  // WRONG ANSWER
  else {

    score--;

    // Prevent negative score
    if(score < 0) {
      score = 0;
    }

    lcd.setCursor(0,0);
    lcd.print("You Are Wrong");

    lcd.setCursor(0,1);
    lcd.print("Score:");
    lcd.print(score);

    // Wrong buzzer
    tone(buzzer, 300);
    delay(2000);
    noTone(buzzer);

    delay(1000);
  }

  // Wait until button release
  while(digitalRead(btn1) == LOW ||
        digitalRead(btn2) == LOW ||
        digitalRead(btn3) == LOW ||
        digitalRead(btn4) == LOW ||
        digitalRead(btn5) == LOW);

  delay(200);

  generateQuestion();
}