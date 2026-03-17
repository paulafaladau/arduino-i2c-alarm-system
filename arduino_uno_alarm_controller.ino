#include <LiquidCrystal_I2C.h>
#include <Wire.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

// ===== BUZZER =====
const int buzzerPin = A0;

// ===== PIN-uri =====
String storedPIN = "1234";
String backupPIN = "6789";
String masterPIN = "0000";
String inputCode = "";

// ===== CONTORI =====
int wrongAttempts = 0;
int backupWrongAttempts = 0;
int hintUses = 0;

// ===== STARE =====
bool isArmed = false;
bool exitDelayActive = false;
bool backupRequired = false;
bool waitingForI2CPin = true;

unsigned long exitStartTime;
const int exitDelay = 10000;
int lastDisplayedSeconds = -1;

// ===== BEEP =====
void successBeep() {
  tone(buzzerPin, 1500); delay(200); noTone(buzzerPin);
  delay(80);
  tone(buzzerPin, 2000); delay(200); noTone(buzzerPin);
}

void alarmBeep() {
  for (int i = 0; i < 10; i++) {
    tone(buzzerPin, 2200);
    delay(200);
    noTone(buzzerPin);
    delay(100);
  }
}

// ===== INDICII =====
String generateHint(String code) {
  String h = "";
  for (char c : code) {
    if (c == '1') h += "* ";
    if (c == '2') h += "@@ ";
    if (c == '3') h += "$$$ ";
    if (c == '4') h += "**** ";
  }
  return h;
}

String fakeHint() {
  return "@@ **** * $$$";
}

void animatedHint(String hint) {
  lcd.clear();
  lcd.print("Hint:");
  lcd.setCursor(0,1);
  for (char c : hint) {
    lcd.print(c);
    delay(120);
  }
}

// ===== I2C =====
void checkI2CPIN() {
  if (!waitingForI2CPin) return;

  Wire.requestFrom(8, 4);
  if (Wire.available() == 4) {
    inputCode = "";
    while (Wire.available()) {
      char c = Wire.read();
      if (isDigit(c)) inputCode += c;
    }

    if (inputCode.length() == 4) {
      waitingForI2CPin = false;

      lcd.clear();
      lcd.print("I2C PIN:");
      lcd.setCursor(0,1);
      lcd.print(inputCode);
      delay(500);

      checkPIN();
    }
  }
}

// ===== LOGICA PIN =====
void checkPIN() {

  // MASTER
  if (inputCode == masterPIN) {
    backupRequired = false;
    wrongAttempts = 0;
    backupWrongAttempts = 0;

    lcd.clear();
    lcd.print("MASTER UNLOCK");
    successBeep();
    delay(1500);

    lcd.clear();
    lcd.print("Waiting PIN...");
    waitingForI2CPin = true;
    return;
  }

  // BACKUP MODE
  if (backupRequired) {
    if (inputCode == backupPIN) {
      backupRequired = false;
      wrongAttempts = 0;
      backupWrongAttempts = 0;

      lcd.clear();
      lcd.print("BACKUP OK");
      successBeep();
      delay(800);

      animatedHint(generateHint(storedPIN));
      delay(1500);
    } else {
      backupWrongAttempts++;
      lcd.clear();
      lcd.print("BAD BACKUP!");

      if (backupWrongAttempts >= 2) {
        animatedHint(fakeHint());
        backupRequired = false;
      }
      delay(1500);
    }

    lcd.clear();
    lcd.print("Waiting PIN...");
    waitingForI2CPin = true;
    return;
  }

  // PIN CORECT
  if (inputCode == storedPIN) {
    wrongAttempts = 0;
    successBeep();

    if (isArmed) {
      isArmed = false;
      lcd.clear();
      lcd.print("DISARMED");
      delay(1500);
      lcd.clear();
      lcd.print("Waiting PIN...");
      waitingForI2CPin = true;
    } else {
      lcd.clear();
      lcd.print("Arming...");
      exitDelayActive = true;
      exitStartTime = millis();
    }
    return;
  }

  // PIN BACKUP CA INDICIU
  if (inputCode == backupPIN) {
    hintUses++;
    animatedHint(hintUses <= 2 ? generateHint(storedPIN) : fakeHint());
    delay(1500);
    lcd.clear();
    lcd.print("Waiting PIN...");
    waitingForI2CPin = true;
    return;
  }

  // PIN GREȘIT
wrongAttempts++;
lcd.clear();
lcd.print("Wrong PIN!");

if (wrongAttempts >= 3) {
  alarmBeep();
  backupRequired = true;
  lcd.clear();
  lcd.print("BACKUP PIN:");
  waitingForI2CPin = true;   //  PERMITE CITIREA PIN-ULUI BACKUP
} else {
  delay(1200);
  lcd.clear();
  lcd.print("Waiting PIN...");
  waitingForI2CPin = true;   // PERMITE NOU PIN
}

}

// ===== SETUP =====
void setup() {
  lcd.init();
  lcd.backlight();
  pinMode(buzzerPin, OUTPUT);
  Wire.begin();

  lcd.print("System READY");
  delay(1500);
  lcd.clear();
  lcd.print("Waiting PIN...");
}

// ===== LOOP =====
void loop() {

  // countdown armare
  if (exitDelayActive) {
    unsigned long elapsed = millis() - exitStartTime;
    int secondsLeft = 10 - elapsed / 1000;

    if (secondsLeft > 0 && secondsLeft != lastDisplayedSeconds) {
      lastDisplayedSeconds = secondsLeft;
      lcd.clear();
      lcd.print("Arming: ");
      lcd.print(secondsLeft);
      lcd.print(" s");
    }

    if (elapsed >= exitDelay) {
      exitDelayActive = false;
      isArmed = true;
      lastDisplayedSeconds = -1;
      lcd.clear();
      lcd.print("System ARMED");
      delay(1500);
      lcd.clear();
      lcd.print("Waiting PIN...");
      waitingForI2CPin = true;
    }
  }

  checkI2CPIN();
}
