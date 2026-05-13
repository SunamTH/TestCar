#include "motor_interface/MotorActuation.h"

/**
 * @brief Konstruktor für die MotorActuation-Basisklasse.
 *
 * @param initial_percentage Der anfängliche Ansteuerungswert in Prozent. Standardmäßig 0.0.
 *                           Der Wert wird intern nicht begrenzt; dies sollte im Konstruktor
 *                           der abgeleiteten Klasse oder beim ersten Setzen geschehen.
 */
MotorActuation::MotorActuation(float initial_percentage)
    : _current_percentage(initial_percentage) {
}

/**
 * @brief Gibt den aktuell gespeicherten Ansteuerungswert des Motors zurück.
 *
 * @return float Der aktuelle Wert in Prozent (-100.0 bis 100.0).
 */
float MotorActuation::getMotorActuation() const {
    return _current_percentage;
}
