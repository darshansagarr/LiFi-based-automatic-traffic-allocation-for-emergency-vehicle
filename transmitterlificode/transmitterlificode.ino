// Motor driver pin definitions
#define in1 3
#define in2 5
#define in3 6
#define in4 11
#define laserPin 9  // Li-Fi Transmitter (Laser Light)

// Variables
int command = 0; // Stores received command
int Speed = 204; // Speed range: 0 - 255

void setup() {
  pinMode(in1, OUTPUT);
  pinMode(in2, OUTPUT);
  pinMode(in3, OUTPUT);
  pinMode(in4, OUTPUT);
  pinMode(laserPin, OUTPUT);
  
  Serial.begin(9600);
  Serial.println("Ambulance Li-Fi Transmitter Ready!");
}

void loop() {
  if (Serial.available() > 0) {
    command = Serial.read();
    Serial.print("Command Received: ");
    Serial.println((char)command); // Debugging output

    handleCommand(command);
  }
}

// Function to handle commands
void handleCommand(char command) {
  switch (command) {
    case 'F': forward(); break;
    case 'B': back(); break;
    case 'L': left(); break;
    case 'R': right(); break;
    case 'G': forwardleft(); break;
    case 'I': forwardright(); break;
    case 'H': backleft(); break;
    case 'J': backright(); break;
    case 'S': brakeOn(); break;
    
    // Speed Control
    case '0': Speed = 100; break;
    case '1': Speed = 140; break;
    case '2': Speed = 153; break;
    case '3': Speed = 165; break;
    case '4': Speed = 178; break;
    case '5': Speed = 191; break;
    case '6': Speed = 204; break;
    case '7': Speed = 216; break;
    case '8': Speed = 229; break;
    case '9': Speed = 242; break;
    case 'q': Speed = 255; break;

    // Li-Fi Laser Control using Front Light button
    case 'W': digitalWrite(laserPin, HIGH); Serial.println("Laser ON"); break;
    case 'w': digitalWrite(laserPin, LOW); Serial.println("Laser OFF"); break;

    // Stop Movement when button is released
    case 'X': Stop(); break;
    
    default: Serial.println("Unknown Command"); break;
  }
}

// Motor Movement Functions (Stops when button is released)
void forward() { 
  Stop();
  analogWrite(in1, Speed);
  analogWrite(in3, Speed);
  Serial.println("Moving Forward");
}

void back() { 
  Stop();
  analogWrite(in2, Speed);
  analogWrite(in4, Speed);
  Serial.println("Moving Backward");
}

void left() { 
  Stop();
  analogWrite(in3, Speed);
  analogWrite(in2, Speed);
  Serial.println("Turning Left");
}

void right() { 
  Stop();
  analogWrite(in4, Speed);
  analogWrite(in1, Speed);
  Serial.println("Turning Right");
}

void forwardleft() { 
  Stop();
  analogWrite(in1, Speed / 2);
  analogWrite(in3, Speed);
  Serial.println("Forward Left");
}

void forwardright() { 
  Stop();
  analogWrite(in1, Speed);
  analogWrite(in3, Speed / 2);
  Serial.println("Forward Right");
}

void backright() { 
  Stop();
  analogWrite(in2, Speed);
  analogWrite(in4, Speed / 2);
  Serial.println("Backward Right");
}

void backleft() { 
  Stop();
  analogWrite(in2, Speed / 2);
  analogWrite(in4, Speed);
  Serial.println("Backward Left");
}

// Stop Function (Stops Movement Immediately)
void Stop() {
  digitalWrite(in1, LOW);
  digitalWrite(in2, LOW);
  digitalWrite(in3, LOW);
  digitalWrite(in4, LOW);
  Serial.println("Motors Stopped");
}

// Braking Function
void brakeOn() {
  Serial.println("Braking...");
  digitalWrite(in1, HIGH);
  digitalWrite(in2, HIGH);
  digitalWrite(in3, HIGH);
  digitalWrite(in4, HIGH);
  delay(30); // Short delay for quick response
  Stop();
}
