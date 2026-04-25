#include "core_com/SendM7ToM4.h"
#include <Arduino.h>

SendM7ToM4::SendM7ToM4() {
    // Konstruktor ist leer, die Initialisierung erfolgt in init().
}

bool SendM7ToM4::init() {
    Serial.println("[M7->M4] Booting M4 core...");
    bootM4(); // Standard-Arduino-Funktion zum Starten des M4

    Serial.println("[M7->M4] Initializing RPC communication...");
    RPC.begin();
    
    // Kurze Verzögerung, um dem M4 Zeit zum Starten zu geben.
    // In einer robusten Implementierung könnte man hier auf eine
    // "Ready"-Nachricht vom M4 warten.
    delay(1000); 

    Serial.println("[M7->M4] RPC communication initialized.");
    return true; // Annahme: RPC.begin() ist immer erfolgreich.
}

void SendM7ToM4::deinit() {
    Serial.println("[M7->M4] Deinitializing RPC communication...");
    RPC.end();
    Serial.println("[M7->M4] RPC communication ended.");
}

void SendM7ToM4::sendMotorActuation(float actuationLeft, float actuationRight) {
    // Ruft die Funktion "setMotorActuation" auf dem M4-Core auf.
    // Die Argumente werden automatisch übergeben.
    RPC.call("receiveMotorActuation", actuationLeft, actuationRight);
}

void SendM7ToM4::sendServoCommand(float angle) {
    // Ruft die Funktion "setServoAngle" auf dem M4-Core auf.
    RPC.call("receiveServoAngle", angle);
}

void SendM7ToM4::sendH7State(RoverState currentState) {
    // Ruft die Funktion "setH7State" auf dem M4-Core auf.
    // Der enum-Wert wird als Integer übertragen.
    RPC.call("receiveH7State", static_cast<int>(currentState));
}