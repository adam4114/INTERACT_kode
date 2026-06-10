#include <Servo.h>

Servo servo;


// pins for buttons on sender
const int scentButton = 12;
const int pinkButton = 2;
const int yellowButton = 4;
const int purpleButton = 7;


// pins for RGB light on receiver
const int redPin = 11;
const int greenPin = 6;
const int bluePin = 5;

// green LED pin for confirmation on sender
const int greenLED = 9;


// debouncing
unsigned long lastPressTime = 0; // variable for when a button was last pressed
const unsigned long debounce = 20; // minimun time required to have passed between button presses for it to be accepted


void setup() {
  servo.attach(3); // servo pin
  servo.write(180); // startposition

  // buttons as input pullup to avoid using external resistor
  pinMode(scentButton, INPUT_PULLUP);
  pinMode(pinkButton, INPUT_PULLUP);
  pinMode(yellowButton, INPUT_PULLUP);
  pinMode(purpleButton, INPUT_PULLUP);

  // RGB and green LED as outputs
  pinMode(redPin, OUTPUT);
  pinMode(greenPin, OUTPUT);
  pinMode(bluePin, OUTPUT);
  pinMode(greenLED, OUTPUT);
}



void loop() {
  
  unsigned long now = millis(); // save time that this loop was run

  // check if a button has been pressed
  bool scentPressed = digitalRead(scentButton) == LOW;
  bool pinkPressed = digitalRead(pinkButton) == LOW;
  bool yellowPressed = digitalRead(yellowButton) == LOW;
  bool purplePressed = digitalRead(purpleButton) == LOW;

  bool anyPressed = scentPressed || pinkPressed || yellowPressed || purplePressed; // if any of buttonpress values is true any pressed is set to true

  if (anyPressed) { // if a button was pressed continue, else start loop again and check for button press

    if (now - lastPressTime > debounce) { // checks that atleast 20ms has passed since a buttonpress was last registred
      lastPressTime = now; // saves time of last successful button press

      // checks which button was pressed and performs correct action
      if (scentPressed) {
        spray();
      }
      else if (pinkPressed) {
        runLightSignal(255, 0, 25); // pink
      }
      else if (yellowPressed) {
        runLightSignal(255, 100, 0); // yellow
      }
      else if (purplePressed) {
        runLightSignal(220, 0, 140); // purple
      }
    }
  }
}



// controlls fades and confirmation flashing, target values received as parameters and sent forward to fade functions
void runLightSignal(int r, int g, int b) {
  flashConfirmLED(); // green LED on to confirm signal was successfully received
  
  servo.detach(); // detach so the servo does not mess with RGB

  // pulses RGB light 2 times
  for (int i = 0; i < 2; i++) {
    fadeIn(r, g, b);
    fadeOut(r, g, b);
  }

  // fades in and holds light
  fadeIn(r, g, b);

  servo.attach(3); // attach servo after light signal is done to be ready for moving 
}



// fade in function with RGB target values as parameters
void fadeIn(int targetR, int targetG, int targetB) {
  for (int brightness = 0; brightness <= 255; brightness++) { // brightness used to increase red, green and blue equally fast
    analogWrite(redPin, (targetR * brightness) / 255);
    analogWrite(greenPin, (targetG * brightness) / 255);
    analogWrite(bluePin, (targetB * brightness) / 255);

    // controlling speed of fading in
    unsigned long lastStep = millis(); // saves the time that this step of brightnees increase happend
    while (millis() - lastStep < 5) {} // loop that keeps going until atleast 5ms has passed since lastStep
  }
}



// fade out fucntion with RGB target values as parameters
void fadeOut(int targetR, int targetG, int targetB) {
  for (int brightness = 255; brightness >= 0; brightness--) { // brightness used to decrease red, green and blue equally fast
    analogWrite(redPin, (targetR * brightness) / 255);
    analogWrite(greenPin, (targetG * brightness) / 255);
    analogWrite(bluePin, (targetB * brightness) / 255); 

    // controlling speed of fading out
    unsigned long lastStep = millis(); // saves time that last decrease happend
    while (millis() - lastStep < 5) {} // waits until 5ms has passed
  }
}




// performs one spray and sends confirmation
void spray() {
  flashConfirmLED(); // green LED on to confirm signal was successfully received

  servo.write(90); // press down on sprayer
  unsigned long start = millis(); // save time that it happend
  while (millis() - start < 300) {}  // hold for 300 ms
  servo.write(180); // back to starting position
}



// turns confirmation LED on
void flashConfirmLED() {
  digitalWrite(greenLED, HIGH); // turn LED on
  unsigned long start = millis(); // save time that LED was turned on
  while (millis() - start < 1000) {}  // hold for 1 second
  digitalWrite(greenLED, LOW); // turn LED off
}

