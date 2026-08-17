/*
  ============================================================
  ANTI-THEFT LOCKER SYSTEM
  ------------------------------------------------------------
  Platform : Arduino UNO  (also works on Wokwi simulator)
  Libraries: Keypad, Servo, LiquidCrystal_I2C (all auto-loaded in Wokwi)

  HOW IT WORKS
  ------------
  1. System starts LOCKED, LCD shows "ENTER PASSWORD".
  2. User types digits on the 4x4 keypad (masked with '*').
  3. Press '#' to SUBMIT, '*' to CLEAR.
  4. Correct password  -> Servo unlocks, Green LED ON, "ACCESS GRANTED".
  5. Wrong password    -> Red LED + short beep, attempt counter increases.
  6. 3 wrong attempts  -> Buzzer alarm + "TOO MANY TRIES", 10s lockout.
  7. After opening, locker AUTO-LOCKS after 8 seconds.

  KEYPAD LAYOUT
  -------------
    1  2  3  A
    4  5  6  B
    7  8  9  C
    *  0  #  D

    * = Clear      # = Enter/Submit
    (A,B,C,D ignored - only 0-9 are valid password chars)
  ============================================================
*/

#include <Keypad.h>
#include <Servo.h>
#include <LiquidCrystal_I2C.h>
#include <Wire.h>

/* ---------------------- CONFIGURATION ---------------------- */
#define MASTER_PASSWORD "1234"   // Default password (change as needed)
#define MAX_ATTEMPTS 3           // Wrong attempts allowed before alarm
#define LOCKOUT_MS 10000         // Lockout duration after max attempts (ms)
#define AUTO_LOCK_MS 8000        // Auto-lock delay after opening (ms)

/* Keypad matrix */
const byte ROWS = 4;
const byte COLS = 4;
char keys[ROWS][COLS] = {
  {'1', '2', '3', 'A'},
  {'4', '5', '6', 'B'},
  {'7', '8', '9', 'C'},
  {'*', '0', '#', 'D'}
};
byte rowPins[ROWS] = {9, 8, 7, 6};   // R1..R4
byte colPins[COLS] = {5, 4, 3, 2};   // C1..C4
Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);

/* LCD (I2C, address 0x27) */
LiquidCrystal_I2C lcd(0x27, 16, 2);

/* Servo motor (represents the locking mechanism) */
Servo lockerServo;

/* Hardware pin assignments */
const int SERVO_PIN  = 10;
const int BUZZER_PIN = 11;
const int GREEN_LED  = 12;
const int RED_LED    = 13;

/* ---------------------- SYSTEM STATE ----------------------- */
String inputBuffer = "";        // Password typed so far
int failedAttempts = 0;         // Count of wrong submissions
bool systemLocked  = true;      // true = physically locked
bool inLockout     = false;     // true = alarm/lockout active
unsigned long unlockTimestamp = 0;
unsigned long lockoutTimestamp = 0;

/* ========================= SETUP =========================== */
void setup() {
  Serial.begin(9600);

  lcd.init();
  lcd.backlight();

  lockerServo.attach(SERVO_PIN);
  lockLocker();                 // Start in locked position

  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);

  Serial.println(F("=== Anti-Theft Locker System ==="));
  Serial.println(F("STATUS: LOCKED"));
  Serial.println(F("Enter password on keypad."));
  showLockedScreen();
}

/* ========================= LOOP ============================ */
void loop() {
  /* State 1: LOCKOUT (alarm active, keypad ignored) */
  if (inLockout) {
    digitalWrite(RED_LED, HIGH);
    unsigned long t = millis() - lockoutTimestamp;
    if ((t / 500) % 2 == 0) tone(BUZZER_PIN, 1500);  // beep ON
    else noTone(BUZZER_PIN);                          // beep OFF
    if (t >= LOCKOUT_MS) {
      endLockout();
    }
    return;
  }

  /* State 2: UNLOCKED (waiting for auto-lock) */
  if (!systemLocked) {
    if (millis() - unlockTimestamp >= AUTO_LOCK_MS) {
      lockLocker();
      showLockedScreen();
      Serial.println(F("STATUS: AUTO-LOCKED"));
    }
    return;
  }

  /* State 3: LOCKED & READY (read keypad) */
  char key = keypad.getKey();
  if (key) {
    handleKey(key);
  }
}

/* ===================== INPUT HANDLING ====================== */
void handleKey(char key) {
  Serial.print(F("Key pressed: "));
  Serial.println(key);

  if (key == '*') {                 // Clear entry
    inputBuffer = "";
    showEnterScreen();
    return;
  }
  if (key == '#') {                 // Submit / Enter
    verifyPassword();
    return;
  }
  if (key < '0' || key > '9') {     // Ignore A,B,C,D
    return;
  }
  if (inputBuffer.length() < 8) {   // Build password (max 8 chars)
    bool firstChar = (inputBuffer.length() == 0);
    inputBuffer += key;
    if (firstChar) showEnterScreen();
    updatePasswordMask();
  }
}

/* =================== AUTHENTICATION ======================== */
void verifyPassword() {
  if (inputBuffer.length() == 0) {
    showMessage("NO INPUT", "ENTER PASSWORD");
    delay(800);
    showLockedScreen();
    return;
  }

  if (inputBuffer == MASTER_PASSWORD) {
    failedAttempts = 0;             // Reset counter on success
    unlockLocker();
  } else {
    failedAttempts++;
    Serial.print(F("Wrong password. Attempt "));
    Serial.print(failedAttempts);
    Serial.print(F(" of "));
    Serial.println(MAX_ATTEMPTS);
    denyAccess();
    if (failedAttempts >= MAX_ATTEMPTS) {
      startLockout();
    }
  }
  inputBuffer = "";                 // Always clear after a submit
}

/* ===================== LOCK CONTROL ======================= */
void lockLocker() {
  systemLocked = true;
  lockerServo.write(0);             // 0 degrees = locked
  digitalWrite(GREEN_LED, LOW);
  digitalWrite(RED_LED, LOW);
}

void unlockLocker() {
  systemLocked = false;
  unlockTimestamp = millis();
  lockerServo.write(90);            // 90 degrees = unlocked
  digitalWrite(GREEN_LED, HIGH);
  digitalWrite(RED_LED, LOW);
  showMessage("ACCESS GRANTED", "LOCKER OPEN");
  Serial.println(F("ACCESS GRANTED -> UNLOCKED"));
}

/* ====================== ALARM LOGIC ======================== */
void denyAccess() {
  digitalWrite(RED_LED, HIGH);
  tone(BUZZER_PIN, 1000, 300);      // Short error beep
  showMessage("ACCESS DENIED", "TRY AGAIN");
  delay(800);
  digitalWrite(RED_LED, LOW);
  showLockedScreen();
}

void startLockout() {
  inLockout = true;
  lockoutTimestamp = millis();
  showMessage("TOO MANY TRIES", "LOCKED OUT");
  Serial.println(F("ALARM: Too many wrong attempts!"));
}

void endLockout() {
  inLockout = false;
  failedAttempts = 0;
  noTone(BUZZER_PIN);
  digitalWrite(RED_LED, LOW);
  showLockedScreen();
  Serial.println(F("Lockout ended. System ready."));
}

/* ===================== DISPLAY HELPERS ===================== */
void showLockedScreen() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("ANTI-THEFT LOCKER");
  lcd.setCursor(0, 1);
  lcd.print("ENTER PASSWORD:");
}

void showEnterScreen() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("ENTER PASSWORD:");
  lcd.setCursor(0, 1);
  lcd.print("> ");
}

void updatePasswordMask() {
  lcd.setCursor(0, 1);
  lcd.print("> ");
  for (int i = 0; i < inputBuffer.length(); i++) {
    lcd.print("*");                 // Mask the real digits
  }
}

void showMessage(String line1, String line2) {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print(line1);
  lcd.setCursor(0, 1);
  lcd.print(line2);
}
