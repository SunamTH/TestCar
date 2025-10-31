#include <Arduino.h>
#include "StateMachine/H7_StateMachine.h"

// Globales Objekt für den Zustandsautomaten des Rovers.
H7_StateMachine roverStateMachine;

/**
 * @brief Setup-Funktion: Initialisiert serielle Kommunikation, WLAN und micro-ROS.
 */
void setup() {
  roverStateMachine.init();

  
}

/**
 * @brief Hauptschleife: Führt kontinuierlich den Zustandsautomaten aus.
 */
void loop() {
  roverStateMachine.run_h7_statemachine();
}
