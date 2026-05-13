#include "srv_interface/ServoActuationPWM.h"

/**
 * @brief Konstruktor-Implementierung.
 *
 * Initialisiert die Member-Variablen, ruft den Basis-Konstruktor auf
 * und initialisiert das Servo-Objekt an dem angegebenen Pin.
 */
ServoActuationPWM::ServoActuationPWM(const int pin, float initial_degree)
    : ServoActuation(initial_degree), _pin(pin) {
    _servo.attach(_pin);
    // Setzt den Servo direkt auf seine initiale Position.
    setDegree(getDegree());
}

/**
 * @brief Setzt den Winkel des Servos.
 *
 * @param degree Der Zielwinkel im Bereich von -90.0 bis +90.0 Grad.
 *               Werte außerhalb dieses Bereichs werden automatisch begrenzt.
 */
void ServoActuationPWM::setDegree(float degree) {
    // 1. Begrenze den Eingangswinkel auf den erlaubten Bereich von -90 bis +90 Grad.
    float constrained_degree = constrain(degree, -90.0f, 90.0f);

    // 2. Aktualisiere den internen Zustand in der Basisklasse.
    _current_degree = constrained_degree;

    // 3. Rechne den Winkelbereich (-90 bis +90) auf den für die Servo-Bibliothek nötigen Bereich (0 bis 180) um.
    int servo_angle = map(constrained_degree, -90.0f, 90.0f, 0, 180);

    // 4. Sende den Befehl an den physischen Servo.
    _servo.write(servo_angle);
}
