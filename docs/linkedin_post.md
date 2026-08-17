💻 Excited to Share My New Embedded Systems Project! 🚀
🔐 Anti-Theft Locker System

Anti-Theft Locker System is an embedded systems security project that authenticates users through a keypad password, drives a motorized lock, shows live status on a display, and raises a buzzer alarm after repeated unauthorized attempts. It is built around an Arduino UNO and a 4x4 matrix keypad, with a servo actuator, a 16x2 I2C LCD, a piezoelectric buzzer, and red and green status LEDs. The entire project is fully simulated in Wokwi, so it can be demonstrated, tested, and shared without needing any physical hardware.

This project was born from a simple but powerful question: how do we control who can open a physical container using nothing but a microcontroller, a few inexpensive parts, and well-structured code? Keys can be lost, copied, or stolen. Cards can be cloned. A numeric password, validated locally by an embedded system, removes those weak points and adds the ability to log attempts, raise alarms, and automatically re-secure the device. The Anti-Theft Locker System is my answer to that challenge, and it is designed to be both beginner-friendly and industry-relevant.

🧩 The Problem It Solves

Physical security for small valuables is a problem that appears everywhere: school lockers, office cabinets, hotel safes, warehouse tool cribs, document boxes, and even home medicine or firearm storage. Traditional mechanical locks depend entirely on a physical key. Once that key is compromised, the lock is compromised. Electronic access control solves this by moving the "secret" into code and adding active responses when someone tries to defeat it.

The goal of this project was to build a complete, self-contained electronic locker controller that:
1. Accepts a secret code from a keypad.
2. Validates it locally and quickly.
3. Physically locks or unlocks a mechanism.
4. Gives the user clear visual and audible feedback.
5. Detects brute-force behavior and responds with an alarm.
6. Automatically re-locks so an opened locker cannot be left insecure.

Each of those requirements maps directly onto a fundamental embedded systems concept, which is what makes this project such a strong learning exercise and a credible piece of proof-of-work.

⚙️ How It Works

The system starts in a LOCKED state. The LCD displays a prompt asking the user to enter a password. The user types digits on the 4x4 keypad. As each key is pressed, the firmware appends the character to an in-memory buffer and renders it on the screen as a masked asterisk, so the real code is never visible to someone looking over the user's shoulder.

Two special keys manage the input flow. The asterisk key clears the current entry, which is useful if the user makes a mistake. The hash key submits the entry for verification. Any alphabetic keys on the keypad (A, B, C, D) are intentionally ignored because the password is purely numeric.

When the user presses submit, the firmware compares the entered buffer against the stored master password using a simple, deterministic string comparison. If the password matches, the system unlocks: the servo motor rotates to its open angle, the green LED turns on, and the LCD shows "ACCESS GRANTED". The failed-attempt counter is reset to zero.

If the password is wrong, the system denies access: the red LED turns on, the buzzer emits a short error beep, and the LCD shows "ACCESS DENIED". The failed-attempt counter increments by one. When that counter reaches a configurable limit of three wrong attempts, the system enters a LOCKOUT state. In this state, the buzzer sounds a repeating alarm, the red LED stays lit, the LCD shows "TOO MANY TRIES / LOCKED OUT", and the keypad is completely ignored for a cool-down period of ten seconds. This dramatically raises the cost of a brute-force attack and is the core security behavior of the design.

Under the hood, the keypad is read using a matrix scanning technique. The microcontroller drives one row at a time to a low logic level while reading all four column lines. If a column reads low, the key at the intersection of the active row and that column is considered pressed. This row-by-row scan happens many times per second, which is fast enough that key presses feel instantaneous while using only eight GPIO pins instead of sixteen. The servo is controlled using pulse-width modulation: the firmware sends a periodic signal whose pulse width determines the shaft angle, with roughly 1 ms pulses for 0 degrees and 2 ms pulses for 180 degrees. The LCD communicates over the I2C bus, a two-wire protocol where the microcontroller acts as the master and the LCD's backpack chip acts as a slave at address 0x27, drastically reducing wiring complexity compared to a parallel display.

After a successful unlock, the system does not stay open forever. A timer based on the microcontroller's internal clock tracks how long the locker has been open. Once eight seconds elapse, the firmware automatically re-locks the servo, turns off the green LED, and returns the display to the "ENTER PASSWORD" prompt. This auto-lock feature ensures the locker cannot accidentally be left unsecured.

🏗️ System Architecture

The design follows a clean input-process-output model.

Inputs:
- Keypad digit keys build the password buffer.
- The asterisk key clears the buffer.
- The hash key submits the buffer.
- (Optionally) a door or tamper sensor could be added later.

Processing:
- The keypad is scanned in software using a row-column matrix technique.
- Pressed keys are collected into a string buffer.
- The buffer is compared against the stored password.
- A failed-attempt counter tracks unauthorized tries.
- State logic decides whether to unlock, deny, or lock out.
- Timers manage auto-lock and lockout durations.

Outputs:
- The servo motor physically locks or unlocks.
- The LCD shows contextual messages.
- The green LED indicates granted access.
- The red LED indicates denied access or alarm.
- The buzzer provides audible error and alarm tones.

The firmware is organized as a small state machine with three states: LOCKED, UNLOCKED, and LOCKOUT. This makes the behavior predictable and easy to reason about, which is exactly how professional embedded firmware is structured.

🔧 Hardware Components

Arduino UNO: The brain of the system. It reads the keypad, runs the authentication logic, drives the servo, LEDs, and buzzer, and communicates with the LCD over I2C.

4x4 Matrix Keypad: A low-cost input device with four rows and four columns. The microcontroller drives the rows and reads the columns to determine which key is pressed. Only eight GPIO pins are required for the entire keypad.

Servo Motor: Represents the locking mechanism. It rotates between a locked angle (0 degrees) and an unlocked angle (90 degrees). In a real cabinet, this rotation would retract or extend a bolt.

16x2 LCD with I2C backpack: Shows the user what to do and what happened. The I2C interface reduces the required wiring from over ten pins to just two (SDA and SCL), which is a major simplification.

Piezoelectric Buzzer: Produces audible feedback. A short beep signals an error; a repeating tone signals an alarm during lockout.

Red and Green LEDs: Instant visual indicators. Green means access granted; red means access denied or alarm active. Each LED is protected by a 220-ohm current-limiting resistor.

Breadboard and Jumper Wires: Provide the physical interconnect for the simulation and for real hardware.

💡 Software / Firmware Modules

The code is written in Embedded C++ for the Arduino platform and is organized into clear, well-commented modules:

Keypad Module: Handles keypad initialization, key reading, password entry buffering, and masked display using asterisks.

Authentication Module: Stores the master password, performs the comparison, implements correct or incorrect logic, and maintains the wrong-attempt counter.

Lock Control Module: Moves the servo to the unlocked or locked angle and manages the auto-lock timer.

Alarm Module: Activates the buzzer after repeated wrong attempts, controls the red and green LEDs, and manages the temporary lockout period.

Display Module: Renders all user-facing messages, including "ENTER PASSWORD", "ACCESS GRANTED", "ACCESS DENIED", "LOCKER OPEN", "TOO MANY TRIES", and "LOCKED OUT".

A key engineering decision was to use the microcontroller's millis() function for all timing instead of the blocking delay() function. This keeps the system responsive at every moment. For example, during the lockout alarm, the firmware can flash the buzzer pattern while still counting down the cool-down timer accurately. Non-blocking timing is a hallmark of robust embedded design, and this project demonstrates it clearly.

🛡️ Security Logic

Passwords are stored as a constant in the firmware for this learning version. For a production system, the password should be stored in EEPROM so it survives power loss and can be changed at runtime without reflashing the device. Even better, credentials can be hashed, though for a local keypad a stored code is acceptable for educational purposes.

The wrong-attempt limit of three is a deliberate trade-off: high enough to allow a honest user to recover from a typo, low enough to stop casual guessing. The lockout period adds a time penalty that makes automated guessing impractical. Auto-lock guarantees the device returns to a safe state. Masking the input with asterisks prevents shoulder-surfing.

Security rules implemented:
- Correct password: unlock, green LED on, reset attempt counter.
- Wrong password: red LED on, attempt counter plus one, short beep.
- Three wrong attempts: locker stays locked, buzzer on, temporary lockout.

🌟 Key Features

• Keypad-Based Password Authentication (masked input)
• Servo / Solenoid Lock Control
• Real-Time LCD Status Messaging
• Green / Red LED Visual Feedback
• Buzzer Alarm on Wrong Attempts
• Three-Strike Lockout with Audible Alarm
• Automatic Re-Lock After Opening
• Non-Blocking millis()-Based Timing
• Modular, Beginner-Friendly Embedded C++
• Fully Simulated in Wokwi (No Hardware Required)

🛠️ Tech Stack

Arduino UNO | 4x4 Matrix Keypad | Servo Motor | 16x2 I2C LCD | Piezo Buzzer | LEDs | Embedded C++ | GPIO & Matrix Scanning | PWM | I2C | Timers | Wokwi | Git | GitHub

🌍 Industry Relevance

This project is not just a classroom exercise. Similar electronic access-control logic powers bank safe-deposit boxes, hotel room safes, office and school lockers, warehouse security cabinets, and home security boxes. Looking at specific sectors makes the value obvious. In banking and finance, the same principle protects vaults and safe-deposit boxes where audit trails matter. In retail and logistics, electronic delivery lockers secure packages until the rightful owner enters a code. In healthcare, medication and equipment cabinets use keypad or badge access to restrict who can open them. In public infrastructure such as libraries and gyms, member lockers rely on exactly this kind of coded entry. In industrial settings, tool cribs and chemical storage cabinets use coded locks to meet safety and compliance requirements.

The business value is clear: controlled access, reduced unauthorized entry, electronic auditability, automatic alarms, improved security, and low-cost deployment. For a student, building this system demonstrates the exact same fundamentals used in commercial products, which makes it a compelling portfolio piece. It also shows hiring managers that you understand not only how to blink an LED, but how to design a small, secure, stateful product.

📚 What I Learned

Building this project deepened my understanding of microcontroller GPIO and matrix keypad scanning, pulse-width modulation for servo control, I2C communication with an LCD, analog and digital output control for buzzers and LEDs, string comparison and buffer management, state-machine design, timer-based scheduling with millis(), and security-oriented thinking such as attempt limiting and lockout. I also practiced modular embedded C++ architecture and simulation-based testing using Wokwi, which is an increasingly important skill as remote and virtual hardware workflows become common.

Beyond the syntax, I learned how to think like an embedded engineer. I learned to respect limited resources: a few kilobytes of memory, a slow 16 MHz clock, and a handful of pins. I learned that good firmware is not just code that compiles, but code that behaves predictably under every input, including the wrong ones. I learned that security is a feature you design in from the start, not something you add later. And I learned that a working simulation is a powerful way to demonstrate and validate a design without expensive lab equipment.

🧗 Challenges and How I Solved Them

One early challenge was making the system feel responsive while still running an alarm. Using delay() would have frozen the whole program during a beep. Switching to millis()-based timing solved this cleanly. Another challenge was correctly wiring the I2C LCD and the servo in the simulator; paying close attention to each component's exact pin names in Wokwi was essential. Finally, designing the state machine helped me avoid spaghetti code and made the lockout and auto-lock behaviors reliable.

🚀 Future Improvements

The base design is intentionally simple, but it can grow into an advanced system. Possible upgrades include storing the password in EEPROM, adding a change-password mode, integrating an RFID or fingerprint module, adding a door/tamper reed switch, moving to an ESP32 for Wi-Fi push notifications on every unlock or alarm, and logging access attempts with timestamps to an SD card for accountability. Each of these upgrades maps directly to a real-world commercial feature.

Concretely, the next iteration could introduce a hidden administrator key sequence to set a new password at runtime, persisted in non-volatile memory so it survives resets. A magnetic reed switch on the door would let the firmware detect forced entry while locked and trigger the alarm immediately. Replacing the Arduino UNO with an ESP32 would unlock cloud connectivity, enabling real-time alerts to a phone through MQTT or a webhook, turning the project from a standalone device into a connected security node. A small real-time clock module would add accurate timestamps to an access log stored on an SD card, creating a genuine audit trail. These are not hypothetical extras; they are the natural, incremental path from a student demo to a product-ready access controller.

Grateful for this opportunity — it strengthened my technical knowledge, my embedded programming skills, and my problem-solving ability. Thanks to my mentor @umeshcnyadav for the guidance and support throughout!

🔗 GitHub Repository:
https://github.com/harshaks17-ai/Anti-Theft-Locker-Embedded-System

#EmbeddedSystems #Arduino #AntiTheftLocker #Keypad #EmbeddedC #Security #Wokwi #IoT #AccessControl #StudentsInTech
