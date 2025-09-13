# Circuit Diagrams for Primary and Expansion 10x10 Panels

## Primary Panel Circuit Diagram
```

+----------------------------------------------+
| 24V 5A PSU (Generic)                         |
| [WINGONEER 24V 5A Adapter]                   |
| + Surge Protector [BSV604tt6]                |
|       +24V ----------------+                 |
|       GND -----------------+                 |
|                           |                  |
|                           [630mA Fuse]       |
|                           [486-1694-ND]      |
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
                        |   | [CC2141-ND]  |  
                        |   +------+-------+  
                        |          | Control (to Arduino D5)
                        |          |  
                        |  +24V   GND 
                        |   |      |  
                        +---+------+---+
                            |      |   |
                            |      |   +----> To Fan (12V, Noctua NF-A8 PWM)
                            |      |        [377-2563-ND]
                            |      |  
                            |      +--------> To LED Drivers (PWM on D6)
                            |  
                            |  
         +-------------------------------------------------------------+
         | 4x PWM LED Drivers (Mean Well LDD-L-700DA) [LDD-L-700DA]    |
         | Driver 1: 20x 660nm [1497-1286-2-ND]                       |
         | Driver 2: 20x 660nm + 20x 465nm [1497-1279-2-ND]           |
         | Driver 3: 20x 465nm                                        |
         | Driver 4: 15x 850nm [160-1183-ND] + 15x 905nm [VSLY5940-ND]|
         +-------------------------------------------------------------+
                        |  
                        |  
         +--------------------------------------------------+
         | Arduino UNO R4 Minima [ABX00080]                 |
         | D2 ----> Rotary Encoder A [PEC11R-4215F-S0024-ND] |
         | D3 ----> Rotary Encoder B [PEC11R-4215F-S0024-ND] |
         | D4 ----> Stop Button [CKN9112-1-ND]              |
         | D5 ----> Relay 1 (Primary) [CC2141-ND]           |
         | D6 ----> PWM for LED Drivers [LDD-L-700DA]       |
         | D8 ----> Buzzer [102-3741-ND]                    |
         | D9 ----> LED Active [160-1145-ND]                |
         | D11 ---> LED End [160-1145-ND]                   |
         | D12 ---> Pause Button [CKN9112-1-ND]             |
         | D13 ---> Start Button [CKN9112-1-ND]             |
         | A0 ----> TMP36 Sensor [TMP36GT9Z-ND]             |
         | A1 ----> 3-Position Toggle [360-2367-ND]         |
         | A4 ----> I2C SDA (LCD, Mux) [16x2 LCD I2C]       |
         | A5 ----> I2C SCL (LCD, Mux) [16x2 LCD I2C]       |
         +--------------------------------------------------+
                        |  
         +------------------------------------------+
         | PCA9548 I2C Mux [296-1651-1-ND]          |
         | SDA ----> Arduino A4                     |
         | SCL ----> Arduino A5                     |
         | A0-A2 --> Address (0x70)                 |
         | SD0-SC7 --> Expansion Bus Channels       |
         +------------------------------------------+
                        |  
         +------------------------------------------+
         | Phoenix Contact PT 2.5 [277-5974-ND]     |
         | Pin 1: GND                               |
         | Pin 2: 3.3V                              |
         | Pin 3: SDA (from PCA9548 SD0-SD7)        |
         | Pin 4: SCL (from PCA9548 SC0-SC7)        |
         +------------------------------------------+
                        |  
                        +----> To Expansion Panels (Qwiic cables)

```
**Notes**
 * PSU: Generic 24V 5A (Amazon, WINGONEER); surge protector (Belkin, BSV604tt6).
 * Fuse: Schurter 0034.3115 (630mA, 486-1694-ND).
 * Fan: Noctua NF-A8 PWM (377-2563-ND, 12V, ~55 CFM).
 * Drivers: Mean Well LDD-L-700DA (700mA, PWM on D6). LED counts adjusted to match BOM (80x 660nm, 60x 465nm, 30x 850nm, 30x 905nm across both panels).
 * Arduino: UNO R4 Minima [ABX00080]. D6 for PWM, D7 for mode sense (no D22). Bluetooth removed; no D10.
 * Scalp mode (mode = 1) bypasses 465nm driver via code logic.
 * Replaced Qwiic connector with PCA9548 mux (address 0x70) and Phoenix Contact terminal block for fan-out to 15 expansions.
 * Added 4.7kΩ pull-ups (A104444CT-ND) on SDA/SCL for bus stability.
 * I2C Setup: A4/A5 to PCA9548, which branches to 8 sub-buses (SD0/SC0 to SD7/SC7). Each sub-bus supports 2 expansions (PCA9555 at 0x20–0x2E). Qwiic cables connect to terminal block.
 * Power: 3.3V from UNO R4 Minima to PCA9548 and expansions via Qwiic (<50mA each). 24V PSU local for LEDs/relays/fans.

---

## Expansion Panel Circuit Diagram
```

+----------------------------------------------+
| 24V 5A PSU (Generic)                         |
| [WINGONEER 24V 5A Adapter]                   |
| + Surge Protector [BSV604tt6]                |
|       +24V ----------------+                 |
|       GND -----------------+                 |
|                           |                  |
|                           [630mA Fuse]       |
|                           [486-1694-ND]      |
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
                        |   | [CC2141-ND]  |  
                        |   +------+-------+  
                        |          | Control (from PCA9555 GPIO1)
                        |          |  
                        |  +24V   GND 
                        |   |      |  
                        +---+------+---+
                            |      |   |
                            |      |   +----> To Fan (12V, Noctua NF-A8 PWM)
                            |      |        [377-2563-ND]
                            |      |  
                            |      +--------> To LED Drivers
                            |  
                            |  
         +-------------------------------------------------------------+
         | 4x PWM LED Drivers (Mean Well LDD-L-700DA) [LDD-L-700DA]    |
         | Driver 1: 20x 660nm [1497-1286-2-ND]                       |
         | Driver 2: 20x 660nm + 20x 465nm [1497-1279-2-ND]           |
         | Driver 3: 20x 465nm                                        |
         | Driver 4: 15x 850nm [160-1183-ND] + 15x 905nm [VSLY5940-ND]|
         +-------------------------------------------------------------+
                        |  
         +------------------------------------------+
         | PCA9555 I2C Expander [296-1651-1-ND]     |
         | SDA ----> Qwiic Pin 3                    |
         | SCL ----> Qwiic Pin 4                    |
         | GPIO0 --> 2-Pos Toggle [360-2359-ND]     |
         | GPIO1 --> Relay Control [CC2141-ND]      |
         | A0-A2 --> Address (0x20-0x2E)            |
         +------------------------------------------+
                        |  
         +------------------------------------------+
         | Qwiic Connector (4-pin) [CAB-14686]      |
         | Pin 1: GND                               |
         | Pin 2: 3.3V                              |
         | Pin 3: SDA (to PCA9555)                  |
         | Pin 4: SCL (to PCA9555)                  |
         +------------------------------------------+
                        |  
                        +----> To Primary Panel (Qwiic cable)

```

**Notes**
 * Qwiic connector direct to PCA9555 (no terminal block). PWM fixed at 50% (adjustable via PCA9555 GPIO2 if needed).
 * I2C Setup: PCA9555 (0x20–0x2E, set via A0–A2 jumpers). GPIO0 reads toggle (HIGH=Body, LOW=Scalp), GPIO1 drives relay.
 * Power: 3.3V from primary via Qwiic. 24V local for LEDs/relays/fans.
 * Scalp Mode: Bypasses 465nm driver (code logic).
 * Same PSU, fuse, and fan as Primary Panel.
 * Drivers: Mean Well LDD-L-700DA; same LED distribution as Primary.
 * Toggle: 2-position (NKK M2012SS1W01, 360-2359-ND) for Body/Scalp, wired to D7.
 * Relay control from Primary D6; mode sense to D7 (no D22).
