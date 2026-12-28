/*
 Altair Technologies, dec 2027
beth@altair4.co.uk
Operators:And &&, or ||, not !, inc ++, Dec --, ==, !=, <=, <,  
 Git Commands:
Be maker, Be furry, Be therian, Be cosplay, Be happy!  :) 

TODO: add string of blush leds, write recieve code for eyes, 
get mac controllere esp! , add remote code (make wiggle and wave trigger 
on remote, recieve remote msg and turn to var, clear var at end of wiggle/wave

once add last sensors and led string pins tesated REWIRE AND FIX IN PLACE BOARDS!!!!
make and set pin for leds if i dont use Now

add touch 228 boards, wire to 5v and one dig in pin, no library or sens needed
power : caps over input, link neg if ever using wire for eyes. 
redo fins wiring to final form, both sides

look at defining servo as limited?

FIND SERVO DIRECTIONS!  then change all functions to servU for wing0 and ear0 joints (big servos)
*/


//#include <Servo.h>
#include <ESP32Servo.h>
#include <esp_now.h>
#include <WiFi.h>
//#include <Adafruit_MPU6050.h>
//#include <Adafruit_Sensor.h>
#include <Adafruit_NeoPixel.h>
Adafruit_NeoPixel stripbody(12, 20, NEO_GRB + NEO_KHZ800);  //set led pin
#include <AlashMPU.h>

AlashMPU mpu;
// controller mac 78:21:84:9a:28:10
uint8_t eyel[] = {0x68, 0x09, 0x47, 0xe1, 0x19, 0x00}; //eyel 68:09:47:e1:19:00
uint8_t eyer[] = {0x68, 0x09, 0x47, 0xdf, 0x6a, 0x50}; //eye2 68:09:47:df:6a:50
//uint8_t screen[] = {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF};  for monitor
//uint8_t remote[] = {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF};  for remote
typedef struct struct_message {     // define format
  int a;
  int b;
} struct_message;
struct_message myData;         // create message
esp_now_peer_info_t peerInfo;
 

// callback when data is sent
void OnDataSent(const uint8_t *mac_addr, esp_now_send_status_t status) {
  Serial.print("\r\nLast Packet Send Status:\t");
  Serial.println(status == ESP_NOW_SEND_SUCCESS ? "Delivery Success" : "Delivery Fail");
}



 

// Servo myservo;  // create Servo object to control a servo
Servo earl1; Servo earl2; Servo earl3; Servo earl0; Servo wingl;
Servo earr1; Servo earr2; Servo earr3; Servo earr0; Servo wingr0;

const int boopPin = 2;            //  set pins for cap sensors
const int headpatPin = 2;

int pos = 90;                                                // int global example
int boop = 0;                                                // boop state

int sensi = 100;                                            //sensitivity for prox sensors
int rng = 0;                                                // rng for resting
int tilt = 3;                                               //head tilt state memory for resting wings
int postTest = 1;                              // delete reset to 0 in postg to loop test

void setup() {
  Serial.begin(115200); // Init Serial Monitor
   if (!mpu.begin()) {                         // 6050 init code
    Serial.println(mpu.errorText());     
   while (true) delay(1000);
  }
 mpu.calibrate();                        // nessisary
  //WiFi.mode(WIFI_STA); // Set device as a Wi-Fi Station
 // if (esp_now_init() != ESP_OK) {         // Init ESP-NOW
 //   Serial.println("Error initializing ESP-NOW");
 //   return;
 // }  
 //esp_now_register_send_cb(esp_now_send_cb_t(OnDataSent)); //get packet delivered status

 
  peerInfo.channel = 0;  //register peer info
  peerInfo.encrypt = false;
   memcpy(peerInfo.peer_addr, eyel, 6);
   memcpy(peerInfo.peer_addr, eyer, 6);
   // memcpy(peerInfo.peer_addr, screen, 6);

// Define Servo pins
earl1.attach(25); earl2.attach(33); earl3.attach(32); earl0.attach(2); wingl.attach(26);  //  up is pos/neg            
earr1.attach(13); earr2.attach(12); earr3.attach(14); earr0.attach(4); wingr0.attach(16);  

pinMode(20, OUTPUT);   // led pin CHANGE TO REAL ONE
pinMode(boopPin, INPUT);       pinmode touch sensors
pinMode(headpatPin, INPUT);
 //post removed from here, return to shrink code?
}

void loop() {

  if (postTest == 1) {
servoPost(); // run servoPost once on boot
postTest = 0;   
}
Serial.println("in loop: alive");
 //check for boops! read prox sensor pins and set boop
   if (digitalRead(headpatPin) == HIGH) { boop = 1;}
   if (digitalRead(boopPin) == HIGH) { boop = 2; }
if (boop == 1) { // headpat
 // send eye signal love
 // Send message via ESP-NOW
  myData.a = 5; myData.b = 1;
 // esp_err_t result = 
 // esp_now_send(eyel, (uint8_t *) &myData, sizeof(myData));
// esp_now_send(eyer, (uint8_t *) &myData, sizeof(myData));
 // esp_err_t result = esp_now_send(screen, (uint8_t *) &myData, sizeof(myData));
  myData.b = 0;
 // send blush led on red
  wiggle();
// send blush led off red 
}
if (boop == 2) {  //  snoot boop
  // Send message via ESP-NOW suprise
  myData.a = 5; myData.b = 2;
  
 // esp_now_send(eyel, (uint8_t *) &myData, sizeof(myData));

 // esp_now_send(eyer, (uint8_t *) &myData, sizeof(myData));

 //esp_now_send(screen, (uint8_t *) &myData, sizeof(myData));
  myData.b = 0;
  wave();
}
else if (boop == 0) {
resting();
}
 boop = 0;                      // reset boop
}

void servoPost () {  // example servU(wingl0, 70, 110, 10); servD(wingr0, 110, 70, 10);
 Serial.println("POST"); 
  // send loading to eyes#
blockFill(50, 1, 12, 128 ,0, 0); //blush
 
earl0.write(80); delay(500); earr0.write(110);      // bend in
delay(500); 
earl0.write(90); delay(500); earr0.write(100);       // confirmed recentre ears
delay(500);
wave();
delay(50);
wiggle();
blockFill(50, 1, 12, 0 ,0, 0);//unblush
// send resting eye to eyes
Serial.println("END POST");
}

void wave () {
 Serial.println("in loop: WAVE");
servD(earl0, 90, 70, 15);  servU(earr0, 100, 110, 15); // positin  ears upright Plus 30 inwards?
delay(50);
earl1.write(85) ; earr1.write(85);       // centre fins confirmed ear1 centre
earl2.write(96) ; earr2.write(90);       // centre fins confirmed ear2 centre
earl3.write(90) ; earr3.write(88);       // centre fins confirmed ear3 centre
delay(100);
earl1.write(110) ; earr1.write(60);  // raise fins CONFIRMED earr1-3 is - to raise
delay(100);     
earl2.write(130) ; earr2.write(50);       // raise fins CONFIRMED earl1-3 is + to raise
delay(100);
earl3.write(150) ; earr3.write(30);       
delay(1000);
earl1.write(85) ; earr1.write(85);       // cascade recentre fins
delay(300);
earl2.write(96) ; earr2.write(90);       
delay(300);
earl3.write(90) ; earr3.write(89); 
delay(300);
servU(earl0, 70, 90, 15); servD(earr0, 110, 100, 15);      // position  ears back to default
Serial.println("in loop: END WAVE");
}

void wiggle () {
Serial.println("in loop: WIGGLE");
wingl.write(90); wingr0.write(90);        // centre wings 
servD(wingr0, 90, 70, 0); servU(wingl, 90, 110, 0);        // centre up, down , up,centre
servU(wingr0, 70, 100, 0); servD(wingl, 110, 80, 0);   
servD(wingr0, 100, 80, 0); servU(wingl, 80, 100, 0); 
servU(wingr0, 80, 90, 00); servD(wingl, 100, 90, 0);   
Serial.println("in loop:  END WIGGLE");
}


void resting() {
  Serial.println("in loop: RESTING");
rng = (random(1,1000));                     // make rng a number
Serial.println(rng);                             // remove after testing

if ((rng >= 10) && (rng <= 12)) {        // 0.2% blink chance
 Serial.println("in loop: BLINK");
  // send blink eye signal
  delay(1000);
}
if ((rng >= 20) && (rng <= 21)) {        // 0.15% logo chance
  Serial.println("in loop: LOGO");
  // send replace eye with logo eye signal
  delay(1000);
}

if (rng >= 999) {                          //0.1% chance to wiggle wings
 Serial.println("in loop: RESTING FLICK WING"); //flick wings
blockFill(1, 6, 2, 0 , 0, 35);// intnernal  blue led for wing raise
servD(wingr0, 90, 80, 0);servU(wingl, 90, 100, 0);   
delay(100);
servU(wingr0, 80, 90, 0); servD(wingl, 100, 90, 0);
blockFill(1, 6, 2, 0 , 0, 0);// clear intnernal led
}

if (rng <= 1) {                         ////2% chanse to flick earlet
Serial.println("in loop: RESTING FLICK EAR1");// quick flick earlet 1 pair
blockFill(1, 6, 2, 0 , 35, 0);// internal green for earlett flick
  earl1.write(120) ; earr1.write(55); 
  delay (500);
  servU(earr1, 55, 85, 0); servD(earl1, 120, 85, 0);      // recentre earlet
blockFill(1, 6, 2, 0 , 0, 0);// clear intnernal led
}

else {    // balence 
Serial.println("in loop: RESTING Balance");
 Serial.print(mpu.accelY()); Serial.print("  ");        // debug
//keep temp for monitor?
//read attitude, if x is over 3 raise left , 3 to -3 centre, etc
if ((mpu.accelY() >= -0.2) && (mpu.accelY() <= 0.2) && (tilt != 0)) {      // centre fins if not centred
tilt = 0;
wingl.write(90);      
delay(20);                   
wingr0.write(90);
delay(20);
earl3.write(90) ; earr3.write(89);       // centre fins confirmed ear3 centre
Serial.println("tilt centre");
}               
if ((mpu.accelY()  <= -0.25) && (tilt != 1)) {      // raise right fin up40 if not already
 tilt = 1;   
 //servD(wingr0, 90, 70, 0);       
  wingr0.write(70);   
 delay(100);
  earr3.write(67);     
  Serial.println("tilt left"); 
} 
if ((mpu.accelY()  >= 0.25) && (tilt != 2)) {      // if head tilted right raise left fin up40
 tilt = 2;
// servU(wingl, 90, 110, 0);         /// raise left wing
  wingl.write(110); 
 delay(100);
 earl3.write(110) ;        // centre fins confirmed ear3 centre
 Serial.println("tilt right");
  
}
Serial.println("end balance");
}

}

void servU (Servo &srvo, int start , int end, int speed) {           // servo name , start, end, rate
for (pos = start; pos <= end ; pos += 2) { // goes from 0 degrees to 180 degrees
    srvo.write(pos);              // tell servo to go to position in variable 'pos'
    delay(speed);                       // waits "speed" var to stop overcurrent  reset
}
}

void servD (Servo &srvo, int s , int e, int speed) {
for (pos = s; pos >= e; pos -= 2) { // goes from high degrees to low degrees
    srvo.write(pos);              // tell servo to go to position in variable 'pos'
    delay(speed);               // waits "speed" var to stop overcurrent  reset
    } 

}

void blockFill(int wait, int start, int length, int r, int g, int b) {    // template useful led block flow function
 for(int i=start;i<=(start + length);i++){
    stripbody.setPixelColor(i, stripbody.Color(r,g,b)); // 
    stripbody.show(); // send for flow fill
    delay (wait);      // speed of flow fill
  }
} 