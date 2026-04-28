// ==========================================================
// ARDUINO 4-DIGIT STOPWATCH (COMMON ANODE)
// FORMAT: SS:CC (Seconds : Centiseconds)
// Resets after 59:99
// ==========================================================

// Digit Pins (Common Anodes)
const int d1 = 1; 
const int d2 = 2; 
const int d3 = 3; 
const int d4 = 4;

// Segment Pins
const int a = 5;  
const int b = 6;  
const int c = 7;  
const int d = 8;  
const int e = 9;  
const int f = 10; 
const int g = 11; 
const int point = 12; 

const int buttonPin = A0;

// Variables
bool running = false;
bool lastButton = HIGH;
unsigned long stopwatch = 0;      // Stores total centiseconds (10ms steps)
unsigned long previousTime = 0;
unsigned long pressStart = 0;
int currentDigit = 0;
unsigned long previousRefresh = 0;
const int refreshDelay = 2; 

void setup() {
  pinMode(buttonPin, INPUT_PULLUP);
  
  // Initialize all display pins (1-12) as OUTPUT
  for(int i = 1; i <= 12; i++) {
    pinMode(i, OUTPUT);
  }
  
  clearDigits();
  clearSegments();
}

void loop() {
  unsigned long currentMillis = millis();

  // --- BUTTON HANDLING ---
  bool currentButton = digitalRead(buttonPin);
  if (lastButton == HIGH && currentButton == LOW) {
    pressStart = currentMillis;
  }
  if (lastButton == LOW && currentButton == HIGH) {
    unsigned long duration = currentMillis - pressStart;
    if (duration >= 1000) { 
      stopwatch = 0; 
      running = false; 
    } else { 
      running = !running; 
    }
  }
  lastButton = currentButton;

  // --- TIMING (10ms increments) ---
  if (running) {
    if (currentMillis - previousTime >= 10) {
      previousTime = currentMillis;
      stopwatch++;
      
      // Reset at 6000 centiseconds (which is 60.00 seconds)
      // This ensures the max display is 59:99
      if (stopwatch >= 6000) {
        stopwatch = 0;
      }
    }
  }

  // --- REFRESH DISPLAY ---
  if (currentMillis - previousRefresh >= refreshDelay) {
    previousRefresh = currentMillis;
    refreshDisplay();
  }
}

void refreshDisplay() {
  clearDigits();
  clearSegments();

  // SPLIT TIME: SS:CC
  int displaySeconds = stopwatch / 100; // Left two digits
  int displayCenti = stopwatch % 100;   // Right two digits

  int val;
  if (currentDigit == 0) val = displaySeconds / 10; // Tens of Seconds
  else if (currentDigit == 1) val = displaySeconds % 10; // Units of Seconds
  else if (currentDigit == 2) val = displayCenti / 10;   // Tens of Millis (Centi)
  else val = displayCenti % 10;                         // Units of Millis (Centi)

  pickNumber(val);

  // Decimal point after the 2nd digit (SS.CC)
  if (currentDigit == 1) digitalWrite(point, LOW);

  // Multiplexing
  switch (currentDigit) {
    case 0: digitalWrite(d1, HIGH); break;
    case 1: digitalWrite(d2, HIGH); break;
    case 2: digitalWrite(d3, HIGH); break;
    case 3: digitalWrite(d4, HIGH); break;
  }

  currentDigit = (currentDigit + 1) % 4;
}

void clearDigits() {
  digitalWrite(d1, LOW); digitalWrite(d2, LOW);
  digitalWrite(d3, LOW); digitalWrite(d4, LOW);
}

void clearSegments() {
  digitalWrite(a, HIGH); digitalWrite(b, HIGH); digitalWrite(c, HIGH);
  digitalWrite(d, HIGH); digitalWrite(e, HIGH); digitalWrite(f, HIGH);
  digitalWrite(g, HIGH); digitalWrite(point, HIGH);
}

void pickNumber(int num) {
  switch (num) {
    case 0: setSegs(0,0,0,0,0,0,1); break;
    case 1: setSegs(1,0,0,1,1,1,1); break;
    case 2: setSegs(0,0,1,0,0,1,0); break;
    case 3: setSegs(0,0,0,0,1,1,0); break;
    case 4: setSegs(1,0,0,1,1,0,0); break;
    case 5: setSegs(0,1,0,0,1,0,0); break;
    case 6: setSegs(0,1,0,0,0,0,0); break;
    case 7: setSegs(0,0,0,1,1,1,1); break;
    case 8: setSegs(0,0,0,0,0,0,0); break;
    case 9: setSegs(0,0,0,0,1,0,0); break;
  }
}

void setSegs(int sA, int sB, int sC, int sD, int sE, int sF, int sG) {
  digitalWrite(a, sA); digitalWrite(b, sB); digitalWrite(c, sC);
  digitalWrite(d, sD); digitalWrite(e, sE); digitalWrite(f, sF);
  digitalWrite(g, sG);
}