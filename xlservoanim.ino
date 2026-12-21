/*
 Altair Technologies, dec 2027
beth@altair4.co.uk
Operators:And &&, or ||, not !, inc ++, Dec --, ==, !=, <=, <,  
 Git Commands:
Be maker, Be furry, Be therian, Be cosplay, Be happy!  :) 

TODO: add string of blush leds, wreite recieve code for eyes, 
get mac one for onitor and controllere esp! , add remote code (make wiggle and wave trigger 
on remote, recieve remote msg and turn to var, clear var at end of wiggle/wave)
check if left up is negb or pos
replace all wing and ear moves with sedrvU and D to stop current spikes
make and set pin for leds
*/


//#include <Servo.h>
#include <ESP32Servo.h>
#include <esp_now.h>
#include <WiFi.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_NeoPixel.h>
Adafruit_NeoPixel stripbody(12, 20, NEO_GRB + NEO_KHZ800);  //set led pin
Adafruit_MPU6050 mpu;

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
Servo earl1; Servo earl2; Servo earl3; Servo earl0; Servo wingl0;
Servo earr1; Servo earr2; Servo earr3; Servo earr0; Servo wingr0;



int pos = 90;                                                // int global example
int boop = 0;                                                // boop state

int sensi = 100;                                            //sensitivity for prox sensors
int rng = 0;                                                // rng for resting
int tilt = 3;                                               //head tilt state memory for resting wings
int x = 5;                                    //for testing, delete x later once correct accel var is in
void setup() {


  Serial.begin(115200); // Init Serial Monitor
  WiFi.mode(WIFI_STA); // Set device as a Wi-Fi Station
  if (esp_now_init() != ESP_OK) {         // Init ESP-NOW
    Serial.println("Error initializing ESP-NOW");
    return;
  }  
 esp_now_register_send_cb(esp_now_send_cb_t(OnDataSent)); //get packet delivered status

 
  peerInfo.channel = 0;  //register peer info
  peerInfo.encrypt = false;
   memcpy(peerInfo.peer_addr, eyel, 6);
   memcpy(peerInfo.peer_addr, eyer, 6);
   // memcpy(peerInfo.peer_addr, screen, 6);

// Define Servo pin
//  left up is positive/negativeFill This In!!
earl1.attach(2); earl2.attach(3); earl3.attach(4); earl0.attach(5); wingl0.attach(6);  //  up is pos/neg            
earr1.attach(7); earr2.attach(10); earr3.attach(11); earr0.attach(12); wingr0.attach(13);                                    

mpu.setAccelerometerRange(MPU6050_RANGE_8_G);              // mpu6050 settings 
mpu.setGyroRange(MPU6050_RANGE_500_DEG);
mpu.setFilterBandwidth(MPU6050_BAND_5_HZ);

pinMode(20, OUTPUT);   // led pin CHANGE TO REAL ONE

servoPost(); // run servoPost once on boot
}

void loop() {
  // put your main code here, to run repeatedly:
  Serial.println("in loop: alive");
 //check for boop
   if (digitalRead(8) >= sensi) {            // read prox sensor  1 pin and set boop
    boop = 1;
   }
   if (digitalRead(9) >= sensi) {           // read prox sensor  2 pin and set boop
    boop = 2;
   }
if (boop == 1) {
 // send eye signal
 // Send message via ESP-NOW
  myData.a = 5; myData.b = 1;
 // esp_err_t result = 
  esp_now_send(eyel, (uint8_t *) &myData, sizeof(myData));
 // esp_err_t result = 
  esp_now_send(eyer, (uint8_t *) &myData, sizeof(myData));
 // esp_err_t result = esp_now_send(screen, (uint8_t *) &myData, sizeof(myData));
  myData.b = 0;
 // send blush led on red
  wiggle();
// send blush led off red 
}
if (boop == 2) {
  // Send message via ESP-NOW
  myData.a = 5; myData.b = 2;
  //esp_err_t result = 
  esp_now_send(eyel, (uint8_t *) &myData, sizeof(myData));
 // esp_err_t result = 
  esp_now_send(eyer, (uint8_t *) &myData, sizeof(myData));
 // esp_err_t result = 
 //esp_now_send(screen, (uint8_t *) &myData, sizeof(myData));
  myData.b = 0;
  wave();
}
else if (boop == 0) {
resting();
}
 
boop = 0;                      // reset boop




}

void servoPost () {  
  // send loading to eyes#
blockFill(50, 1, 12, 128 ,0, 0); //blush
earl0.write(90) ; earr0.write(90);      // centre ears
delay(50); 
earl0.write(0); earr0.write(180);      /// test this does left go neg to go in?
delay(50); 
earl0.write(90); earr0.write(90);       // recentre ears
delay(50);
wave();
delay(50);
wiggle();
blockFill(50, 1, 12, 0 ,0, 0);//unblush
// send resting eye to eyes
}

void wave () {
servD(earl0, 90, 70, 15);  servU(earr0, 90, 110, 15); // positin  ears upright Plus 30?
delay(50);
earl1.write(90) ; earr1.write(90);       // centre fins
earl2.write(90) ; earr2.write(90); 
earl3.write(90) ; earr3.write(90); 
delay(50);
earl1.write(0) ; earr1.write(180);       // raise fins
earl2.write(0) ; earr2.write(180); 
earl3.write(0) ; earr3.write(180);
delay(100);
earl1.write(90) ; earr1.write(90);       // cascade recentre fins
delay(300);
earl2.write(90) ; earr2.write(90); 
delay(300);
earl3.write(90) ; earr3.write(90); 
delay(300);
servU(earl0, 70, 90, 15); servD(earr0, 110, 90, 15);      // position  ears rentre
}

void wiggle () {
wingl0.write(90); wingr0.write(90);        // centre wings 
wingl0.write(70); wingr0.write(110);        // up, down , up, down, up, centre
wingl0.write(110); wingr0.write(70);   
wingl0.write(70); wingr0.write(110); 
wingl0.write(110); wingr0.write(70);   
wingl0.write(70); wingr0.write(110);
wingl0.write(90); wingr0.write(90);   
delay(100);
}


void resting() {
rng = (random(1,1000));                     // make rng a number
Serial.println(rng);                             // remove after testing

if ((rng >= 10) && (rng <= 12)) {        // 0.2% blink chance
  // send blink eye signal
  delay(1000);
}
if ((rng >= 20) && (rng <= 21)) {        // 0.15% logo chance
  // send replace eye with logo eye signal
  delay(1000);
}

if (rng >= 999) {                          //0.1% chance to wiggle wings
  //flick wings
blockFill(1, 6, 2, 0 , 0, 35);// intnernal  blue led for wing raise
wingl0.write(90); wingr0.write(90);
delay(50);
wingl0.write(70); wingr0.write(110);
delay(1000);
wingl0.write(90); wingr0.write(90);  
blockFill(1, 6, 2, 0 , 0, 0);// clear intnernal led
}

if (rng <= 1) {                         ////2% chanse to flick earlet
  // quick flick earlet 1 pair
  blockFill(1, 6, 2, 0 , 35, 0);// internal green for earlett flick
  servU(earr1, 90, 120, 15);
  servD(earl1, 90, 60, 15);
     
delay (1000);
servU(earl1, 60, 90, 15); servD(earr1, 120, 90, 15);      // recentre earlet
blockFill(1, 6, 2, 0 , 0, 0);// clear intnernal led
}

else {    // balence 
  sensors_event_t a, g, temp;
  mpu.getEvent(&a, &g, &temp);
  // make a.acceleration.y or g.gyro.y
//balence wings 
//read attitude, if x is over 25 raise left , 24 to -25, 
if ((g.gyro.y >= -3) && (g.gyro.y <= 3) && (tilt != 0)) {      // centre fins if not centred
tilt = 0;
wingl0.write(90); wingr0.write(90);

}               
if ((g.gyro.y  <= -3.1) && (tilt != 1)) {      // raise right fin up40 if not already
 tilt = 1;
 wingr0.write(90);                 // replace all with servU and servD to stop brownout
 delay(10);
 wingr0.write(130);
} 
if ((g.gyro.y  >= -3.1) && (tilt != 2)) {      // if head tilted right raise left fin up40
 tilt = 2;
 wingl0.write(90); 
 delay(10);
 wingl0.write(40); 
}
}

}

void servU (Servo &srvo, int start , int end, int speed) {           // servo name , start, end, rate
for (pos = start; pos <= end ; pos += 1) { // goes from 0 degrees to 180 degrees
    srvo.write(pos);              // tell servo to go to position in variable 'pos'
    delay(speed);                       // waits "speed" var to stop overcurrent  reset
}
}

void servD (Servo &srvo, int s , int e, int speed) {
for (pos = s; pos >= e; pos -= 1) { // goes from high degrees to low degrees
    srvo.write(pos);              // tell servo to go to position in variable 'pos'
    // delay(speed);               // waits "speed" var to stop overcurrent  reset
    } 

}

void blockFill(int wait, int start, int length, int r, int g, int b) {    // template useful led block flow function
 for(int i=start;i<=(start + length);i++){
    stripbody.setPixelColor(i, stripbody.Color(r,g,b)); // 
    stripbody.show(); // send for flow fill
    delay (wait);      // speed of flow fill
  }
} 