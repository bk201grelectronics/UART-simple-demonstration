#include <Arduino.h>

/*
  Simple UART Command Example
  ---------------------------

  What this program does:

  1. The ESP32 talks to the Wokwi Serial Monitor using UART.
  2. You type a command in the Serial Monitor.
  3. The ESP32 reads that command.
  4. If the command is "on", the LED turns ON.
  5. If the command is "off", the LED turns OFF.

  In this example:

    Device A = Wokwi Serial Monitor / Computer
    Device B = ESP32

  UART direction:

    Serial Monitor TX  --->  ESP32 RX
    Serial Monitor RX  <---  ESP32 TX

  In code, Arduino hides the TX/RX details behind:

    Serial

  So when we write:

    Serial.println(...)

  the ESP32 is sending data out through UART TX.

  When we write:

    Serial.available()
    Serial.readStringUntil('\n')

  the ESP32 is checking and reading data received through UART RX.
*/

// GPIO pin connected to the LED
#define LED_PIN 4

/*
  Turn the LED ON.

  digitalWrite HIGH means GPIO4 outputs voltage.
  Current flows through the resistor and LED, so the LED lights up.
*/
void ledTurnOn() { digitalWrite(LED_PIN, HIGH); }

/*
  Turn the LED OFF.

  digitalWrite LOW means GPIO4 outputs 0V.
  No current flows through the LED, so the LED turns off.
*/
void ledTurnOff() { digitalWrite(LED_PIN, LOW); }

void setup() {
  /*
    Start UART communication.

    115200 is the baud rate.
    Both sides must use the same baud rate:

      ESP32 Serial      = 115200
      Serial Monitor    = 115200

    This lets the ESP32 and Serial Monitor understand each other.
  */
  Serial.begin(115200);

  /*
    Configure the LED pin as an output pin.

    This allows the ESP32 to control the LED by setting GPIO4 HIGH or LOW.
  */
  pinMode(LED_PIN, OUTPUT);

  /*
    Start with the LED turned OFF.
  */
  digitalWrite(LED_PIN, LOW);

  /*
    These messages are sent from the ESP32 to the Serial Monitor.

    Direction:

      ESP32 TX  --->  Serial Monitor RX

    You will see these messages printed when the simulation starts.
  */
  Serial.println("UART sample via command example started");
  Serial.println("Type: on");
  Serial.println("Type: off");
}

void loop() {
  /*
    Serial.available() checks whether the ESP32 has received data over UART.

    When you type something in the Serial Monitor and press Enter,
    that text is sent to the ESP32.

    Direction:

      Serial Monitor TX  --->  ESP32 RX

    If data has arrived, Serial.available() becomes true.
  */
  if (Serial.available()) {
    /*
      Read the received UART text until a newline character.

      Pressing Enter in the Serial Monitor sends a newline '\n',
      so this reads one full command line.

      Example:
        User types: on
        command becomes: "on"
    */
    String command = Serial.readStringUntil('\n');

    command.trim();
    command.toLowerCase();

    Serial.print("Received command: ");
    Serial.println(command);

    if (command == "on") {
      ledTurnOn();
      Serial.println("LED is now ON");
    }

    else if (command == "off") {
      ledTurnOff();
      Serial.println("LED is now OFF");
    }
   
    else {
      Serial.println("Unknown command. Type: on or off");
    }
  }
}