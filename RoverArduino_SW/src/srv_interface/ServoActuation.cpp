#include "srv_interface/ServoActuation.h"

/**
 * @brief Konstruktor für die ServoActuation-Basisklasse.
 *
 * @param initial_degree Der anfängliche Winkel in Grad. Standardmäßig 0.0.
 */
ServoActuation::ServoActuation(float initial_degree)
    : _current_degree(initial_degree) {
}

/**
 * @brief Gibt den aktuell gespeicherten Winkel des Servos zurück.
 *
 * @return float Der aktuelle Winkel in Grad.
 */
float ServoActuation::getDegree() const {
    return _current_degree;
}

// Hinweis: Die reine virtuelle Funktion setDegree() wird hier nicht implementiert.
// Sie muss in jeder konkreten abgeleiteten Klasse implementiert werden.
