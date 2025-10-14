#include "motor_interface/MotorActuationDC_L298PWM.h"

/**
 * @brief Konstruktor-Implementierung.
 *
 * Initialisiert die Pins als Ausgänge und setzt den Motor in einen definierten Stopp-Zustand.
 */
MotorActuationDC_L298PWM::MotorActuationDC_L298PWM(PinName pwm_pin, PinName dir1_pin, PinName dir2_pin)
    : MotorActuation(0.0f), _pwm_pin(pwm_pin), _dir1_pin(dir1_pin), _dir2_pin(dir2_pin) {
    // Konfiguriere alle Pins als Ausgänge
    pinMode(_pwm_pin, OUTPUT);
    pinMode(_dir1_pin, OUTPUT);
    pinMode(_dir2_pin, OUTPUT);

    // Setze den Motor initial auf Stopp
    setMotorActuation(0.0f);
}

/**
 * @brief Setzt die Geschwindigkeit und Richtung des DC-Motors.
 *
 * @param percentage Der Zielwert von -100.0 (volle Kraft rückwärts) bis +100.0 (volle Kraft vorwärts).
 *                   Ein Wert, dessen Absolutbetrag kleiner als 0.1 ist, wird als Stopp interpretiert (Totzone).
 */
void MotorActuationDC_L298PWM::setMotorActuation(float percentage) {
    // 1. Begrenze den Eingangswert auf den erlaubten Bereich von -100 bis +100.
    float constrained_percentage = constrain(percentage, -100.0f, 100.0f);

    // 2. Aktualisiere den internen Zustand in der Basisklasse.
    _current_percentage = constrained_percentage;

    // 3. Definiere die Totzone um den Nullpunkt.
    const float dead_zone = 0.1f;

    if (constrained_percentage > dead_zone) {
        // Vorwärtsbewegung
        digitalWrite(_dir1_pin, HIGH);
        digitalWrite(_dir2_pin, LOW);

        // Rechne den Prozentwert auf den PWM-Bereich (0-255) um.
        int pwm_value = map(constrained_percentage, 0.0f, 100.0f, 0, 255);
        analogWrite(_pwm_pin, pwm_value);

    } else if (constrained_percentage < -dead_zone) {
        // Rückwärtsbewegung
        digitalWrite(_dir1_pin, LOW);
        digitalWrite(_dir2_pin, HIGH);

        // Rechne den absoluten Prozentwert auf den PWM-Bereich (0-255) um.
        int pwm_value = map(abs(constrained_percentage), 0.0f, 100.0f, 0, 255);
        analogWrite(_pwm_pin, pwm_value);

    } else {
        // Stopp (innerhalb der Totzone)
        // Setze beide Richtungs-Pins auf LOW, um den Motor aktiv zu bremsen (je nach Treiber).
        digitalWrite(_dir1_pin, LOW);
        digitalWrite(_dir2_pin, LOW);
        // Schalte das PWM-Signal ab.
        analogWrite(_pwm_pin, 0);
    }
}