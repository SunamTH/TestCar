#ifndef SEND_M7_TO_M4_H
#define SEND_M7_TO_M4_H

#include <RPC.h>
#include "StateMachine/RoverState.h"

/**
 * @class SendM7ToM4
 * @brief Verwaltet die RPC-Kommunikation vom M7- zum M4-Core.
 *
 * Diese Klasse kapselt das Starten des M4-Cores, das Initialisieren der
 * RPC-Kommunikation und stellt Methoden bereit, um Befehle (Motor, Servo)
 * und Zustandsinformationen an den M4-Core zu senden.
 */
class SendM7ToM4 {
public:
    SendM7ToM4();

    /**
     * @brief Startet den M4-Core und initialisiert die RPC-Kommunikation.
     * @return true bei Erfolg, andernfalls false.
     */
    bool init();

    /**
     * @brief Beendet die RPC-Kommunikation.
     */
    void deinit();

    /**
     * @brief Sendet die Ansteuerungswerte für beide Motoren an den M4-Core.
     * @param actuationLeft Ansteuerung für den linken Motor (-1.0 bis 1.0).
     * @param actuationRight Ansteuerung für den rechten Motor (-1.0 bis 1.0).
     */
    void sendMotorActuation(float actuationLeft, float actuationRight);

    /**
     * @brief Sendet einen Servobefehl (Winkel) an den M4-Core.
     * @param angle Der Zielwinkel für das Servo.
     */
    void sendServoCommand(float angle);

    /**
     * @brief Sendet den aktuellen Zustand des H7-Zustandsautomaten an den M4-Core.
     * @param currentState Der zu sendende Zustand vom Typ RoverState.
     */
    void sendH7State(RoverState currentState);
};

#endif // SEND_M7_TO_M4_H
