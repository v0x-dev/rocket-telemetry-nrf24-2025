#include <Wire.h>
#include <SPI.h>
#include <SD.h>
#include <SoftwareSerial.h>
SoftwareSerial mySerial(6, 7);  // RX, TX
const int PIN_CHIP_SELECT = 4;
struct dataStruct {
  float temp;
  float p;
  unsigned long t;
  float m;
  float X_out;
  float Y_out;
  float Z_out;
} data;
void setup() {
  Serial.begin(9600);
  mySerial.begin(9600);  // put your setup code here, to run once:

  if (!SD.begin(PIN_CHIP_SELECT)) {
    Serial.println("Card failed, or not present");
    return;
  }
  Serial.println("card initialized.");
}


void loop() {
  // put your main code here, to run repeatedly:
  if (mySerial.readBytes((byte*)&data, sizeof(data))) {
    Serial.print("Xa= ");
    Serial.print(data.X_out);
    Serial.print("   Ya= ");
    Serial.print(data.Y_out);
    Serial.print("   Za= ");
    Serial.print(data.Z_out);

    Serial.print(F("Temperature = "));
    Serial.print(data.temp);
    Serial.print(" *C   ");

    Serial.print(F("Pressure = "));
    Serial.print(data.p);
    Serial.print(" Pa   ");

    Serial.print(F("Altitude = "));
    Serial.print(data.m);
    Serial.print(" m  ");

    Serial.print(F("Time = "));
    Serial.print(data.t);
    Serial.print(" m.seconds");
    Serial.println();



    Serial.println(data.temp);
    Serial.println(data.p);
    Serial.println(data.t);
    Serial.println(data.m);
  }
  File dataFile = SD.open("datalog.txt", FILE_WRITE);

  if (dataFile) {
    dataFile.print("Xa= ");
    dataFile.print(data.X_out);
    dataFile.print("...Ya= ");
    dataFile.print(data.Y_out);
    dataFile.print("...Za= ");
    dataFile.print(data.Z_out);


    dataFile.print(F("...Temperature = "));
    dataFile.print(data.temp);
    dataFile.print(" *C...");


    dataFile.print(F("Pressure = "));
    dataFile.print(data.p);
    dataFile.print(" Pa...");

    dataFile.print(F("Altitude = "));
    dataFile.print(data.m);
    dataFile.print(" m  ");

    dataFile.print(F("Time = "));
    dataFile.print(data.t);
    dataFile.print(" m.seconds");

    dataFile.println();
    dataFile.close();
  }
}
