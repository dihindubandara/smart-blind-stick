// Pin definitions
const int TRIG_PIN   = 9;
const int ECHO_PIN   = 10;
const int BUZZER_PIN = 5;
const int LED_PIN    = 13;

// Configuration
const int ALERT_DISTANCE_CM = 25;       // Trigger alert below this distance (cm)
const unsigned long TIMEOUT_US = 30000; // ~5 m max range; avoids 1-second freeze
const int SAMPLE_COUNT = 3;             // Readings averaged to reduce false spikes
const int LOOP_DELAY_MS = 100;          // Delay between measurement cycles

void setup() {
  Serial.begin(9600);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(LED_PIN, OUTPUT);

  digitalWrite(BUZZER_PIN, LOW);
  digitalWrite(LED_PIN, LOW);
}

// Measures distance in cm; returns -1 if out of range or no echo received
int readSingleDistanceCm() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  unsigned long duration = pulseIn(ECHO_PIN, HIGH, TIMEOUT_US);
  if (duration == 0) {
    return -1;
  }

  return (int)(duration * 0.0343 / 2.0);
}

// Averages valid readings to filter out stray ultrasonic spikes
int getFilteredDistanceCm() {
  long sum = 0;
  int validReadings = 0;

  for (int i = 0; i < SAMPLE_COUNT; i++) {
    int reading = readSingleDistanceCm();
    if (reading > 0) {
      sum += reading;
      validReadings++;
    }
    delay(15); // Brief gap so echoes from the previous pulse die out
  }

  if (validReadings == 0) {
    return -1;
  }

  return (int)(sum / validReadings);
}

void loop() {
  int distanceCm = getFilteredDistanceCm();

  if (distanceCm == -1) {
    Serial.println("Distance: Out of range");
    digitalWrite(BUZZER_PIN, LOW);
    digitalWrite(LED_PIN, LOW);
  } else {
    Serial.print("Distance: ");
    Serial.print(distanceCm);
    Serial.println(" cm");

    if (distanceCm < ALERT_DISTANCE_CM) {
      digitalWrite(BUZZER_PIN, HIGH);
      digitalWrite(LED_PIN, HIGH);
    } else {
      digitalWrite(BUZZER_PIN, LOW);
      digitalWrite(LED_PIN, LOW);
    }
  }

  delay(LOOP_DELAY_MS);
}
