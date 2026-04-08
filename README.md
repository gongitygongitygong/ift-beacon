# IFT BEACON SYSTEM

Identification Friend or Tone (IFT)

Technical Briefing Document

---

## 1.0: DESIGNATION

System Name:        IFT Beacon  
System Type:        Audio-Based Authentication Module  
Classification:     Experimental / Prototype  
Role:               Identity Verification via Acoustic Signal Response  

---

## 2.0: SYSTEM OVERVIEW

IFT Beacon is a compact authentication system modelled after IFF (Identification Friend or Foe) protocols.

The system issues a sequence of acoustic signals ("challenge tones").  
A valid operator must reproduce the sequence accurately to be recognised as authenticated.

Failure to comply results in immediate rejection.

---

## 3.0: CORE FUNCTIONALITY

- Generates randomised tone sequences  
- Outputs challenge signal via buzzer  
- Accepts operator input through physical push button controls  
- Performs real-time verification of input accuracy  
- Enforces strict timing and sequence integrity  
- Implements anti-spam (excess input denial)
- 5 second challenge timeout if response is not received
- Resets on authentication failure  
- Red LED indicates failure during error events  
- Green LED flashes during correct sequence completion, and stays on permanently upon full authentication  

---

## 4.0: HARDWARE CONFIGURATION

Controller:         Arduino Uno R3  
Input Devices:      3 × Momentary Push Buttons  
Output Devices:     1 × Passive Buzzer  
                    1 × Green LED (success)  
                    1 × Red LED (fail)  
Power:              USB / 5V  

Additional:  
- Breadboard  
- Jumper wiring  

---

## 5.0: PIN ASSIGNMENT

Buzzer Output:  
- A0 → Signal Output  
- GND → Ground  

Input Controls:  
- A1 → Channel 1  
- A2 → Channel 2  
- A3 → Channel 3  

LED Indicators:  
- A4 → Green LED (success)  
- A5 → Red LED (fail)  

---

## 6.0: OPERATING SEQUENCE

1. System initialises  
2. A tone challenge is generated and stored  
3. Challenge is transmitted via buzzer  
4. Response is requested
5. Each input is validated in real time:  
   - Correct → proceed + increase challenge length  
   - Incorrect → immediate failure + red LED flash  

6. Upon full sequence completion:  
   - Success chime is played with green LED flash  
   - System enters verification window (500 ms)  
   - Additional input triggers rejection  

7. On successful authentication:  
   - Challenge length increments  
   - Challenge speed increases
   - Green LED stays on permanently  

---

## 7.0: CONTROL INTERFACE

Channel Mapping:  

- Input 1 → Low frequency tone  
- Input 2 → Mid frequency tone  
- Input 3 → High frequency tone  

---

## 8.0: FAILURE CONDITIONS

Authentication is denied under ANY ONE of the following conditions:  

- Incorrect input sequence  
- Response timeout (>5 seconds)  
- Additional input during verification window  

Failure Response:  
- System emits low frequency error tone  
- Red LED illuminates during failure  
- Sequence reset to initial state  

---

## 9.0: PERFORMANCE CHARACTERISTICS

- Initial Sequence Length:      1  
- Maximum Sequence Length:      Modifiable in code (default 5)  
- Response Timeout:             5 seconds   
- Speed Scaling Factor:         Modifiable in code (default 0.95x)
- LED Brightness:               Half-brightness PWM (128/255)  

---

## 10.0 SYSTEM BEHAVIOUR

- Progressive difficulty escalation  
- Deterministic validation logic  
- Immediate feedback on operator error  
- Continuous tone output during input hold  
- Red LED indicates failure  
- Green LED flashes on success and stays on at win  
- No tolerance for input deviation  

---

## 11.0 STATUS

Development Stage:    Functional Prototype  
Reliability:          Stable under normal operation  
Expansion Potential:  High  

---

## 12.0 CODENAME

IFT Beacon  
Identification Friend or Tone  
