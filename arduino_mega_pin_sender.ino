#include <Wire.h>

String pinToSend = "----";
bool pinAvailable = false;

void requestEvent() {
  if (pinAvailable) {
    Wire.write(pinToSend.c_str());
    pinAvailable = false;   //  trimite o singură dată
  } else {
    Wire.write("----");     // nimic valid
  }
}

void setup() {
  Wire.begin(8);
  Wire.onRequest(requestEvent);

  Serial.begin(9600);
  Serial.println("Introdu PIN (4 cifre):");
}

void loop() {
  if (Serial.available()) {
    String s = Serial.readStringUntil('\n');
    s.trim();

    if (s.length() == 4) {
      pinToSend = s;
      pinAvailable = true;
      Serial.print("PIN pregatit: ");
      Serial.println(pinToSend);
    } else {
      Serial.println("PIN invalid!");
    }
  }
}
