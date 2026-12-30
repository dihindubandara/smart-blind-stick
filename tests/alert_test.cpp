// Run the original sketch with simulated echo pulses and digital pins.
#include <array>
#include <cassert>
#include <iostream>
#include <string>

constexpr int LOW = 0, HIGH = 1, INPUT = 0, OUTPUT = 1;
std::array<int, 14> pins{}, modes{};
std::array<unsigned long, 3> echoes{};
size_t sample;

struct SerialMock {
  std::string line;
  void begin(int baud) { assert(baud == 9600); }
  void print(const char* message) { line += message; }
  void print(int value) { line += std::to_string(value); }
  void println(const char* message) { print(message); }
} Serial;

void pinMode(int pin, int mode) { modes.at(pin) = mode; }
void digitalWrite(int pin, int value) { pins.at(pin) = value; }
void delay(int) {}
void delayMicroseconds(int) {}
unsigned long pulseIn(int pin, int level, unsigned long timeout) {
  assert(pin == 10 && level == HIGH && timeout == 30000);
  return echoes.at(sample++);
}

#include "../src/smart_blind_stick/smart_blind_stick.ino"

void check(std::array<unsigned long, 3> pulses, const char* expected, int alert) {
  echoes = pulses;
  sample = 0;
  Serial.line.clear();
  loop();
  assert(sample == 3);
  assert(Serial.line == std::string("Distance: ") + expected);
  assert(pins[5] == alert && pins[13] == alert);
  std::cout << "PASS  " << Serial.line << "  alert=" << alert << '\n';
}

int main() {
  setup();
  assert(modes[9] == OUTPUT && modes[10] == INPUT);
  assert(modes[5] == OUTPUT && modes[13] == OUTPUT);
  assert(pins[5] == LOW && pins[13] == LOW);
  check({1400, 1400, 1400}, "24 cm", HIGH);
  check({1460, 1460, 1460}, "25 cm", LOW);
  check({1750, 1750, 1750}, "30 cm", LOW);
  check({1170, 0, 1750}, "25 cm", LOW);
  check({0, 1170, 0}, "20 cm", HIGH);
  check({0, 0, 0}, "Out of range", LOW);
  check({1400, 1460, 1460}, "24 cm", HIGH);
}
