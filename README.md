# 🔐 Anti-Theft Locker System

> A secure, low-cost embedded access-control project that authenticates users with a keypad password, drives a servo/solenoid lock, shows status on an LCD, and raises a buzzer alarm after repeated wrong attempts — with **auto-lock** and **lockout** security features.

[![Platform: Arduino UNO](https://img.shields.io/badge/platform-Arduino%20UNO-blue)](https://www.arduino.cc/)
[![Simulator: Wokwi](https://img.shields.io/badge/simulator-Wokwi-green)](https://wokwi.com/)
[![Language: Embedded C / Arduino](https://img.shields.io/badge/language-Embedded%20C%2FArduino-orange)]()

---

## 📑 Table of Contents
1. [Project Explanation](#1-project-explanation)
2. [Industry Relevance](#2-industry-relevance)
3. [Tech Stack / Hardware Options](#3-tech-stack--hardware-options)
4. [Embedded Systems Concepts Used](#4-embedded-systems-concepts-used)
5. [Hardware Components](#5-hardware-components)
6. [Project Architecture](#6-project-architecture)
7. [Implementation Plan](#7-implementation-plan)
8. [Folder Structure](#8-folder-structure)
9. [Circuit Diagram / Wiring](#9-circuit-diagram--wiring)
10. [Full Source Code](#10-full-source-code)
11. [Virtual Simulation (Wokwi)](#11-virtual-simulation-wokwi)
12. [Security Logic](#12-security-logic)
13. [Testing Strategy](#13-testing-strategy)
14. [How To Run](#14-how-to-run)
15. [GitHub Upload Strategy](#15-github-upload-strategy)
16. [Screenshots Checklist](#16-screenshots-checklist)
17. [Interview Preparation](#17-interview-preparation)

---

## 1. Project Explanation

### What is an Anti-Theft Locker System?
An electronic locker that opens **only** when the correct secret code is entered on a keypad. A microcontroller validates the code, drives a motorized lock, and raises an alarm if someone tries to brute-force it.

### What problem does it solve?
Physical keys are easy to lose, copy, or steal. This system removes keys entirely and adds:
- **Controlled access** (only people who know the code)
- **Auditability** (attempts are logged to Serial)
- **Intrusion response** (buzzer alarm + lockout on repeated failures)

### How keypad-based authentication works
A 4×4 matrix keypad is scanned row-by-row. Pressed keys are appended to a string buffer and **masked** (`*`) on the display. Pressing `#` submits the buffer for comparison against the stored password.

### How the microcontroller controls the lock
The MCU sets a **Servo** to 0° (locked) or 90° (unlocked). In a real cabinet this servo would retract a bolt, or you would drive a **solenoid lock** through a transistor/relay.

### Why wrong attempts trigger an alarm
Brute-force protection: after `MAX_ATTEMPTS` (3) wrong submissions the system enters a **lockout** state — buzzer sounds and keypad input is ignored for `LOCKOUT_MS` (10 s).

### Why this is a great Embedded Systems demo
It touches GPIO, timers (`millis()`), PWM (servo), I²C (LCD), matrix scanning, string comparison, state machines, and user feedback — the fundamentals of any embedded product.

**Simple workflow:**
```
User Enters Password → Keypad → Microcontroller → Verify
        ↓
   Correct? ──YES──▶ Unlock Locker (Green LED)
        │
       NO
        ▼
   Increase Failed Count
        │
   Repeated Wrong? ──YES──▶ Buzzer Alarm + Lockout (Red LED)
```

---

## 2. Industry Relevance

| Sector | Use case |
|--------|----------|
| **Banking & Finance** | Safe-deposit boxes, vault access |
| **Office / Hotels** | Employee lockers, in-room safes |
| **School / College** | Student storage lockers |
| **Warehouse / Logistics** | Secured cabinets, delivery lockers |
| **Home Security** | Gun safes, document boxes |
| **Industrial** | Tool cribs, chemical cabinets |
| **Access Control** | Door/gate controllers with audit logs |

**Business value:** controlled access, reduced unauthorized entry, electronic audit trail, automatic alarm, improved security, and **low-cost** deployment.

---

## 3. Tech Stack / Hardware Options

### Option A — Easy
- Arduino UNO, 4×4 Keypad, Servo, Buzzer, LED
- **Difficulty:** ★☆☆ · **Output:** Basic lock + beep
- Hardware **not** mandatory (simulate in Wokwi)

### Option B — Recommended ⭐
- Arduino UNO / ESP32, 4×4 Keypad, Servo or Solenoid, 16×2 LCD, Buzzer, Red+Green LEDs
- **Difficulty:** ★★☆ · **Output:** Full locker with display & alarm
- Hardware optional — **this is the option implemented here**

### Option C — Advanced
- ESP32, Keypad, RFID/Fingerprint, Solenoid, OLED, Wi-Fi notifications, attempt logging
- **Difficulty:** ★★★ · **Output:** IoT-connected smart locker

> **Best for students:** **Option B** — industry-relevant, beginner-friendly, fully simulatable, and impressive on GitHub.

---

## 4. Embedded Systems Concepts Used

| Concept | Role in project |
|---------|-----------------|
| Microcontroller | Brain that runs the logic (Arduino UNO) |
| GPIO | Reads keypad, drives LEDs/buzzer/servo |
| Matrix keypad | Scanned input device (row/column) |
| Servo / solenoid | Physical locking actuator |
| PWM | Servo position control (`write(0/90)`) |
| LCD (I²C) | Human-readable status display |
| Buzzer | Audible alarm via `tone()` |
| LED | Instant visual pass/fail feedback |
| Password storage | Stored string constant (upgrade to EEPROM) |
| String comparison | `inputBuffer == MASTER_PASSWORD` |
| Attempt counter | Tracks brute-force tries |
| Timer / `millis()` | Auto-lock & lockout timing without `delay()` |
| Embedded C / Arduino | Implementation language |
| State-based logic | LOCKED / UNLOCKED / LOCKOUT states |
| EEPROM (optional) | Non-volatile, editable password storage |

---

## 5. Hardware Components

| Component | Purpose | I/O | Behavior |
|-----------|---------|-----|----------|
| Arduino UNO | Main controller | In/Out | Runs verification + lock logic |
| 4×4 Keypad | Password entry | Input | Returns pressed key char |
| Servo Motor | Lock actuator | Output (PWM) | 0° locked, 90° unlocked |
| 16×2 LCD (I²C) | Status display | Output (I²C) | Shows messages |
| Buzzer | Alarm | Output | Sounds on error/lockout |
| Green LED | Access granted | Output | ON when unlocked |
| Red LED | Access denied | Output | ON on wrong/lockout |
| Breadboard + wires | Interconnect | — | Wiring |
| 5V Supply | Power | — | Powers MCU & peripherals |

---

## 6. Project Architecture

```
INPUTS                PROCESSING                  OUTPUTS
───────               ───────────                 ───────
Keypad digits  ──▶  Collect password  ──▶  Servo: lock / unlock
'*' clear     ──▶  Compare to stored  ──▶  LCD: status messages
'#' submit    ──▶  Count wrong tries  ──▶  Green LED: granted
(optional            Unlock if correct──▶  Red LED:   denied
 door sensor)        Alarm on 3 fails  ──▶  Buzzer:   alarm
                     Auto-lock timer   ──▶  Serial:   logs
```

**I/O Table**
| Signal | Pin | Direction |
|--------|-----|-----------|
| Keypad R1–R4 | 9,8,7,6 | Input |
| Keypad C1–C4 | 5,4,3,2 | Input |
| Servo SIG | 10 | Output (PWM) |
| Buzzer + | 11 | Output |
| Green LED | 12 | Output |
| Red LED | 13 | Output |
| LCD SDA/SCL | A4/A5 | I²C |

**State machine:** `LOCKED → (correct) → UNLOCKED → (timer) → LOCKED` · `LOCKED → (3 fails) → LOCKOUT → (timer) → LOCKED`

---

## 7. Implementation Plan

| Phase | Objective | Key tasks | Verify |
|-------|-----------|-----------|--------|
| 1 | Dev environment | Install Arduino IDE / open Wokwi | Board compiles |
| 2 | Keypad | Scan & print keys to Serial | Keys appear |
| 3 | LCD | Print "ENTER PASSWORD" | Text visible |
| 4 | Input logic | Buffer digits, mask with `*` | `****` shown |
| 5 | Verification | Compare to password | Correct/denied |
| 6 | Lock control | Servo 0°/90° | Arm moves |
| 7 | Attempt counter | Increment on fail | Count rises |
| 8 | Alarm | Buzzer + red LED on fails | Sound + light |
| 9 | Auto-lock | Timer relocks | Relocks after 8 s |
| 10 | Integration | Combine all modules | Full flow |
| 11 | Testing | Run test cases (§13) | All pass |
| 12 | GitHub | Commit + push | Repo public |

---

## 8. Folder Structure

```
Anti-Theft-Locker-Embedded-System/
│
├── src/                 # Source copies (modular reference)
├── arduino_code/        # Main .ino for real hardware / IDE
├── simulation/          # Wokwi files: diagram.json + sketch.ino
├── circuit_diagram/     # Wiring tables & Fritzing notes
├── outputs/             # Exported demo results
├── screenshots/         # Simulation/proof images
├── reports/             # Testing report
├── docs/                # Extra explanations
├── README.md            # This file
└── .gitignore
```

---

## 9. Circuit Diagram / Wiring

### Arduino UNO ↔ 4×4 Keypad
| Keypad | Arduino |
|--------|---------|
| R1 | 9 |
| R2 | 8 |
| R3 | 7 |
| R4 | 6 |
| C1 | 5 |
| C2 | 4 |
| C3 | 3 |
| C4 | 2 |

### Arduino UNO ↔ Servo
| Servo | Arduino |
|-------|---------|
| V+ | 5V |
| GND | GND.1 |
| PWM | 10 |

### Arduino UNO ↔ Buzzer
| Buzzer | Arduino |
|--------|---------|
| 2 (positive) | 11 |
| 1 (negative) | GND.1 |

### Arduino UNO ↔ LEDs (each via 220 Ω resistor)
| LED | Arduino |
|-----|---------|
| Green (A→res→12, C→GND.1) | 12 |
| Red   (A→res→13, C→GND.1) | 13 |

### Arduino UNO ↔ LCD (I²C)
| LCD | Arduino |
|-----|---------|
| GND | GND.1 |
| VCC | 5V |
| SDA | A4 |
| SCL | A5 |

> Full connection list is already encoded in **`simulation/diagram.json`** — paste it into Wokwi and the wiring is done for you.

---

## 10. Full Source Code

The complete, commented, beginner-friendly sketch lives in:
- **`simulation/sketch.ino`** (used by Wokwi)
- **`arduino_code/anti_theft_locker.ino`** (used by Arduino IDE)

It is organized into clear modules:
- **Keypad module** — `handleKey()`, `updatePasswordMask()`
- **Authentication module** — `verifyPassword()`
- **Lock control module** — `lockLocker()`, `unlockLocker()`
- **Alarm module** — `denyAccess()`, `startLockout()`, `endLockout()`
- **Display module** — `showLockedScreen()`, `showEnterScreen()`, `showMessage()`

Key functions:
- `verifyPassword()` — compares buffer to `MASTER_PASSWORD`, resets counter on success, escalates on failure.
- `unlockLocker()` / `lockLocker()` — move servo and set LEDs.
- `loop()` — a 3-state machine: `LOCKOUT → UNLOCKED → LOCKED`, using `millis()` for timing (no blocking `delay()` in the main flow).

---

## 11. Virtual Simulation (Wokwi)

**Recommended:** [Wokwi](https://wokwi.com/) (no install, runs in browser).

### Steps (copy-paste, zero mistakes)
1. Go to **wokwi.com** → **Start a new project** → choose **Arduino UNO**.
2. Delete the default `diagram.json` content and paste **`simulation/diagram.json`** from this repo.
3. Open **`sketch.ino`** and paste **`simulation/sketch.ino`** from this repo.
4. Click **▶ Start Simulation**.
5. Click the keypad once (to focus it), then type on your keyboard:
   - `1` `2` `3` `4` then `#` → **Locker opens**, Green LED ON, LCD "ACCESS GRANTED".
   - Wait ~8 s → **Auto-lock**, LCD back to "ENTER PASSWORD".
   - Type `9` `9` `9` `9` `#`, repeat **3 times** → **Buzzer alarm + "TOO MANY TRIES"**, locked out for 10 s.

### What you should see
- **Serial Monitor:** `Key pressed: 1`, `ACCESS GRANTED -> UNLOCKED`, `STATUS: AUTO-LOCKED`, `ALARM: Too many wrong attempts!`
- **LCD:** `ENTER PASSWORD:` → `> ****` → `ACCESS GRANTED / LOCKER OPEN` → `ACCESS DENIED / TRY AGAIN` → `TOO MANY TRIES / LOCKED OUT`
- **Servo:** rotates to 90° (open) then back to 0° (locked).
- **Buzzer:** short beep on wrong; continuous beeping during lockout.

📸 Capture these states for `screenshots/`.

---

## 12. Security Logic

- **Password storage:** hardcoded constant `MASTER_PASSWORD` (fine for learning).
- **Better approach:** store in **EEPROM** so it is editable and survives reset (see `docs/`).
- **Wrong-attempt limit:** `MAX_ATTEMPTS = 3`.
- **Lockout:** 10 s ignore window raises the cost of brute force.
- **Auto-lock:** relocks after 8 s so an opened locker can't stay open.
- **Masking:** real digits never shown — only `*`.

**Rules**
```
Correct password  → unlock, Green LED ON, reset attempt counter
Wrong password    → Red LED ON, attempt counter +1, short beep
3 wrong attempts  → locker stays locked, Buzzer ON, 10 s lockout
```

---

## 13. Testing Strategy

| # | Test case | Input | Expected | Pass if |
|---|-----------|-------|----------|---------|
| 1 | Correct password | `1234#` | Unlock, green LED | Opens |
| 2 | Wrong password | `0000#` | Red LED, denied | Denied |
| 3 | 3 wrong attempts | `0000#` ×3 | Buzzer + lockout | Alarm |
| 4 | Incomplete | `#` | "NO INPUT" | No unlock |
| 5 | Clear key | `12*34#` | Treated as `34` | Opens |
| 6 | Enter key | `1234#` | Submits | Verifies |
| 7 | Servo lock | after open | Returns 0° | Locked |
| 8 | Servo unlock | correct | 90° | Unlocked |
| 9 | Auto-lock | wait 8 s | Relock | Works |
| 10 | Alarm | 3 fails | Buzzer | Sounds |
| 11 | Reset after login | open then lock | counter 0 | OK |
| 12 | Power restart | reset | Starts locked | OK |
| 13 | Rapid input | fast typing | No crash | Stable |

---

## 14. How To Run

### Real Hardware
1. Install **Arduino IDE**.
2. Board: **Arduino UNO**, Port: your COM port.
3. Install libraries: **Keypad**, **Servo**, **LiquidCrystal_I2C** (Library Manager).
4. Upload `arduino_code/anti_theft_locker.ino`.
5. Open **Serial Monitor** (9600 baud) and test.

### Virtual Simulation
1. Open **Wokwi**, load `diagram.json` + `sketch.ino` (see §11).
2. Run, enter `1234#`, verify outputs.

**Sample Serial output**
```
=== Anti-Theft Locker System ===
STATUS: LOCKED
Enter password on keypad.
Key pressed: 1
Key pressed: 2
Key pressed: 3
Key pressed: 4
Key pressed: #
ACCESS GRANTED -> UNLOCKED
STATUS: AUTO-LOCKED
Key pressed: 9
...
ALARM: Too many wrong attempts!
```

---

## 15. GitHub Upload Strategy

```bash
git init
git add .
git commit -m "Add Anti-Theft Locker System (Arduino + Wokwi simulation)"
git branch -M main
git remote add origin https://github.com/<you>/Anti-Theft-Locker-Embedded-System.git
git push -u origin main
```
- Write a clear **README** (this file).
- Add **screenshots** and a **Wokwi share link** in the README.
- Use **meaningful commits**; tag a release `v1.0`.

---

## 16. Screenshots Checklist
- [ ] Wokwi project loaded (diagram visible)
- [ ] LCD "ENTER PASSWORD" at start
- [ ] Typing masked as `****`
- [ ] "ACCESS GRANTED / LOCKER OPEN" + green LED
- [ ] Servo at 90° (open)
- [ ] "ACCESS DENIED / TRY AGAIN" + red LED
- [ ] "TOO MANY TRIES / LOCKED OUT" + buzzer
- [ ] Auto-lock returning to "ENTER PASSWORD"
- [ ] Serial Monitor logs

---

## 17. Interview Preparation

**Common questions & talking points**
- *How does a matrix keypad work?* Rows are driven, columns read; pressed key = row∩column.
- *Why `millis()` instead of `delay()`?* Non-blocking timing lets the system stay responsive.
- *How do you prevent brute force?* Attempt counter + temporary lockout.
- *How would you store the password securely?* EEPROM / hashed credential, not hardcoded.
- *Real-world upgrade?* Solenoid lock, RFID/biometric, Wi-Fi alerts (ESP32), audit logging.

**One-line pitch**
> "I built a keypad-authenticated anti-theft locker on Arduino with servo lock control, LCD feedback, a buzzer alarm after 3 failed attempts, and auto-lock — fully simulated in Wokwi so it's reproducible without hardware."

---

## 📄 License
MIT — free for learning and portfolio use.
