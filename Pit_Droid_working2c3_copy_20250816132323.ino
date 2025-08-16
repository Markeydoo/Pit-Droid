//arduino sketch to have ir sensor output hex code to select modes, dfplayer to play sounds and neopixel for lights, in all cases neopixels  and sound on while with servos move slowly. 
//case 1: have 2 movement sensors 1 on right and 1 on left side of head. When left sensor has movement have servo 1 turn slowly left, while all neopixel to white and play sound 1 once. than wait 1500ms turn off all neopixel and than center servo 1. when right movement have servo 1 turn slowly right, while all neopixel to white and play sound 1 once. than wait 1500ms turn off all neopixel and than center servo 1.
//case 2: have servo 1 go slowly left than slowly right than
// slowly left than slowly right than slowly left than slowly right with the all neopixel slowly fading red in and out and play sound 2 while servo 1 moves. return servo 1 to center and all neopixel off and sound off.
//case 3: have servo 2 go up and down slowly than up and down slowly than up and down slowly with the all neopixel green at a fast pulse and play sound 3 three times than return servo 2 to center all neopixel off and sound off. 
//case 4: reset arduino

#include <IRremote.h>
#include <Adafruit_NeoPixel.h>
#include <DFRobotDFPlayerMini.h>
#include <SoftwareSerial.h>
#include <Servo.h>

void moveServoSmooth(Servo &servo, int start, int end, int delayTime = 30);

#define IR_RECEIVE_PIN 2
#define LEFT_SENSOR_PIN 3
#define RIGHT_SENSOR_PIN 4
#define SERVO1_PIN 9
#define SERVO2_PIN 8
#define NEOPIXEL_PIN 6
#define NUMPIXELS 7

// DFPlayer Mini pins
#define RX_PIN 10
#define TX_PIN 11

IRrecv irrecv(IR_RECEIVE_PIN);
decode_results results;

Adafruit_NeoPixel pixels(NUMPIXELS, NEOPIXEL_PIN, NEO_GRB + NEO_KHZ800);
DFRobotDFPlayerMini myDFPlayer;
SoftwareSerial mySoftwareSerial(RX_PIN, TX_PIN);

Servo servo1;
Servo servo2;

String currentMode = "";
// All Pixels On
void allPixelsOn(uint8_t r, uint8_t g, uint8_t b) {
  for (int i = 0; i < NUMPIXELS; i++) {
    pixels.setPixelColor(i, pixels.Color(r, g, b));
  }
  pixels.show();
}

//Fade in and out
void fadePixelsInOut(int r, int g, int b, int fadeTime) {
  int steps = 255;
  int delayPerStep = fadeTime / (2 * steps);  // divide by 2 for in/out

  // Fade In
  for (int j = 0; j <= steps; j++) {
    for (int i = 0; i < NUMPIXELS; i++) {
      pixels.setPixelColor(i, pixels.Color(r * j / 255, g * j / 255, b * j / 255));
    }
    pixels.show();
    delay(delayPerStep);
  }

  // Fade Out
  for (int j = steps; j >= 0; j--) {
    for (int i = 0; i < NUMPIXELS; i++) {
      pixels.setPixelColor(i, pixels.Color(r * j / 255, g * j / 255, b * j / 255));
    }
    pixels.show();
    delay(delayPerStep);
  }
}

void setup() {
  Serial.begin(9600);
  irrecv.enableIRIn();

  pinMode(LEFT_SENSOR_PIN, INPUT);
  pinMode(RIGHT_SENSOR_PIN, INPUT);

  servo1.attach(SERVO1_PIN);
  servo2.attach(SERVO2_PIN);

  pixels.begin();
  pixels.clear();
  pixels.show();

  mySoftwareSerial.begin(9600);
  if (!myDFPlayer.begin(mySoftwareSerial)) {
    Serial.println("DFPlayer Mini not detected.");
    while(true);
  }
  myDFPlayer.volume(20); // Set volume level (0-30)

  servo1.write(90);  // Center the servo initially
  servo2.write(90);  // Center the servo initially
}

void loop() {
  if (irrecv.decode()) {  
    String code = String(results.value, HEX);
    Serial.println(irrecv.decodedIRData.decodedRawData, HEX);
    irrecv.resume();

    // Interpret received IR codes
    if (irrecv.decodedIRData.decodedRawData == 0xBA45FF00) {
      currentMode = "case1";
    } else if (irrecv.decodedIRData.decodedRawData == 0xB946FF00) {
      currentMode = "case2";
      runCase2();
    } else if (irrecv.decodedIRData.decodedRawData == 0xB847FF00) {
      currentMode = "case3";
      runCase3();
    } else if (irrecv.decodedIRData.decodedRawData == 0xE31CFF00) {
      resetArduino();
    }
  }

  // Handle movement detection for case1
  if (currentMode == "case1") {
    if (digitalRead(LEFT_SENSOR_PIN) == HIGH) {
      handleLeftMovement();
    }
    if (digitalRead(RIGHT_SENSOR_PIN) == HIGH) {
      handleRightMovement();
    }
  }
}

// -------------------- CASE 1: Movement Detection --------------------

void handleLeftMovement() {
  moveServoSmooth(servo1, 90, 60, 50);  // Slow turn left
  allPixelsColor(255, 255, 255);  // Set NeoPixels to white
  playSound(1);
  delay(1500);
  pixels.clear();
  pixels.show();
  stopSound();
  moveServoSmooth(servo1, 60, 90, 50); // Return to center slowly
  delay(1500);
}

void handleRightMovement() {
  moveServoSmooth(servo1, 90, 120, 50);  // Slow turn right
  allPixelsColor(255, 255, 255);  // Set NeoPixels to white
  playSound(1);
  delay(1500);
  pixels.clear();
  pixels.show();
  stopSound();
  moveServoSmooth(servo1, 120, 90, 50); // Return to center slowly
  delay(1500);
}

// -------------------- CASE 2 --------------------

void runCase2() {
  for (int i = 0; i < 3; i++) {
    fadePixels(255, 0, 0, 2000);
    playSound(2);
    moveServoSmooth(servo1, 90, 135, 50); // center to right
    moveServoSmooth(servo1, 135, 45, 50); // right to left
    moveServoSmooth(servo1, 45, 135, 50); // left to right
    moveServoSmooth(servo1, 135, 45, 50); // right to left
    moveServoSmooth(servo1, 45, 135, 50); // left to right
    moveServoSmooth(servo1, 135, 90, 50); // left to right
    playSound(2);
    delay(15);

  }

  moveServoSmooth(servo1, servo1.read(), 90);  // Return to center slowly
  pixels.clear();
  pixels.show();
  stopSound();
  currentMode = ""; // Reset mode
}

// -------------------- CASE 3 --------------------

void runCase3() {
  for (int i = 0; i < 3; i++) {
    allPixelsOn(0, 255, 0);  // Green
    playSound(3);
    moveServoSmooth(servo2, 90, 135, 50); // center to right
    allPixelsOn(0, 255, 0);  // Green
    moveServoSmooth(servo2, 135, 45, 50); // right to left
    allPixelsOn(0, 255, 0);  // Green
    moveServoSmooth(servo2, 45, 135, 50); // left to right
    allPixelsOn(0, 255, 0);  // Green
    moveServoSmooth(servo2, 135, 45, 50); // right to left
    allPixelsOn(0, 255, 0);  // Green
    moveServoSmooth(servo2, 45, 135, 50); // left to right
    allPixelsOn(0, 255, 0);  // Green
    moveServoSmooth(servo2, 135, 90, 50); // left to right
    playSound(3);
    delay(15);

    
  }

  moveServoSmooth(servo2, servo2.read(), 90); // Center the servo slowly
  pixels.clear();
  pixels.show();
  stopSound();
  currentMode = ""; // Reset mode
}

// -------------------- RESET --------------------
void resetArduino() {
  asm volatile ("  jmp 0");  // Reset Arduino (jump to address 0)
}

// -------------------- Utility Functions --------------------

void allPixelsColor(int r, int g, int b) {
  for (int i = 0; i < NUMPIXELS; i++) {
    pixels.setPixelColor(i, pixels.Color(r, g, b));
  }
  pixels.show();
}

void fadePixels(int r, int g, int b, int fadeTime) {
  for (int i = 0; i < NUMPIXELS; i++) {
    for (int j = 0; j <= 255; j++) {
      pixels.setPixelColor(i, pixels.Color(r * j / 255, g * j / 255, b * j / 255));
    }
  }
  pixels.show();
  delay(fadeTime);
}

void pulsePixels(int r, int g, int b, int delayTime) {
  allPixelsColor(r, g, b);
  delay(delayTime);
  pixels.clear();
  pixels.show();
  delay(delayTime);
}

void playSound(int soundNum) {
  myDFPlayer.play(soundNum); // Play the selected sound
}

void stopSound() {
  myDFPlayer.stop();  // Stop any playing sound
}

void moveServoSmooth(Servo &servo, int start, int end, int delayTime = 30) {
  int step = (start < end) ? 1 : -1;
  for (int pos = start; pos != end + step; pos += step) {
    servo.write(pos);
    delay(delayTime);
  }
}

