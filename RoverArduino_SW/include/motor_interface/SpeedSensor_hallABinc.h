#ifndef SPEED_SENSOR_HALL_AB_INC_H
#define SPEED_SENSOR_HALL_AB_INC_H

#include "motor_interface/SpeedSensor.h"

/**
 * @class SpeedSensor_hallABinc
 * @brief Konkrete Implementierung für einen Inkrementalgeber (Quadratur-Encoder) mit A/B-Signalen.
 *
 * Diese Klasse liest die Signale eines Quadratur-Encoders über Interrupts aus,
 * um sowohl die Geschwindigkeit als auch die Richtung zu bestimmen. Die Richtung
 * wird durch das Vorzeichen der RPM (Umdrehungen pro Minute) dargestellt.
 *
 * Die Klasse ist für die Verwendung mit Arduino-Interrupts konzipiert.
 */
class SpeedSensor_hallABinc : public SpeedSensor {
public:
    /**
     * @brief Konstruktor für den Quadratur-Encoder-Sensor.
     * @param pinA Der Arduino-Pin für das A-Signal des Encoders.
     * @param pinB Der Arduino-Pin für das B-Signal des Encoders.
     * @param pulses_per_revolution Die Anzahl der Impulse, die der Encoder pro voller Umdrehung liefert.
     *        Beachte: Die Klasse nutzt 4-fach-Dekodierung, zähle also die physikalischen Impulse, nicht die Flanken.
     */
    SpeedSensor_hallABinc(PinName pinA, PinName pinB, int pulses_per_revolution);

    /**
     * @brief Destruktor. Löst die Interrupts vom Pin.
     */
    virtual ~SpeedSensor_hallABinc();

    /**
     * @brief Berechnet die aktuelle Drehzahl basierend auf den seit dem letzten Aufruf gezählten Impulsen.
     *
     * Diese Funktion sollte periodisch in der Hauptschleife aufgerufen werden.
     * Sie ist nicht für den Aufruf aus einer ISR gedacht.
     */
    void measureRPM() override;

private:
    // Pin-Nummern für die Encoder-Signale
    const PinName _pinA;
    const PinName _pinB;

    // Sensor-Konfiguration
    const int _pulses_per_revolution;
    const float _counts_per_revolution; // Vorkalkuliert für 4x-Dekodierung

    // Konstante, die bestimmt, nach welcher Zeit die Funktion frühestens ausgewertet werden soll.
    static const unsigned long EVAL_TIMEOUT_MS = 50;

    // Zustandsvariablen
    volatile long _pulse_count; // Muss volatile sein, da in ISR geändert
    unsigned long _last_measurement_time_us;
    volatile bool _last_state_A; // Speichert den letzten Zustand von Pin A für die Dekodierung

    /**
     * @brief Die eigentliche Interrupt-Handler-Logik.
     * Wird von den statischen Wrappern aufgerufen.
     */
    void _handleInterrupt();

    /**
     * @brief Statischer ISR-Handler, der einen Kontext-Zeiger empfängt.
     * @param context Ein void-Zeiger auf die Instanz von SpeedSensor_hallABinc.
     */
    static void isr_handler(void* context);
};

#endif // SPEED_SENSOR_HALL_AB_INC_H