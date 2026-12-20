#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <BleKeyboard.h>

//OLED display specs (0.91-inch 128x32) fit for small hackpads
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 32
#define OLED_RESET    -1
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

//intialize bluetooth keyboard name + manufacturere
BleKeyboard bleKeyboard("Gamepad", "CrustIssues", 100);

//define pin numbers for 7 switches
const int switchPins[7] = {D2, D3, D9, D10, D6, D7,D8};

//track previous button states for debounce/press detection
bool lastState[7] = {HIGH, HIGH, HIGH, HIGH, HIGH, HIGH, HIGH};

void setup() {
  Serial.begin(115200);

  //intialize OLED display
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3c)) {
    Serial.println(F("SSD1306 allocation failed D:"));
    while(1);
  }

  //clear display and show intial boot screen
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0,0);
  display.println(F("Gamepad boooooooting..."));
  display.display();
  delay(1000);

  //set up switch pins with internal pull-up resistors
  // (assumes switches pull the pin to GND when pressed)
  for(int i = 0;  i < 7; i++) {
    pinMode(switchPins[i], INPUT_PULLUP);
  }

  //start the bluetooth keyboard service
  bleKeyboard.begin();
}

void loop() {
  //update OLED based on conn status
  display.clearDisplay();
  display.setCursor(0,0);
  display.setTextSize(1);
  display.println(F("---GAMEPAD---"));

  display.setCursor(0,16);
  if (bleKeyboard.isConnected ()) {
  display.println(F("brooo we lwk connecting"));
  } else {
    display.println(F("bro where tf are you"));
  }
  display.display();

  //only read keys if Bluetooth is connected to the PC
  if (bleKeyboard.isConnected()) {
    for (int i = 0; i < 7; i++) {
      bool currentState = digitalRead(switchPins[i]);

      //check if button was just pressed (transition from high to low)
      if (currentState == LOW && lastState [i] == HIGH) {
        executeKeyAction(i);
        delay(50); //simple debounce delay
      }
      lastState[i]= currentState;
    }
  }


//small delay to prevent hammering CPU
  delay(20);
}

//function that maps switch index (0 to 6) to its specific action
void executeKeyAction(int keyIndex) {
  switch (keyIndex) {
    case 0: //SW1: up arrow
    bleKeyboard.write(KEY_UP_ARROW);
    break;
    case 1: //SW2: down arrow
    blekeyboard.write(KEY_DOWN_ARROW);
    break;
    case 2: //SW3: left arrow
    bleKeyboard.write(KEY_LEFT_ARROW);
    break;
    case 3: //SW4: right arrow
    bleKeyboard.write(KEY_RIGHT_ARROW);
    break;
    case 4: //SW5: vol up
    bleKeyboard.write(KEY_MEDIA_VOLUME_UP);
    break;
    case 5: //SW6: vol down
    bleKeyboard.write(KEY_MEDIA_VOLUME_DOWN);
    break;
    case 6: //mute
    bleKeyboard.write(KEY_MEDIA_MUTE);
    break;
  }
}