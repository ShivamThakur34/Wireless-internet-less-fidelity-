#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// Define screen dimensions
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64 // Change to 32 if using a 128x32 OLED
#define OLED_RESET    -1
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// Pin definitions
const int buttonPin = 12; // GPIO 12 (D6)
const int ledPin = 13;    // GPIO 13 (D7)

// Variables to keep track of button press states
int buttonState = 0;
int lastButtonState = 0;
unsigned long lastDebounceTime = 0;
unsigned long debounceDelay = 50; // debounce time in milliseconds
int pressCount = 0;
bool emergencyDisplayed = false;

void setup() {
  Serial.begin(115200);

  // Initialize the OLED display
  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println(F("SSD1306 allocation failed"));
    for(;;); // Loop forever if display initialization fails
  }
  display.clearDisplay(); // Clear the display buffer

  // Set up button pin with internal pull-up resistor
  pinMode(buttonPin, INPUT_PULLUP);

  // Set up LED pin
  pinMode(ledPin, OUTPUT);
  digitalWrite(ledPin, LOW); // Ensure LED is off initially
}

void loop() {
  int reading = digitalRead(buttonPin);

  // Check for button press
  if (reading != lastButtonState) {
    lastDebounceTime = millis(); // reset debounce timer
  }

  if ((millis() - lastDebounceTime) > debounceDelay) {
    if (reading != buttonState) {
      buttonState = reading;

      // Button press detected
      if (buttonState == LOW) { // Button is pressed
        pressCount++;
        Serial.print("Button pressed count: ");
        Serial.println(pressCount);

        // Check if button was pressed 3 times
        if (pressCount >= 3) {
          pressCount = 0; // Reset press count
          displayEmergency(); // Display emergency message
          digitalWrite(ledPin, HIGH); // Turn on LED
          delay(3000); // Keep LED on for 3 seconds
          digitalWrite(ledPin, LOW); // Turn off LED
        }
      }
    }
  }

  lastButtonState = reading; // Save the reading for next loop
}

void displayEmergency() {
  display.clearDisplay(); // Clear the display buffer
  display.setTextSize(1); // Set text size
  display.setTextColor(SSD1306_WHITE); // Set text color
  display.setCursor(0, 0); // Set cursor position
  display.println(F("EMERGENCY EMERGENCY EMERGENCY"));
  display.display(); // Update the OLED display
}
