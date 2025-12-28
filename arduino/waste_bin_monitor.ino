const int trigPin = 9;
const int echoPin = 10;

long duration;
float distance;

const int binHeight = 30;   // Height of your dustbin in cm (change as needed)

void setup() {
  Serial.begin(9600);
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  Serial.println("Smart Dustbin Waste Level Detection");
  Serial.println("-----------------------------------");
}

void loop() {

  // Trigger pulse
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  // Read echo
  duration = pulseIn(echoPin, HIGH);

  // Calculate distance to waste
  distance = duration * 0.034 / 2;

  // Limit: distance should not exceed bin height
  if (distance > binHeight) distance = binHeight;

  // Calculate waste level (%)
  int wasteLevel = map(binHeight - distance, 0, binHeight, 0, 100);

  // Show Output
  Serial.print("Distance from waste: ");
  Serial.print(distance);
  Serial.print(" cm  |  Waste Level: ");
  Serial.print(wasteLevel);
  Serial.println(" %");

  delay(700);
}
