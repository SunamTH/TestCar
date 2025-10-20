#ifndef SPEED_SENSOR_H
#define SPEED_SENSOR_H

#include <Arduino.h>

/**
 * @class SpeedSensor
 * @brief Eine virtuelle Basisklasse für Drehzahlsensoren.
 *
 * Diese Klasse definiert eine gemeinsame Schnittstelle für alle Sensoren,
 * die die Drehzahl (Umdrehungen pro Minute, RPM) messen können.
 * Sie ist als abstrakt konzipiert und muss von einer konkreten Klasse geerbt werden,
 * die die reinen virtuellen Funktionen implementiert.
 */
class SpeedSensor {
public:
    // Ein virtueller Destruktor ist für polymorphe Basisklassen unerlässlich.
    virtual ~SpeedSensor() = default;

    /**
     * @brief Führt eine Messung durch und aktualisiert die interne Drehzahl.
     * Diese Funktion sollte periodisch aufgerufen werden, um den internen Zustand zu aktualisieren.
     */
    virtual void measureRPM() = 0;

    /**
     * @brief Gibt die zuletzt gemessene Drehzahl zurück.
     * @return float Die Drehzahl in Umdrehungen pro Minute (RPM).
     */
    float getRPM() const;

    /**
     * @brief Gibt den Zeitpunkt der letzten Aktualisierung zurück.
     * @return unsigned long Der Zeitpunkt in Millisekunden (gemäß millis()).
     */
    unsigned long getLastUpdateTime() const;

protected:
    // Konstruktor, um die Startwerte zu setzen.
    SpeedSensor();

    float _current_rpm;                     // Speichert die aktuell gemessene Drehzahl in RPM.
    unsigned long _last_update_timestamp_ms; // Zeitpunkt der letzten Aktualisierung.
};

#endif // SPEED_SENSOR_H