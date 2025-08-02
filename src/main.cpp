// ESP32 Code - Serial Communication
#include <Arduino.h>

// Define GPIO pins for LEDs
const int thumbLedPin = 27;
const int indexLedPin = 2;
const int middleLedPin = 25;
const int ringLedPin = 33;
const int pinkyLedPin = 32;

String inputString = "";
bool stringComplete = false;

void processCommand(String command);

void setup()
{
  Serial.begin(115200);

  // Initialize LED pins
  pinMode(thumbLedPin, OUTPUT);
  pinMode(indexLedPin, OUTPUT);
  pinMode(middleLedPin, OUTPUT);
  pinMode(ringLedPin, OUTPUT);
  pinMode(pinkyLedPin, OUTPUT);

  // Turn off all LEDs initially
  digitalWrite(thumbLedPin, LOW);
  digitalWrite(indexLedPin, LOW);
  digitalWrite(middleLedPin, LOW);
  digitalWrite(ringLedPin, LOW);
  digitalWrite(pinkyLedPin, LOW);

  Serial.println("ESP32 Ready - Serial Communication");
  inputString.reserve(200);
}

void loop()
{
  // Check for serial data
  while (Serial.available())
  {
    char inChar = (char)Serial.read();

    if (inChar == '\n')
    {
      stringComplete = true;
    }
    else
    {
      inputString += inChar;
    }
  }

  // Process command when complete
  if (stringComplete)
  {
    processCommand(inputString);
    inputString = "";
    stringComplete = false;
  }
}

void processCommand(String command)
{
  command.trim(); // Remove whitespace

  if (command == "thumb_on")
  {
    digitalWrite(thumbLedPin, HIGH);
    Serial.println("Price - 300");
  }
  else if (command == "thumb_off")
  {
    digitalWrite(thumbLedPin, LOW);
    Serial.println("Thumb LED is OFF");
  }
  else if (command == "index_on")
  {
    digitalWrite(indexLedPin, HIGH);
    Serial.println("Index finger LED is ON");
  }
  else if (command == "index_off")
  {
    digitalWrite(indexLedPin, LOW);
    Serial.println("Index finger LED is OFF");
  }
  else if (command == "middle_on")
  {
    digitalWrite(middleLedPin, HIGH);
    Serial.println("Middle finger LED is ON");
  }
  else if (command == "middle_off")
  {
    digitalWrite(middleLedPin, LOW);
    Serial.println("Middle finger LED is OFF");
  }
  else if (command == "ring_on")
  {
    digitalWrite(ringLedPin, HIGH);
    Serial.println("Ring finger LED is ON");
  }
  else if (command == "ring_off")
  {
    digitalWrite(ringLedPin, LOW);
    Serial.println("Ring finger LED is OFF");
  }
  else if (command == "pinky_on")
  {
    digitalWrite(pinkyLedPin, HIGH);
    Serial.println("Pinky finger LED is ON");
  }
  else if (command == "pinky_off")
  {
    digitalWrite(pinkyLedPin, LOW);
    Serial.println("Pinky finger LED is OFF");
  }
  else if (command == "all_off")
  {
    digitalWrite(thumbLedPin, LOW);
    digitalWrite(indexLedPin, LOW);
    digitalWrite(middleLedPin, LOW);
    digitalWrite(ringLedPin, LOW);
    digitalWrite(pinkyLedPin, LOW);
    Serial.println("All LEDs are OFF");
  }
  else if (command == "status")
  {
    String status = "LED Status: ";
    status += "Thumb:" + String(digitalRead(thumbLedPin)) + " ";
    status += "Index:" + String(digitalRead(indexLedPin)) + " ";
    status += "Middle:" + String(digitalRead(middleLedPin)) + " ";
    status += "Ring:" + String(digitalRead(ringLedPin)) + " ";
    status += "Pinky:" + String(digitalRead(pinkyLedPin));
    Serial.println(status);
  }
  else
  {
    Serial.println("Unknown command: " + command);
  }
}