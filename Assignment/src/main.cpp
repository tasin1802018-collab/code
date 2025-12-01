#include <Arduino.h>

#include <Servo.h>

// --- Servo Object Initialization ---
Servo armServo;  // Controls PVC pipe lift/lower (vertical)
Servo clawServo; // Controls claw open/close (grip)
Servo baseServo; // Controls the arm sweep (horizontal)

// --- Pin Definitions ---
const int ARM_SERVO_PIN = 9;   
const int CLAW_SERVO_PIN = 10; 
const int BASE_SERVO_PIN = 11; 

const int BUTTON_PIN = 2; 

// --- Calibrated Angle Constants (CRITICAL: ADJUST THESE!) ---
const int ARM_UPRIGHT = 170;    // Upright position 
const int ARM_LOWERED = 80;     // Lowered position (90 degree drop to reach balls/cup)

// Claw Angles
const int CLAW_OPEN = 10;       // Claw fully open
const int CLAW_CLOSED = 90;     // Claw firmly closed/gripping

// Base Sweep Angles
const int BASE_BALL_SIDE = 0;   // Position to pick up the balls
const int BASE_CUP_SIDE = 180;  // Position to drop the balls (180 degree sweep)

// --- Timing Constant (milliseconds) ---
const int MOVEMENT_DELAY = 1200; // Time to wait for servo to complete move (1.2 seconds)

// state to trigger on
bool running = false;

// --- Function to execute the 7-Step Sequence ---
void executeSequence() {
  running = true;

  //Serial.println("\n--- STARTING 7-STEP CLAW ARM CYCLE ---");
  
  // Step 1: Claw open when upright (Initial Position)
  //Serial.println("Step 1: Reset - Claw Open, Arm Upright, Base at Ball Side.");
  baseServo.write(BASE_BALL_SIDE);
  armServo.write(ARM_UPRIGHT);
  clawServo.write(CLAW_OPEN);
  delay(MOVEMENT_DELAY);

  // Step 2: Fall down 90 degrees to reach the ping-pong balls
  //Serial.println("Step 2: Arm lowers 90 degrees to pick-up spot.");
  armServo.write(ARM_LOWERED);
  delay(MOVEMENT_DELAY);

  // Step 3: Grab 3 ping-pong balls by closing the claw
  //Serial.println("Step 3: CLAW GRIP (Closing to grab balls).");
  clawServo.write(CLAW_CLOSED);
  delay(MOVEMENT_DELAY);

  // Step 4: Pipe back in its initial upright position
  //Serial.println("Step 4: Arm Lifts back to Upright.");
  armServo.write(ARM_UPRIGHT);
  delay(MOVEMENT_DELAY);

  // Step 5: The claw will rotate 180 degrees (Horizontal Sweep)
  //Serial.println("Step 5: Base Sweeps 180 degrees to the Cup Location.");
  baseServo.write(BASE_CUP_SIDE);
  delay(MOVEMENT_DELAY * 2); // Longer delay for the full sweep

  // Step 6: The PVC pipe will drop 90 degrees over the cup
  //Serial.println("Step 6: Arm drops 90 degrees over the cup.");
  armServo.write(ARM_LOWERED);
  delay(MOVEMENT_DELAY);

  // Step 7: The claw will open and balls will be transferred to the cup
  //Serial.println("Step 7: CLAW DROP (Opening to release balls).");
  clawServo.write(CLAW_OPEN);
  delay(MOVEMENT_DELAY);

  // Final movement: Reset the arm and base for the next cycle (if needed).
  armServo.write(ARM_UPRIGHT);
  baseServo.write(BASE_BALL_SIDE);
  Serial.println("--- TRANSFER COMPLETE. ---");

  running = false;
}

void setup() {
  Serial.begin(9600);
  
  // Pin Setup for Button
  pinMode(BUTTON_PIN, INPUT_PULLUP); // Button connects to GND

  // Attach Servos to their pins
  armServo.attach(ARM_SERVO_PIN);
  clawServo.attach(CLAW_SERVO_PIN);
  baseServo.attach(BASE_SERVO_PIN);
  
  // Initialize to the safe start position
  baseServo.write(BASE_BALL_SIDE);
  armServo.write(ARM_UPRIGHT);
  clawServo.write(CLAW_OPEN);
  
  Serial.println("System Ready. Waiting for button press (verbal 'go' signal).");
  Serial.println("Press button or type 'w'  in Serial Monitor to start.");

}

void loop() {
  if (running) return; 

  if (Serial.available() > 0) {
    char c = Serial.read();
    if (c == 'w' || c == 'W') {
      // Clear buffer
      while (Serial.available()) Serial.read();
      executeSequence();
      return;
    }
  }

  // Check if the button is pressed (LOW because of INPUT_PULLUP)
  if (digitalRead(BUTTON_PIN) == LOW) {
    delay(30); // debounce

    executeSequence();

    if (digitalRead(BUTTON_PIN) == LOW) {
      executeSequence();

      //  avoid re-trigger
      while (digitalRead(BUTTON_PIN) == LOW) 
        { delay(10); }
    }
  }
}
