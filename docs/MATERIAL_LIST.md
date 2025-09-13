
# Materials List for Two OpenPBM 10x10 Panels

## LEDs (per panel, total 2 panels)
- **Red 660nm LEDs** (40 per panel, 80 total):
  - Part: SunLED XZM2CRK55W-3, LED Red Clear 2SMD, λP=660nm, 1206, ~0.24W at 700mA.
  - DigiKey Part Number: 1497-1286-2-ND
  - Quantity: 80
  - Price: $0.18/unit, ~$14.40 total
- **Blue 465nm LEDs** (30 per panel, 60 total):
  - Part: SunLED XZFBB55W-3, LED Blue Clear 2SMD, λP=465nm, 1206, ~0.24W at 700mA.
  - DigiKey Part Number: 1497-1279-2-ND
  - Quantity: 60
  - Price: $0.29/unit, ~$17.40 total
- **NIR 850nm LEDs** (15 per panel, 30 total):
  - Part: Lite-On Inc. LTE-5206, IR LED 850nm 5mm.
  - DigiKey Part Number: 160-1183-ND
  - Quantity: 30
  - Price: $0.29/unit, ~$8.70 total
- **NIR 905nm LEDs** (15 per panel, 30 total):
  - Part: Vishay VSLY5940, IR LED 905nm 5mm.
  - DigiKey Part Number: VSLY5940-ND
  - Quantity: 30
  - Price: $0.85/unit, ~$25.50 total
- **LED Lenses** (100 per panel, 200 total, 120° for uniformity):
  - Part: Generic 20mm 120° Polycarbonate Lenses (pack of 100 for $25).
  - Source: Amazon (e.g., “20mm LED Lens 120 Degree”)
  - Quantity: 200 (2 packs)
  - Price: $25/pack, ~$50.00 total
- **Total LED Cost:** ~$116.00 for 200 LEDs + lenses

## LED Mounting (per panel)
- **Aluminum PCB Boards** (12" x 12" x 1mm, 2-layer):
  - Part: Bergquist 804087, Thermal Clad IMS, Aluminum 1.6mm, 12" x 18" (cut to 12" x 12").
  - DigiKey Part Number: BER297-ND
  - Quantity: 2
  - Price: $28.28/unit, ~$56.56 total

## Power Supply (per panel)
- **24V 5A DC Power Supply** (120W):
  - Part: Generic 24V 5A Power Supply (CE-certified).
  - Source: Amazon (e.g., WINGONEER 24V 5A Adapter)
  - Quantity: 2
  - Price: $10.00/unit, ~$20.00 total
- **Grounded Surge Protector** (shared):
  - Part: Belkin 6-Outlet Surge Protector, 918 Joules.
  - Source: Amazon (e.g., BSV604tt6)
  - Quantity: 1
  - Price: $12.00/unit, ~$12.00 total

## Drivers (per panel)
- **Constant Current LED Drivers** (700mA, PWM-dimmable):
  - Part: Mean Well LDD-L-700DA, LED Driver 700mA 2-32V PWM.
  - DigiKey Part Number: LDD-L-700DA
  - Quantity: 8 (4 per panel)
  - Price: $6.50/unit, ~$52.00 total

## Heat Handling (per panel)
- **Aluminum Heatsink** (12" x 12"):
  - Part: Wakefield-Vette 657-15ABPE, Heatsink 12" x 1.5" x 0.75".
  - DigiKey Part Number: 345-1047-ND
  - Quantity: 2
  - Price: $14.54/unit, ~$29.08 total
- **12V Fan** (80mm, ~55 CFM):
  - Part: Noctua NF-A8 PWM, Fan 80mm 12VDC, ~55 CFM.
  - DigiKey Part Number: 377-2563-ND
  - Quantity: 2
  - Price: $10.00/unit, ~$20.00 total
- **Temperature Sensor** (auto-shutoff):
  - Part: Analog Devices TMP36GT9Z, Analog Temp Sensor 0.5°C Accuracy.
  - DigiKey Part Number: TMP36GT9Z-ND
  - Quantity: 2
  - Price: $1.50/unit, ~$3.00 total

## Enclosure/Frame (per panel)
- **High-Diffusion Acrylic Sheet** (12" x 12", 3mm, frosted):
  - Part: Acrylite Satinice DF, Acrylic Sheet 12" x 12" x 0.118" Frosted (external, e.g., TAP Plastics).
  - Quantity: 2
  - Price: ~$12.00/unit, ~$24.00 total
- **Aluminum Angle Bars** (1" x 1" x 12", 4 per panel, with mounting holes):
  - Part: Keystone 8118, Aluminum Angle 1" x 1" x 12".
  - DigiKey Part Number: 36-8118-ND
  - Quantity: 8
  - Price: $2.50/unit, ~$20.00 total
- **Reflective Foil** (light bounce):
  - Part: 3M 425 Aluminum Foil Tape, 12" x 12" sheets.
  - DigiKey Part Number: 3M425-ND
  - Quantity: 2
  - Price: $10.00/unit, ~$20.00 total

## Circuitry/Timer
- **Primary Panel:**
  - **Arduino UNO R4 Minima **:
    - Part: Arduino ABX00080, Arduino UNO R4 Minima
    - DigiKey Part Number: 1050-ABX00080-ND
    - Quantity: 1
    - Price: $20.00/unit, ~$20.00 total
  - **16x2 LCD Display** (I2C):
    - Part: Generic HD44780 16x2 I2C LCD, Blue/White Backlight.
    - Source: Amazon (e.g., “16x2 LCD I2C”)
    - Quantity: 1
    - Price: $5.00/unit, ~$5.00 total
  - **3-Position Toggle Switch**:
    - Part: NKK Switches M2032SS1W01, Toggle Switch DPDT 3-Position.
    - DigiKey Part Number: 6281-M2032SS1W01-ND
    - Quantity: 1
    - Price: $6.84/unit, ~$6.84 total
  - **Rotary Encoder** (timer):
    - Part: Bourns PEC11R-4215F-S0024, Encoder 24 Pulses/Rev.
    - DigiKey Part Number: PEC11R-4215F-S0024-ND
    - Quantity: 1
    - Price: $1.95/unit, ~$1.95 total
  - **Push Button (Start)**:
    - Part: C&K PTS645SM43SMTR92, Pushbutton Switch SPST.
    - DigiKey Part Number: CKN9112-1-ND
    - Quantity: 1
    - Price: $0.62/unit, ~$0.62 total
  - **Push Button (Pause)**:
    - Part: C&K PTS645SM43SMTR92, Pushbutton Switch SPST.
    - DigiKey Part Number: CKN9112-1-ND
    - Quantity: 1
    - Price: $0.62/unit, ~$0.62 total
  - **Push Button (Stop)**:
    - Part: C&K PTS645SM43SMTR92, Pushbutton Switch SPST.
    - DigiKey Part Number: CKN9112-1-ND
    - Quantity: 1
    - Price: $0.62/unit, ~$0.62 total
  - **Buzzer** (feedback):
    - Part: CUI Devices CPT-1495C-300, Buzzer 5V 85dB.
    - DigiKey Part Number: 102-3741-ND
    - Quantity: 1
    - Price: $2.00/unit, ~$2.00 total
  - **LED Indicators** (active/end):
    - Part: Lite-On Inc. LTL-307EE, LED Red 5mm.
    - DigiKey Part Number: 160-1145-ND
    - Quantity: 2
    - Price: $0.10/unit, ~$0.20 total
 - **Expansion Panel:**
  - **2-Position Toggle Switch** (body/scalp):
    - Part: NKK Switches M2012SS1W01, Toggle Switch SPDT 2-Position.
    - DigiKey Part Number: 360-2359-ND
    - Quantity: 1
    - Price: $4.22/unit, ~$4.22 total
- **System-Wide:**
  - **Solid-State Relays** (24V DC, 7A):
    - Part: Crydom D1D07, SSR Relay SPST-NO 7A 0-100V.
    - DigiKey Part Number: CC2141-ND
    - Quantity: 2
    - Price: $4.50/unit, ~$9.00 total
  - **Shielded 4-Pin Signal Cables/Connectors**:
    - Part: Molex Mini-Fit Jr. 0039012040, Connector 4-Position (shielded).
    - DigiKey Part Number: WM2002-ND
    - Quantity: 2
    - Price: $0.62/unit, ~$1.24 total
  - **Breadboard/PCB**:
    - Part: Bud Industries BB-32620, Breadboard 600 Points.
    - DigiKey Part Number: 377-2092-ND
    - Quantity: 1 (shared)
    - Price: $9.80/unit, ~$9.80 total

## Miscellaneous
- **Shielded Wire** (EMF reduction):
  - Part: Alpha Wire 6715 RD005, Hook-Up Wire 18AWG Red (shielded).
  - DigiKey Part Number: A6715R-100-ND
  - Quantity: 1 (100 ft roll)
  - Price: $40.23 total
- **10A Fuses**:
  - Part: Littelfuse 0312010.HXP, Fuse 10A 250V Fast Acting.
  - DigiKey Part Number: F2417-ND
  - Quantity: 2
  - Price: $0.94/unit, ~$1.88 total
- **Screws/Nuts** (with mounting holes):
  - Part: Keystone 9900, Screw 4-40 x 1/4".
  - DigiKey Part Number: 36-9900-ND
  - Quantity: 40
  - Price: $0.10/unit, ~$4.00 total
- **Zip Ties**:
  - Part: Panduit PLT1M-M, Cable Tie 4".
  - DigiKey Part Number: 298-1000-ND
  - Quantity: 50
  - Price: $0.12/unit, ~$6.00 total

**Total Estimated Cost for Two POC Panels:** ~$465.50 (excluding shipping/tax, ~$10–20).
