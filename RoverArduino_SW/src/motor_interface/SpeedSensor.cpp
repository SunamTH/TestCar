#include "motor_interface/SpeedSensor.h"

/**
 * @brief Konstruktor für die SpeedSensor-Basisklasse.
 *
 * Initialisiert die Drehzahl mit 0.0 und den Zeitstempel mit 0.
 */
SpeedSensor::SpeedSensor()
    : _current_rpm(0.0f), _last_update_timestamp_ms(0) {
}

/**
 * @brief Gibt die zuletzt gespeicherte Drehzahl zurück.
 *
 * @return float Die aktuelle Drehzahl in RPM.
 */
float SpeedSensor::getRPM() const {
    return _current_rpm;
}

/**
 * @brief Gibt den Zeitstempel der letzten Messung zurück.
 *
 * @return unsigned long Der Zeitstempel in Millisekunden.
 */
unsigned long SpeedSensor::getLastUpdateTime() const {
    return _last_update_timestamp_ms;
}