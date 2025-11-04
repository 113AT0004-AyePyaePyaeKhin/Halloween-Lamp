const int redPin = 9;       // Red channel of RGB LED
const int buttonPin = 2;     // Button input
bool flickerOn = false;      // Flicker state

void setup() {
  pinMode(redPin, OUTPUT);
  pinMode(buttonPin, INPUT_PULLUP); // Use internal pull-up resistor
}

void loop() {
  static bool lastButtonState = HIGH;
  bool currentButtonState = digitalRead(buttonPin);

  // Detect button press (falling edge)
  if (lastButtonState == HIGH && currentButtonState == LOW) {
    flickerOn = !flickerOn;  // Toggle flicker state
    delay(200);              // Debounce delay
  }
  lastButtonState = currentButtonState;

  if (flickerOn) {
    int brightness = random(100, 255);       // Random brightness
    analogWrite(redPin, 255 - brightness);   // Invert for common anode
    delay(random(30, 150));                  // Random flicker speed
  } else {
    analogWrite(redPin, 255);                // Turn off LED (fully off)
  }
}