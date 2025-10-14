#ifndef MOTOR_ACTUATION_DC_L298PWM_H
#define MOTOR_ACTUATION_DC_L298PWM_H

#include "motor_interface/MotorActuation.h"
#include <Arduino.h>

/**
 * @class MotorActuationDC_L298PWM
 * @brief Konkrete Implementierung für die Ansteuerung eines DC-Motors über einen L298N-Treiber.
 *
 * Diese Klasse steuert einen DC-Motor mittels eines PWM-Signals für die Geschwindigkeit
 * und zwei digitalen Pins für die Richtung (vorwärts/rückwärts).
 */
class MotorActuationDC_L298PWM : public MotorActuation {
public:
    /**
     * @brief Konstruktor für einen DC-Motor mit L298N-Treiber.
     * @param pwm_pin Der PWM-fähige Pin für die Geschwindigkeitssteuerung (ENA/ENB).
     * @param dir1_pin Der digitale Pin für die erste Richtung (IN1/IN3).
     * @param dir2_pin Der digitale Pin für die zweite Richtung (IN2/IN4).
     */
    MotorActuationDC_L298PWM(PinName pwm_pin, PinName dir1_pin, PinName dir2_pin);

    virtual ~MotorActuationDC_L298PWM() = default;

    // Implementierung der reinen virtuellen Funktion aus der Basisklasse.
    void setMotorActuation(float percentage) override;

private:
    const PinName _pwm_pin;
    const PinName _dir1_pin;
    const PinName _dir2_pin;
};

#endif // MOTOR_ACTUATION_DC_L298PWM_H