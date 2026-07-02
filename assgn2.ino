// Kwabe's 7-Segment Countdown Timer
// Counts 9 -> 0 with buzzer tones

const int segPins[] = {2, 3, 4, 5, 6, 7, 9}; // pins for a,b,c,d,e,f,g
const int totalSegs = 7;
const int piezoPin = 8; // changed from buzzerPin

// Segment patterns: 1 = ON, 0 = OFF
// Segments: a b c d e f g
byte digitMap[10][7] = {
  {1, 1, 1, 1, 1, 1, 0}, // 0
  {0, 1, 1, 0, 0, 0, 0}, // 1
  {1, 1, 0, 1, 1, 0, 1}, // 2
  {1, 1, 1, 1, 0, 0, 1}, // 3
  {0, 1, 1, 0, 0, 1, 1}, // 4
  {1, 0, 1, 1, 0, 1, 1}, // 5
  {1, 0, 1, 1, 1, 1, 1}, // 6
  {1, 1, 1, 0, 0, 0, 0}, // 7
  {1, 1, 1, 1, 1, 1, 1}, // 8
  {1, 1, 1, 1, 0, 1, 1} // 9
};

void displayNumber(int num) {
  if (num < 0 || num > 9) return; // safety check
  
  for (int seg = 0; seg < totalSegs; seg++) {
    digitalWrite(segPins[seg], digitMap[num][seg]);
  }
}

void setup() {
  Serial.begin(9600);
  pinMode(piezoPin, OUTPUT);

  // Set all segment pins as outputs
  for (int seg = 0; seg < totalSegs; seg++) {
    pinMode(segPins[seg], OUTPUT);
  }
  
  Serial.println(">>> KWABE'S COUNTDOWN STARTING <<<");

  // Countdown from 9 to 1
  for (int timer = 9; timer >= 1; timer--) {
    Serial.print("T-minus ");
    Serial.println(timer);

    displayNumber(timer);

    // Higher pitch as we get closer to 0
    int pitch = 200 + (timer * 30); 
    tone(piezoPin, pitch, 400);
    delay(1000);
  }
  
  // Final blast
  displayNumber(0);
  tone(piezoPin, 800, 1200); // longer, higher final beep
  Serial.println(">>> LAUNCH! Countdown Done <<<");
}

void loop() {
  // Empty - runs once in setup
  // Could add button to restart here later
}