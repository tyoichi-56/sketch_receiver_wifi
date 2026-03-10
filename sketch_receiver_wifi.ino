// Wire Slave Receiver for Arduino UNO R4 WIFI

#include <Wire.h>
#include <WiFiS3.h>

#include "Arduino_LED_Matrix.h"   // Include the LED_Matrix library
#include "frames.h"               // Include a header file containing some custom icons

#define SLAVE_ADDRESS 0x08

char ssid[] = "XXXX";
char pass[] = "XXXX";

char server[] = "XXX.XXX.XXX.XXX";
int port = XXXX;
WiFiClient client;

volatile bool newData = false;
char receivebuffer[32];
ArduinoLEDMatrix matrix;          // Create an instance of the ArduinoLEDMatrix class

void setup() {
  Wire.begin(SLAVE_ADDRESS);                // join I2C bus with address #8
  Wire.onReceive(receiveEvent); // register event
  Serial.begin(9600);           // start serial for output

  while (WiFi.begin(ssid, pass) != WL_CONNECTED) {
    Serial.println("Connecting WiFi...");
    delay(2000);
  }

  Serial.println("WiFi connected");
  matrix.begin();
  pinMode(LED_BUILTIN, OUTPUT);
}

void loop() {
  //Serial.println("on");
  digitalWrite(LED_BUILTIN, (millis() / 500) % 2 );
  matrix.loadFrame(chip);
  delay(500);  // Pause for 500 milliseconds (half a second)

  matrix.loadFrame(LEDMATRIX_HEART_BIG);
  delay(500);

  if (client.connect(server, port)) {

    String json = "{\"subject\":\"uno_r4\",\"body\":hogehoge fugafuga}";

    // HTTP POST
    client.println("POST /notify HTTP/1.1");
    client.print("Host: ");
    client.println(server);
    client.println("Content-Type: application/json");
    client.print("Content-Length: ");
    client.println(json.length());
    client.println();
    client.println(json);

    Serial.println("JSON sent");

  } else {
    Serial.println("Connection failed");
  }

  if (newData){
    Serial.print("Recieved: ");
    Serial.println(receivebuffer);
    matrix.loadFrame(danger);
    delay(3000);
    //send wifi
    if (client.connect(server, port)) {

      String json = "{\"subject\":\"uno_r4\",\"body\":Emergency}";

      // HTTP POST
      client.println("POST /notify HTTP/1.1");
      client.print("Host: ");
      client.println(server);
      client.println("Content-Type: application/json");
      client.print("Content-Length: ");
      client.println(json.length());
      client.println();
      client.println(json);

      Serial.println("JSON sent");

    } else {
      Serial.println("Connection failed");
    }

    newData = false;
  }
  matrix.clear();
  delay(1000);
  //delay(100);
}

// function that executes whenever data is received from master
// this function is registered as an event, see setup()
void receiveEvent(int howMany) {
  int i = 0;
  while (Wire.available() && i < 31) { // loop through all but the last
    receivebuffer[i] = Wire.read(); // receive byte
    i++;
  }
  receivebuffer[i] = '\0';
  newData = true;
}
