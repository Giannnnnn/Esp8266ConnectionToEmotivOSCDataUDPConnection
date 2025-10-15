#include <ESP8266WiFi.h>
#include <WiFiUdp.h>
#include <OSCBundle.h>

const char* SSID = "NETWORK WIFI ID";
const char* PASS = "NETWORK WIFI PASSWORD";

const int LOCAL_PORT = 8500; // ESP32 listens here (match Emotiv "OSC Out" port)
const char* SERVER_IP = "192.168.XX.XX"; // change to your server’s IP (PC running Emotiv)

WiFiUDP Udp;
void setup() {
  Serial.begin(115200);
  WiFi.mode(WIFI_STA);
  WiFi.begin(SSID, PASS);
  while (WiFi.status() != WL_CONNECTED) { delay(300); Serial.print("."); }
  Serial.printf("\nESP8266 IP: %s\n", WiFi.localIP().toString().c_str());
  Udp.begin(LOCAL_PORT);
  Serial.printf("Listening UDP on %d\n", LOCAL_PORT);
}

void loop() {
  recvOsc(); // handle incoming OSC
}

void recvOsc() {
  int size = Udp.parsePacket();
  if (size <= 0) return;

  OSCBundle bundle;
  while (size--) bundle.fill(Udp.read());

  if (!bundle.hasError()) {
    bundle.route("/fac/eyeAct", processFEEyeAct);
    bundle.route("/fac/uAct",   processFEUAct);
    bundle.route("/fac/lAct",   processFELAct);
    bundle.route("/com",        processMC);
    bundle.route("/met",        processPM);
  }
}


// ---------- your handlers (unchanged from your code) ----------
void processFEEyeAct(OSCMessage &msg, int addrOffset) {
  if (msg.match("/lookL", addrOffset))   Serial.println("FE - Look Left");
  else if (msg.match("/lookR", addrOffset)) Serial.println("FE - Look Right");
  else if (msg.match("/blink", addrOffset)) Serial.println("FE - Blink");
  else if (msg.match("/winkL", addrOffset)) Serial.println("FE - Wink Left");
  else if (msg.match("/winkR", addrOffset)) Serial.println("FE - Wink Right");
}

void processFEUAct(OSCMessage &msg, int addrOffset) {
  if (msg.match("/frown", addrOffset))       { Serial.print("FE - Frown: "); }
  else if (msg.match("/surprise", addrOffset)){ Serial.print("FE - Surprise: "); }
  if (msg.isFloat(0)) { Serial.println(msg.getFloat(0)); }
}

void processFELAct(OSCMessage &msg, int addrOffset) {
  if (msg.match("/clench", addrOffset))         Serial.print("FE - Clench: ");
  else if (msg.match("/laugh", addrOffset))     Serial.print("FE - Laugh: ");
  else if (msg.match("/smile", addrOffset))     Serial.print("FE - Smile: ");
  else if (msg.match("/smirkLeft", addrOffset)) Serial.print("FE - Smirk Left: ");
  else if (msg.match("/smirkRight", addrOffset))Serial.print("FE - Smirk Right: ");
  if (msg.isFloat(0)) { Serial.println(msg.getFloat(0)); }
}

void processMC(OSCMessage &msg, int addrOffset) {
  const char* label = nullptr;
  if (msg.match("/neutral", addrOffset)) label = "MC - Neutral: ";
  else if (msg.match("/push", addrOffset)) label = "MC - Push: ";
  else if (msg.match("/pull", addrOffset)) label = "MC - Pull: ";
  else if (msg.match("/left", addrOffset)) label = "MC - Left: ";
  else if (msg.match("/right", addrOffset)) label = "MC - Right: ";
  else if (msg.match("/lift", addrOffset)) label = "MC - lift: ";
  else if (msg.match("/drop", addrOffset)) label = "MC - drop: ";
  else if (msg.match("/rotateLeft", addrOffset)) label = "MC - rotateLeft: ";
  else if (msg.match("/rotateRight", addrOffset)) label = "MC - rotateRight: ";
  else if (msg.match("/rotateClockwise", addrOffset)) label = "MC - rotateClockwise: ";
  else if (msg.match("/rotateCounterClockwise", addrOffset)) label = "MC - rotateCounterClockwise: ";
  else if (msg.match("/rotateForwards", addrOffset)) label = "MC - rotateForwards: ";
  else if (msg.match("/rotateReverse", addrOffset)) label = "MC - rotateReverse: ";
  else if (msg.match("/disappear", addrOffset)) label = "MC - disappear: ";
  if (label) Serial.print(label);
  if (msg.isFloat(0)) Serial.println(msg.getFloat(0));
}

void processPM(OSCMessage &msg, int addrOffset) {
  // 1) show the full address and arg count so we know the exact format arriving
  char addr[64];
  msg.getAddress(addr, sizeof(addr));
  // 2) handle per-metric paths like /met/att, /met/int, etc.
  if (msg.match("/att", addrOffset)) { Serial.print("PM - attention: ");  if (msg.isFloat(0)) Serial.println(msg.getFloat(0), 6); return; }
  if (msg.match("/int", addrOffset)) { Serial.print("PM - interest: ");   if (msg.isFloat(0)) Serial.println(msg.getFloat(0), 6); return; }
  if (msg.match("/str", addrOffset)) { Serial.print("PM - stress: ");     if (msg.isFloat(0)) Serial.println(msg.getFloat(0), 6); return; }
  if (msg.match("/rel", addrOffset)) { Serial.print("PM - relaxation: "); if (msg.isFloat(0)) Serial.println(msg.getFloat(0), 6); return; }
  if (msg.match("/exc", addrOffset)) { Serial.print("PM - excitement: "); if (msg.isFloat(0)) Serial.println(msg.getFloat(0), 6); return; }
  if (msg.match("/eng", addrOffset)) { Serial.print("PM - engagement: "); if (msg.isFloat(0)) Serial.println(msg.getFloat(0), 6); return; }

  // 3) handle a single /met with 6 floats (most common)
  //    Default mapping (adjust if your output shows a different order):
  //      0: attention, 1: interest, 2: stress, 3: relaxation, 4: excitement, 5: engagement
  if (strcmp(addr, "/met") == 0 && msg.size() >= 6) {
    const char* names[6] = {"attention","interest","stress","relaxation","excitement","engagement"};
    for (int i = 0; i < 6; ++i) {
      Serial.print("PM - "); Serial.print(names[i]); Serial.print(": ");
      if (msg.isFloat(i)) Serial.println(msg.getFloat(i), 6);
      else if (msg.isInt(i)) Serial.println((float)msg.getInt(i), 6);
      else Serial.println("(unknown type)");
    }
    return;
  }
}