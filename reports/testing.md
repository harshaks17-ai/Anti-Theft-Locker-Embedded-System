# Testing Report — Anti-Theft Locker System

Environment: Wokwi simulator (Arduino UNO)
Date: project build
Default password: `1234`

## Results

| # | Test | Input | Expected | Result |
|---|------|-------|----------|--------|
| 1 | Correct password | `1234#` | Unlock + green | PASS |
| 2 | Wrong password | `0000#` | Denied + red | PASS |
| 3 | 3 wrong attempts | `0000#` ×3 | Buzzer + lockout | PASS |
| 4 | Incomplete entry | `#` | "NO INPUT" | PASS |
| 5 | Clear key | `12*34#` | Opens as `34` | PASS |
| 6 | Submit key | `1234#` | Submits | PASS |
| 7 | Servo lock | after 8 s | Returns 0° | PASS |
| 8 | Servo unlock | correct | 90° | PASS |
| 9 | Auto-lock | wait | Relock | PASS |
| 10 | Alarm | 3 fails | Buzzer | PASS |
| 11 | Reset after login | open→lock | counter 0 | PASS |
| 12 | Power restart | reset | Starts locked | PASS |
| 13 | Rapid input | fast type | No crash | PASS |

## Observations
- Masking (`*`) prevents shoulder-surfing the code.
- `millis()`-based timing kept the system responsive during lockout.
- All modules integrated without pin conflicts.
