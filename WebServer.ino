/*
 Web Server
 Einfacher Web Server fur Arduino UNO
 */

#include <SPI.h>
#include <Ethernet.h>

// MAC Adresse fur Arduino
byte macAddr[] = {0xDE, 0xAD, 0xBE, 0xEF, 0xFE, 0xED};
IPAddress ip(192, 168, 1, 177);

//HTML code
String hHeader = String("<!DOCTYPE html><html lang='en'><head><meta charset='UTF-8'><meta name='viewport' content='width=device-width, initial-scale=1.0'><style>body{align-content: center;align-items: center;height: 100vh;overflow: hidden;text-align: center;width: 100vw;}.msg{border:1px solid #333;box-shadow: 2px 2px 4px #666;color: #333;display: inline-block;padding: 20px;}</style><title>Arduino Ethernet Test</title></head>");
String hBody = String("<body><div class='msg'><h4>Arduino ETH</h4><p>TEST: <strong>OK</strong></p></div></body></html>");            
            
//stellen port 80 fur HTTP
EthernetServer server(80);

//ethernet konfiguration
void setup() {
  Serial.begin(9600);
  while (!Serial) {
    ; //warten fur serial port (nur USB)
  }
  Serial.println("Web Server Test");
  Ethernet.begin(macAddr, ip); // starten die ethernet komunikation
  if (Ethernet.hardwareStatus() == EthernetNoHardware) {
    Serial.println("Ethernet nicht gefunden");
    while (true) {
      delay(1); 
    }
  }
  if (Ethernet.linkStatus() == LinkOFF) {
    Serial.println("Ethernet Kabel nicht angeschlossen");
  }

  //starten den Server
  server.begin();
  Serial.print("server IP ");
  Serial.println(Ethernet.localIP());
}


void loop() {
  // listen for incoming clients
  EthernetClient client = server.available();
  if (client) {
    Serial.println("neue benutzer");
    bool currentLineIsBlank = true;
    while (client.connected()) {
      if (client.available()) {
        char c = client.read();
        Serial.write(c);
        if (c == '\n' && currentLineIsBlank) {
          //http antwort
          client.println("HTTP/1.1 200 OK");
          client.println("Content-Type: text/html");
          client.println("Connection: close");
          client.println("Refresh: 7");
          client.println();
          client.println(hHeader);
          client.println(hBody);
        }
        if (c == '\n') {
          currentLineIsBlank = true;
        } else if (c != '\r') {
          currentLineIsBlank = false;
        }
      }
    }
    //warten fur Data
    delay(1);
    // kounikation geschlosen
    client.stop();
    Serial.println("Verbidung geschlosen");
  }
}
