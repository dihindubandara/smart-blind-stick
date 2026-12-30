# Smart Blind Stick

**Completed · January–February 2025 · General Sir John Kotelawala Defence University**

This student team built a prototype to help people with visual impairments notice nearby obstacles. An ultrasonic sensor measures distance. When the average falls below **25 cm**, the stick activates a buzzer and lights an LED.

**Third place** in the undergraduate category at the IGNITE Engineering Exhibition 2025.

> **Prototype limitation**  
> Silence does not mean the path is clear. The firmware turns both alerts off when it receives no usable echo. This prototype should not be relied on as a sole navigation aid.

## How the alert works

The [Arduino sketch](src/smart_blind_stick/smart_blind_stick.ino) sends three trigger pulses per cycle. For each pulse, it waits up to 30 ms for an echo and converts the round-trip time to whole centimetres. It averages only positive readings and discards any fractional part of the average.

| Readings in one cycle (cm) | Serial Monitor | Buzzer and LED |
| --- | --- | --- |
| 20, missing, 24 | `Distance: 22 cm` | On |
| 24, 25, 25 | `Distance: 24 cm` | On |
| 20, 25, 30 | `Distance: 25 cm` | Off |
| All missing | `Distance: Out of range` | Off |

The sketch pauses for 15 ms after each sample and 100 ms after updating the outputs. Echo wait times also contribute to the cycle length.

## Pin assignments

| Signal | Digital pin | Direction at the controller |
| --- | --- | --- |
| Ultrasonic trigger | D9 | Output |
| Ultrasonic echo | D10 | Input |
| Buzzer control | D5 | Output, active high |
| LED control | D13 | Output, active high |

These assignments come from the firmware. The original board and sensor models are unspecified. Check the voltage levels and output driver requirements for your hardware before wiring.

## Run a bench demonstration

1. Open [smart_blind_stick.ino](src/smart_blind_stick/smart_blind_stick.ino) in the Arduino IDE.
2. Select the connected board and port, then verify and upload the sketch.
3. Open the Serial Monitor at **9600 baud**.
4. With the prototype stationary, move a flat target from about 40 cm to 15 cm away. Compare the displayed readings with the table above. Move the target back and check that both outputs switch off at 25 cm or above.

## Test the firmware logic

The [C++ test](tests/alert_test.cpp) runs the sketch with simulated echo pulses. It checks startup, the 25 cm boundary, averaging, missing echoes and recovery. Run from the repository root with a C++17 compiler.

```sh
g++ -std=c++17 -Wall -Wextra -pedantic tests/alert_test.cpp -o alert_test
./alert_test
```

These checks cover the program logic. Physical detection range, timing and reliability require hardware testing.
