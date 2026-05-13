#ifndef SERVO_ACTUATION_PWM_H
#define SERVO_ACTUATION_PWM_H

#include "srv_interface/ServoActuation.h"
#include <Servo.h>

/**
 * @class ServoActuationPWM
 * @brief Eine konkrete Implementierung von ServoActuation für Standard-PWM-Servos.
 *
 * Diese Klasse verwendet die Arduino <Servo.h> Bibliothek, um einen Servo
 * über ein PWM-Signal anzusteuern.
 */
class ServoActuationPWM : public ServoActuation {
public:
    /**
     * @brief Konstruktor für einen PWM-Servo.
     * @param pin Die Arduino-Pin-Nummer, an die der Servo angeschlossen ist.
     * @param initial_degree Der Startwinkel des Servos (Standard: 0.0 Grad).
     */
    ServoActuationPWM(const int pin, float initial_degree = 0.0f);

    // Der Standard-Destruktor ist ausreichend.
    virtual ~ServoActuationPWM() = default;

    // Implementierung der reinen virtuellen Funktion aus der Basisklasse.
    void setDegree(float degree) override;

private:
    Servo _servo;       // Das Servo-Objekt aus der Arduino-Bibliothek.
    const int _pin;     // Die Pin-Nummer, an der der Servo angeschlossen ist.
};

#endif // SERVO_ACTUATION_PWM_H
