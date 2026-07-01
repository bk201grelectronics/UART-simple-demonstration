# UART Command Example with ESP32

This project is a simple UART example using an ESP32-S3 in Wokwi.

The goal is to understand how UART works in a simple and practical way.

In this example, we use the Wokwi Serial Monitor to send commands to the ESP32.

When we type `on`, the ESP32 turns the LED on.

When we type `off`, the ESP32 turns the LED off.

## What is UART?

UART is a simple communication method that lets two devices send and receive data.

UART normally uses two main wires:

```txt
TX = transmit
RX = receive
```

The basic connection is:

```txt
Device A TX  --->  Device B RX
Device A RX  <---  Device B TX
GND          ---   GND
```

TX always connects to the other device's RX.

RX always connects to the other device's TX.

## What we used in this project

In this project:

```txt
Device A = Wokwi Serial Monitor / Computer
Device B = ESP32
```

The Serial Monitor sends text commands to the ESP32.

The ESP32 reads those commands and controls an LED.

## What the circuit does

The LED is connected to GPIO4.

When the ESP32 receives the command:

```txt
on
```

GPIO4 becomes HIGH and the LED turns on.

When the ESP32 receives the command:

```txt
off
```

GPIO4 becomes LOW and the LED turns off.

## Circuit connections

Connect the LED circuit like this:

```txt
ESP32 GPIO4  --->  resistor 220 ohm  --->  LED anode
LED cathode  --->  ESP32 GND
```

The LED has two sides:

```txt
A = anode, positive side
C = cathode, negative side
```

The resistor is used to limit current and protect the LED.

## UART connections in Wokwi

In this example, we do not manually connect UART wires.

Wokwi already connects the ESP32 to the Serial Monitor using these lines in `diagram.json`:

```json
["esp:TX", "$serialMonitor:RX", "", []],
["esp:RX", "$serialMonitor:TX", "", []]
```

This means:

```txt
ESP32 TX  --->  Serial Monitor RX
ESP32 RX  <---  Serial Monitor TX
```

So when the ESP32 prints text, it goes from ESP32 TX to the Serial Monitor.

When we type text in the Serial Monitor, it goes from the Serial Monitor TX to the ESP32 RX.

## diagram.json

```json
{
  "version": 1,
  "author": "sameer",
  "editor": "wokwi",
  "parts": [
    {
      "type": "board-esp32-s3-devkitc-1",
      "id": "esp",
      "top": -9.78,
      "left": 33.37,
      "attrs": {}
    },
    {
      "type": "wokwi-led",
      "id": "led1",
      "top": 82.8,
      "left": 263,
      "attrs": {
        "color": "red"
      }
    },
    {
      "type": "wokwi-resistor",
      "id": "r1",
      "top": 42.35,
      "left": 192,
      "attrs": {
        "value": "220"
      }
    }
  ],
  "connections": [
    ["esp:TX", "$serialMonitor:RX", "", []],
    ["esp:RX", "$serialMonitor:TX", "", []],

    ["esp:4", "r1:1", "green", ["h-57.65", "v-96", "h182.4", "v96"]],
    ["r1:2", "led1:A", "green", ["v9.6", "h171.6", "v86.4", "h-76.8"]],
    ["led1:C", "esp:GND.1", "green", ["v172.8", "h-326", "v-9.6"]]
  ],
  "dependencies": {}
}
```

![1782931434886](image/README/1782931434886.png)

## main.cpp

```cpp
#include <Arduino.h>


#define LED_PIN 4

void ledTurnOn() {
  digitalWrite(LED_PIN, HIGH);
}

void ledTurnOff() {
  digitalWrite(LED_PIN, LOW);
}

void setup() {

  Serial.begin(115200);

  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  Serial.println("UART sample via command example started");
  Serial.println("Type: on");
  Serial.println("Type: off");
}

void loop() {
  
  if (Serial.available()) {
  
    String command = Serial.readStringUntil('\n');

  
    command.trim();
    command.toLowerCase();
    Serial.print("Received command: ");
    Serial.println(command);

    if (command == "on") {
      ledTurnOn();
      Serial.println("LED is now ON");
    } else if (command == "off") {
      ledTurnOff();
      Serial.println("LED is now OFF");
    } else {
      Serial.println("Unknown command. Type: on or off");
    }
  }
}
```

## How to run

Make sure PlatformIO is installed.

From the project folder, run:

```bash
pio run -t clean
pio run
```

Then start the Wokwi simulation.

Open the Serial Monitor.

Type:

```txt
on
```

Press Enter.

The LED should turn on.

Then type:

```txt
off
```

Press Enter.

The LED should turn off.

## What we learned

UART lets devices send and receive text or data.

In Arduino code, `Serial` is used for UART communication with the Serial Monitor.

This line starts UART:

```cpp
Serial.begin(115200);
```

This sends data from the ESP32 to the Serial Monitor:

```cpp
Serial.println("Hello");
```

This checks if the ESP32 received data:

```cpp
Serial.available()
```

This reads the received data:

```cpp
Serial.readStringUntil('\n')
```

In this project, UART receives a command, and GPIO controls the LED.

The full flow is:

```txt
User types command
Serial Monitor sends command over UART
ESP32 receives command
ESP32 checks the command
ESP32 controls GPIO4
LED turns on or off
```

## Summary

This is a simple practical UART project.

The Serial Monitor acts like one UART device.

The ESP32 acts like the other UART device.

The command travels over UART.

The ESP32 uses the command to control an LED.
