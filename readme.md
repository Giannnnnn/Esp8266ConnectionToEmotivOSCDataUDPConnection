Receive Emotiv Performance Metrics (PM) via OSC over UDP on an ESP8266. Covers IP selection, unicast vs. broadcast, and ready-to-use code.

Topology
[Emotiv BCI/Studio on PC]  ──UDP/OSC──>  [ESP8266]
        192.168.3.22                        192.168.3.40
                 \________________ same LAN / subnet (192.168.3.0/24)


Port: 8500 (both sides)
Protocol: UDP
Recommended: Unicast (PC → ESP IP)

Requirements
Board: ESP8266 (NodeMCU, Wemos D1 mini, etc.)
Arduino IDE with esp8266 by ESP8266 Community (Boards Manager)[LINK](http://arduino.esp8266.com/stable/package_esp8266com_index.json)

Libraries:
ESP8266WiFi.h (ships with core)
WiFiUdp.h (ships with core)
OSCMessage.h / OSCBundle.h (CNMAT OSC library) [LINK](https://docs.arduino.cc/libraries/osc)

Quick Start (Unicast)
Flash the ESP8266 with the sketch below.
It connects to Wi-Fi, listens on UDP 8500, and decodes /met messages.
In Emotiv BCI/Studio → OSC:

Target IP: ESP’s IP (shown on Serial, e.g., 192.168.3.40)
Port: 8500
Protocol: UDP

Watch the Serial Monitor for labeled PM values.
