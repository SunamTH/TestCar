#ifndef H7_STATEMACHINE_H
#define H7_STATEMACHINE_H

#include "StateMachine/RoverState.h"
#include "LAN_connection/WiFiManager.h"
#include "motor_interface/MotorActuationDC_L298PWM.h"
#include "srv_interface/ServoActuationPWM.h"
#include "motor_interface/SpeedSensor_hallABinc.h"
#include "microROS_agent/MicroRosConnection.h"
#include "core_com/SendM7ToM4.h"
#include "microROS_agent/RemoteCtrlSubscriber.h"
#include "saf/credentials.h" // Enthält WIFI_SSID, WIFI_PASSWORD, AGENT_IP, AGENT_PORT

/**
 * @class H7_StateMachine
 * @brief Verwaltet den Haupt-Zustandsautomaten des Rovers.
 *
 * Diese Klasse kapselt die Zustände (WLAN-Verbindung, micro-ROS-Verbindung, Normalbetrieb),
 * die zugehörige Logik und alle notwendigen Hardware- und Verbindungsobjekte.
 */
class H7_StateMachine {
public:
    H7_StateMachine();
    ~H7_StateMachine();

    /**
     * @brief Initialisiert die grundlegenden Komponenten wie die serielle Schnittstelle.
     */
    void init();

    /**
     * @brief Führt einen Zyklus des Zustandsautomaten und der periodischen Aufgaben aus.
     * Diese Funktion sollte kontinuierlich in der Hauptschleife (loop) aufgerufen werden.
     */
    void run_h7_statemachine();

private:
    RoverState _currentState;
    RoverState _lastState; // Um Zustandswechsel zu erkennen

    // --- Hardware- und Verbindungsobjekte ---
    WiFiManager _wifiManager;
    MotorActuationDC_L298PWM _motor_left;
    MotorActuationDC_L298PWM _motor_right;
    ServoActuationPWM _servo;
    SpeedSensor_hallABinc _sensor_left;
    SpeedSensor_hallABinc _sensor_right;
    MicroRosConnection _microRosConnection;
    SendM7ToM4 _sendM7ToM4;
    RemoteCtrlSubscriber* _remoteCtrlSubscriberPtr;

    // --- Interne Variablen für die Zustandslogik ---
    int _agent_con_attempts;

    // --- Zeitsteuerung für periodische Aufgaben ---
    unsigned long _last_rpm_update_time;

    // --- Statische Callback-Wrapper und Instanz-Zeiger ---
    // Notwendig, damit C-Style Callbacks auf Klassenmethoden zugreifen können.
    static H7_StateMachine* _instance;
    
    /**
     * @brief Statischer Callback für Motorbefehle. Leitet den Aufruf an die Instanzmethode weiter.
     */
    static void staticHandleMotorCommand(float speed);

    /**
     * @brief Statischer Callback für Servobefehle. Leitet den Aufruf an die Instanzmethode weiter.
     */
    static void staticHandleServoCommand(float angle);

    void handleMotorCommand(float speed);
    void handleServoCommand(float angle);

    const char* stateToString(RoverState state) const;
};

#endif // H7_STATEMACHINE_H
