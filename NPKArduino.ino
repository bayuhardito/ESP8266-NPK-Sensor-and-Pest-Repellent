#include <SoftwareSerial.h>
#include <Wire.h>
#include "Arduino.h"
#include "DFRobotDFPlayerMini.h"

// RE and DE Pins set the RS485 module
// to Receiver or Transmitter mode
#define RE 2 //D4
#define DE 0 //D3
int pir = 5; //D1
int buz = 4; //D8

#if (defined(ARDUINO_AVR_UNO) || defined(ESP8266))   // Using a soft serial port
#include <SoftwareSerial.h>
SoftwareSerial softSerial(/*rx =*/15, /*tx =*/13);
#define FPSerial softSerial
#else
#define FPSerial Serial1
#endif

DFRobotDFPlayerMini myDFPlayer;
void printDetail(uint8_t type, int value);
// Modbus RTU requests for reading NPK values
const byte nitro[] = {0x01,0x03, 0x00, 0x1e, 0x00, 0x01, 0xe4, 0x0c};
const byte phos[]  = {0x01,0x03, 0x00, 0x1f, 0x00, 0x01, 0xb5, 0xcc};
const byte pota[]  = {0x01,0x03, 0x00, 0x20, 0x00, 0x01, 0x85, 0xc0};

// A variable used to store NPK values
byte values[11];

// Digital pins 10 and 11 should be used with a Mega or Mega 2560
SoftwareSerial mod(14, 12); //D5,D6
 
void setup() {
  Serial.begin(115200);
  FPSerial.begin(9600);
  mod.begin(9600);

  // Define pin modes for RE and DE
  pinMode(RE, OUTPUT);
  pinMode(DE, OUTPUT);
  pinMode(5,INPUT);
  pinMode(4,OUTPUT);
  
  if (!myDFPlayer.begin(FPSerial, /*isACK = */true, /*doReset = */true)) {  //Use serial to communicate with mp3.
    Serial.println(F("Unable to begin:"));
    Serial.println(F("1.Please recheck the connection!"));
    Serial.println(F("2.Please insert the SD card!"));
    while(true){
      delay(0); // Code to compatible with ESP8266 watch dog.
    }
  }
  Serial.println(F("DFPlayer Mini online."));
  
  myDFPlayer.volume(30); //Setting volume dfPlayer
}
 
void loop() {
  // Read values
  byte val1,val2,val3; 
  val1 = nitrogen(); //Variabel untuk menyimpan nilai nitrogen
  delay(50);
  val2 = phosphorous(); //Variabel untuk menyimpan nilai phospor
  delay(50);
  val3 = potassium(); //Variabel untuk menyimpan nilai potassium/kalium
  delay(50);

  int baca = digitalRead(5); 
  if(baca == 1) { //Program jika PIR mendeteksi objek
    digitalWrite(4, HIGH);
    myDFPlayer.play(1);
    delay(6000);
  }
  else { //Program jika PIR tidak mendeteksi
    digitalWrite(4, LOW);
    myDFPlayer.stop();
    delay(100);
  }

  // Print values to the serial monitor
  Serial.print("Nitrogen: ");
  Serial.print(val1);
  Serial.println(" mg/kg");
  Serial.print("Phosphorous: ");
  Serial.print(val2);
  Serial.println(" mg/kg");
  Serial.print("Potassium: ");
  Serial.print(val3);
  Serial.println(" mg/kg");
  Serial.println(baca);
  
  delay(1000);
}
 
byte nitrogen(){ //program untuk pembacaan nitrogen
  digitalWrite(DE,HIGH);
  digitalWrite(RE,HIGH);
  delay(10);
  if(mod.write(nitro,sizeof(nitro))==8){
    digitalWrite(DE,LOW);
    digitalWrite(RE,LOW);
    for(byte i=0;i<7;i++){
    //Serial.print(mod.read(),HEX);
    values[i] = mod.read();
    Serial.print(values[i],HEX);
    }
    Serial.println();
  }
  return values[4];
}
 
byte phosphorous(){ //program untuk pembacaan phospor
  digitalWrite(DE,HIGH);
  digitalWrite(RE,HIGH);
  delay(10);
  if(mod.write(phos,sizeof(phos))==8){
    digitalWrite(DE,LOW);
    digitalWrite(RE,LOW);
    for(byte i=0;i<7;i++){
    //Serial.print(mod.read(),HEX);
    values[i] = mod.read();
    Serial.print(values[i],HEX);
    }
    Serial.println();
  }
  return values[4];
}
 
byte potassium(){ //program untuk pembacaan potassium/kalium
  digitalWrite(DE,HIGH);
  digitalWrite(RE,HIGH);
  delay(10);
  if(mod.write(pota,sizeof(pota))==8){
    digitalWrite(DE,LOW);
    digitalWrite(RE,LOW);
    for(byte i=0;i<7;i++){
    //Serial.print(mod.read(),HEX);
    values[i] = mod.read();
    Serial.print(values[i],HEX);
    }
    Serial.println();
  }
  return values[4];
}