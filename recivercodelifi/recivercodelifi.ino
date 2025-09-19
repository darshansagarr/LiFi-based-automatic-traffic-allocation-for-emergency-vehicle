// Traffic light pins for 3 poles
const int red1 = 3, yellow1 = 4, green1 = 5;
const int red2 = 6, yellow2 = 7, green2 = 8;
const int red3 = 9, yellow3 = 10, green3 = 11;

const int solarPin = A0; // Solar panel input

void setup() {
  pinMode(red1, OUTPUT); pinMode(yellow1, OUTPUT); pinMode(green1, OUTPUT);
  pinMode(red2, OUTPUT); pinMode(yellow2, OUTPUT); pinMode(green2, OUTPUT);
  pinMode(red3, OUTPUT); pinMode(yellow3, OUTPUT); pinMode(green3, OUTPUT);

  Serial.begin(9600);
}

void loop() {
  int solarValue = analogRead(solarPin);  // Read solar panel output
  Serial.println(solarValue);  // Debugging (view in Serial Monitor)

  if (solarValue > 500) {  // Li-Fi signal detected (adjust threshold)
    activateEmergencyMode();  // Make one path Green, others Red
  } else {
    normalTrafficCycle();  // Continue normal cycle
  }
}

void normalTrafficCycle() {
  // Pole 1 Green, Pole 2 Red, Pole 3 Red
  digitalWrite(green1, HIGH); digitalWrite(red1, LOW);
  digitalWrite(red2, HIGH); digitalWrite(red3, HIGH);
  delay(5000);
  digitalWrite(green1, LOW);
  
  // Pole 1 Yellow
  digitalWrite(yellow1, HIGH);
  delay(2000);
  digitalWrite(yellow1, LOW);

  // Pole 1 Red, Pole 2 Green
  digitalWrite(red1, HIGH);
  digitalWrite(green2, HIGH); digitalWrite(red2, LOW);
  delay(5000);
  digitalWrite(green2, LOW);

  // Pole 2 Yellow
  digitalWrite(yellow2, HIGH);
  delay(2000);
  digitalWrite(yellow2, LOW);

  // Pole 2 Red, Pole 3 Green
  digitalWrite(red2, HIGH);
  digitalWrite(green3, HIGH); digitalWrite(red3, LOW);
  delay(5000);
  digitalWrite(green3, LOW);

  // Pole 3 Yellow
  digitalWrite(yellow3, HIGH);
  delay(2000);
  digitalWrite(yellow3, LOW);

  // Pole 3 Red
  digitalWrite(red3, HIGH);
}

void activateEmergencyMode() {
  Serial.println("🚑 Emergency Mode Activated!");

  // Ambulance path is Green, others are Red
  digitalWrite(red1, HIGH);
  digitalWrite(red2, HIGH);
  digitalWrite(green3, HIGH);  // Assuming Pole 3 is ambulance path

  delay(8000);  // Hold emergency mode for 8 sec

  // Reset to normal
  digitalWrite(green3, LOW);
}
