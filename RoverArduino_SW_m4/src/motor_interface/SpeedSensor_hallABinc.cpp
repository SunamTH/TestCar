#include "motor_interface/SpeedSensor_hallABinc.h"

/**
 * @brief Konstruktor-Implementierung.
 */
SpeedSensor_hallABinc::SpeedSensor_hallABinc(PinName pinA, PinName pinB, int pulses_per_revolution)
    : SpeedSensor(), // Ruft den Konstruktor der Basisklasse auf
      _pinA(pinA),
      _pinB(pinB),
      _pulses_per_revolution(pulses_per_revolution),
      // Wir verwenden 4-fach-Dekodierung (steigende/fallende Flanke an A und B)
      _counts_per_revolution(pulses_per_revolution * 4.0f),
      _pulse_count(0),
      _last_measurement_time_us(micros()),
      _last_state_A(false) // Initialwert, wird sofort überschrieben
{
    // Konfiguriere die Pins als Eingänge mit internem Pull-up-Widerstand.
    // Das ist oft notwendig für Open-Collector-Ausgänge von Hall-Sensoren.
    pinMode(_pinA, INPUT_PULLUP);
    pinMode(_pinB, INPUT_PULLUP);

    // Registriere den statischen ISR-Handler und übergebe den 'this'-Zeiger als Parameter.
    // Lese den initialen Zustand von Pin A, bevor die Interrupts aktiviert werden.
    _last_state_A = digitalRead(_pinA);

    // Dies ist der saubere, moderne Weg, um mit Interrupts in C++-Klassen umzugehen.
    // Die Funktion wird für beide Pins registriert, da jede Flankenänderung ausgewertet werden muss.
    attachInterruptParam(digitalPinToInterrupt(_pinA), isr_handler, CHANGE, this);
    attachInterruptParam(digitalPinToInterrupt(_pinB), isr_handler, CHANGE, this);
}

/**
 * @brief Destruktor-Implementierung.
 */
SpeedSensor_hallABinc::~SpeedSensor_hallABinc() {
    // Entferne die Interrupt-Handler, um undefiniertes Verhalten zu vermeiden.
    detachInterrupt(digitalPinToInterrupt(_pinA));
    detachInterrupt(digitalPinToInterrupt(_pinB));
}

/**
 * @brief Berechnet die Drehzahl seit dem letzten Aufruf.
 */
void SpeedSensor_hallABinc::measureRPM() {
    long current_pulse_count;
    unsigned long dt_ms;

    dt_ms = millis() -_last_update_timestamp_ms;

    if (dt_ms >= EVAL_TIMEOUT_MS){
        
        // Kritischer Abschnitt: Lese den Zählerwert atomar, indem Interrupts kurz deaktiviert werden.
        noInterrupts();
        current_pulse_count = _pulse_count;
        _pulse_count = 0; // Setze den Zähler für die nächste Messperiode zurück.
        interrupts();

        unsigned long now_us = micros();
        unsigned long dt_us = now_us - _last_measurement_time_us;
        _last_measurement_time_us = now_us;

        if (dt_us > 0) {
            // Berechnung:
            // (Impulse / Zeit_in_us) * 1.000.000 -> Impulse pro Sekunde
            // (Impulse_pro_Sekunde / Impulse_pro_Umdrehung) -> Umdrehungen pro Sekunde
            // (Umdrehungen_pro_Sekunde * 60) -> Umdrehungen pro Minute (RPM)
            float revolutions = (float)current_pulse_count / _counts_per_revolution;
            float rps = revolutions / ((float)dt_us / 1000000.0f);
            _current_rpm = rps * 60.0f;
        } else {
            // Falls die Zeitdifferenz 0 ist (sehr schneller Aufruf), behalte den alten Wert.
            // Dies verhindert eine Division durch Null.
        }

        _last_update_timestamp_ms = millis(); // Aktualisiere den Zeitstempel der Basisklasse.
    }
}

/**
 * @brief Die eigentliche ISR-Logik zur Quadratur-Dekodierung.
 */
void SpeedSensor_hallABinc::_handleInterrupt() {
    // Lese den aktuellen Zustand von Pin A und Pin B
    bool current_state_A = digitalRead(_pinA);
    bool current_state_B = digitalRead(_pinB);

    // Prüfe, ob sich Pin A geändert hat
    if (current_state_A != _last_state_A) {
        // Eine Flanke an Pin A ist aufgetreten.
        // Die Richtung hängt vom Zustand von Pin B ab.
        if (current_state_B != current_state_A) {
            _pulse_count++; // Vorwärts
        } else {
            _pulse_count--; // Rückwärts
        }
    } else {
        // Wenn sich Pin A nicht geändert hat, muss sich Pin B geändert haben.
        // Die Logik ist hier umgekehrt.
        if (current_state_B == current_state_A) {
            _pulse_count++; // Vorwärts
        } else {
            _pulse_count--; // Rückwärts
        }
    }

    // Speichere den aktuellen Zustand von A für den nächsten Interrupt
    _last_state_A = current_state_A;
}

/**
 * @brief Statischer ISR-Wrapper, der den Kontext zur richtigen Instanz weiterleitet.
 */
void SpeedSensor_hallABinc::isr_handler(void* context) {
    // Wandle den void-Zeiger zurück in einen Zeiger auf die Klasseninstanz
    // und rufe die nicht-statische Handler-Methode auf.
    if (context != nullptr) {
        static_cast<SpeedSensor_hallABinc*>(context)->_handleInterrupt();
    }
}