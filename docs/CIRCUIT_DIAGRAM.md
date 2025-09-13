# Circuit Diagrams for Primary and Expansion 10x10 Panels

## Primary Panel Circuit Diagram
```
+----------------------------------------------+
| 24V 5A PSU (Mean Well LRS-100-24)            |
| [1866-3296-ND] + Surge Protector [TL1469-ND] |
|       +24V ----------------+                 |
|       GND -----------------+                 |
|                           |                  |
|                           [10A Fuse]         |
|                           [F2417-ND]         |
+----------------------------------------------+
                    |
                    +-------------------+  
                    |                   |  
                    |  +24V            GND 
                    |   |               |  
                    +---|---------------+  
                        |               |  
                        |   +-----------+--+  
                        |   | Solid-State  |  
                        |   | Relay        |  
                        |   | [Z3050-ND]   |  
                        |   +------+-------+  
                        |          | Control (to Arduino D5)
                        |          |  
                        |  +24V   GND 
                        |   |      |  
                        +---+------+---+
                            |      |   |
                            |      |   +----> To Fan (12V, AFB0812HH 60 CFM)
                            |      |        [603-1022-ND]
                            |      |  
                            |      +--------> To LED Drivers (PWM on D3)
                            |  
                            |  
         +-------------------------------------------------------------+
         | 4x PWM LED Drivers (Recom RCD-24-0.70/PL) [945-1408-ND]     |                                       |
         | Driver 1: 10x 660nm [1497-1286-2-ND]                        |
         | Driver 2: 10x 660nm + 10x 465nm [1497-1279-2-ND]            |
         | Driver 3: 10x 465nm                                         |
         | Driver 4: 15x 850nm [160-1183-ND] + 15x 905nm [VSLY5940-ND] |
         +-------------------------------------------------------------+
                        |  
                        |  
         +--------------------------------------------------+
         | Arduino Uno [1050-1024-ND]                       |
         | D5 ----> Relay Control                           |
         | A0 ----> 3-Pos Toggle [360-2367-ND]              |
         | D2/D3 --> Rotary Encoder [PEC11R-4215F-S0024-ND] |
         | D4 ----> Stop Button [CKN9112-1-ND]              |
         | D12 ---> Start Button [CKN9112-1-ND]             |
         | D13 ---> Pause Button [CKN9112-1-ND]             |
         | SDA/SCL -> LCD [NHD-0216K3Z-NSW-BBW-ND]          |
         | D22 ----> Expansion Mode Sense [WM2002-ND]       |
         | D6 ----> Expansion Relay Control                 |
         | D7 ----> DS18B20 [DS18B20+-ND]                   |
         | D8 ----> Buzzer [102-3741-ND]                    |
         | D9 ----> LED Active [160-1145-ND]                |
         | D11 ---> LED End [160-1145-ND]                   |
         | D3 ----> PWM for Drivers                         |
         +--------------------------------------------------+
                        |  
         +--------------------------------------+
         | Shielded 4-Pin Connector [WM2002-ND] |
         | Pin 1: GND                           |
         | Pin 2: 5V                            |
         | Pin 3: Mode Sense (to D22)           |
         | Pin 4: Relay Control (to D6)         |
         +--------------------------------------+
                        |  
                        +----> To Expansion Panel (shielded cable)
```
Notes
: Added start (D12), pause (D13), and stop (D4) buttons; Bluetooth RX (D10); LED indicators (D9 active, D11 end); 905nm LEDs; PWM dimming; shielded cables. Scalp mode bypasses 465nm driver.

---

## Expansion Panel Circuit Diagram
```
+----------------------------------------------+
| 24V 5A PSU (Mean Well LRS-100-24)            |
| [1866-3296-ND] + Surge Protector [TL1469-ND] |
|       +24V ----------------+                 |
|       GND -----------------+                 |
|                           |                  |
|                           [10A Fuse]         |
|                           [F2417-ND]         |
+----------------------------------------------+
                    |
                    +-------------------+  
                    |                   |  
                    |  +24V            GND 
                    |   |               |  
                    +---|---------------+  
                        |               |  
                        |   +-----------+--+  
                        |   | Solid-State  |  
                        |   | Relay        |  
                        |   | [Z3050-ND]   |  
                        |   +------+-------+  
                        |          | Control (from Primary D6)
                        |          |  
                        |  +24V   GND 
                        |   |      |  
                        +---+------+---+
                            |      |   |
                            |      |   +----> To Fan (12V, AFB0812HH 60 CFM)
                            |      |        [603-1022-ND]
                            |      |  
                            |      +--------> To LED Drivers
                            |  
                            |  
         +-------------------------------------------------------------+
         | 4x PWM LED Drivers (Recom RCD-24-0.70/PL)  [945-1408-ND]    |
         | Driver 1: 10x 660nm [1497-1286-2-ND]                        |
         | Driver 2: 10x 660nm + 10x 465nm [1497-1279-2-ND]            |
         | Driver 3: 10x 465nm                                         |
         | Driver 4: 15x 850nm [160-1183-ND] + 15x 905nm [VSLY5940-ND] |
         +-------------------------------------------------------------+
                        |  
         +------------------------------------------+
         | 2-Pos Toggle Switch [360-2359-ND]        |
         | Output ----> Mode Sense (to Primary D22) |
         +------------------------------------------+
                        |  
         +------------------------------------------+
         | Shielded 4-Pin Connector [WM2002-ND]     |
         | Pin 1: GND                               |
         | Pin 2: 5V                                |
         | Pin 3: Mode Sense (from Toggle)          |
         | Pin 4: Relay Control (from D6)           |
         +------------------------------------------+
                        |  
                        +----> To Primary Panel (shielded cable)
```

Notes
: Unchanged (2-position toggle, 905nm LEDs, shielded connector).
