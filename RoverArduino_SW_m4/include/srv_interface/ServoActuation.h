#ifndef SERVO_ACTUATION_H
#define SERVO_ACTUATION_H

#include <Arduino.h>

/**
 * @class ServoActuation
 * @brief Eine virtuelle Basisklasse zur Ansteuerung von Servo-ähnlichen Aktuatoren.
 *
 * Diese Klasse definiert eine gemeinsame Schnittstelle für alle Aktuatoren,
 * die auf einen bestimmten Winkel (Grad) eingestellt werden können.
 * Sie ist als abstrakt konzipiert und muss von einer konkreten Klasse geerbt werden,
 * die die reinen virtuellen Funktionen implementiert.
 */
class ServoActuation {
public:
    // Ein virtueller Destruktor ist für polymorphe Basisklassen unerlässlich.
    virtual ~ServoActuation() = default;

    // Reine virtuelle Funktion, die von abgeleiteten Klassen implementiert werden muss.
    virtual void setDegree(float degree) = 0;

    // Getter für den aktuellen Winkel.
    float getDegree() const;

protected:
    // Konstruktor, um den Startwinkel zu setzen. Protected, damit nur abgeleitete Klassen ihn aufrufen können.
    explicit ServoActuation(float initial_degree = 0.0f);

    float _current_degree; // Speichert den aktuell eingestellten Winkel.
};

#endif // SERVO_ACTUATION_H
