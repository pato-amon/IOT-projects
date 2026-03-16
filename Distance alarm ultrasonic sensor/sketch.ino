// Define Pins
const int trigPin = 5;
const int echoPin = 18;
const int buzzerPin = 19;
const int ledPin = 21;

// Define Variables
long duration;
int distance;
int safetyDistance = 20; // Alert if something is closer than 20cm

void setup() {
  Serial.begin(115200);
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(buzzerPin, OUTPUT);
  pinMode(ledPin, OUTPUT);
}

void loop() {
  // Clear the trigPin
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  // Send a 10 microsecond pulse
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  // Read the echoPin (returns travel time in microseconds)
  duration = pulseIn(echoPin, HIGH);

  // Calculate distance in cm
  distance = duration * 0.034 / 2;

  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.println(" cm");

  // Logic: Is it too close?
  if (distance <= safetyDistance) {
    digitalWrite(ledPin, HIGH);
    tone(buzzerPin, 1000); // Make a sound at 1000Hz
  } else {
    digitalWrite(ledPin, LOW);
    noTone(buzzerPin);     // Stop the sound
  }

  delay(100); // Small delay for stability
}