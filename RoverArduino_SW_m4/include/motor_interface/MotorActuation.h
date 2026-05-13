#ifndef MOTOR_ACTUATION_H
#define MOTOR_ACTUATION_H

/**
 * @class MotorActuation
 * @brief Eine rein abstrakte Basisklasse für die Ansteuerung von Motoren.
 *
 * Diese Klasse definiert eine gemeinsame Schnittstelle für Aktuatoren,
 * die über einen prozentualen Wert (-100% bis +100%) ihrer maximalen
 * Drehzahl/Leistung gesteuert werden. Sie ist als abstrakt konzipiert
 * und muss von einer konkreten Klasse geerbt werden, die die reinen
 * virtuellen Funktionen implementiert.
 */
class MotorActuation {
public:
    // Ein virtueller Destruktor ist für polymorphe Basisklassen unerlässlich.
    virtual ~MotorActuation() = default;

    // Reine virtuelle Funktion, die von abgeleiteten Klassen implementiert werden muss.
    virtual void setMotorActuation(float percentage) = 0;

    // Getter für den aktuellen Ansteuerungswert in Prozent.
    float getMotorActuation() const;

protected:
    // Konstruktor, um den Startwert zu setzen. Protected, damit nur abgeleitete Klassen ihn aufrufen können.
    explicit MotorActuation(float initial_percentage = 0.0f);

    float _current_percentage; // Speichert den aktuellen Ansteuerungswert (-100.0 bis 100.0).
};

#endif // MOTOR_ACTUATION_H
