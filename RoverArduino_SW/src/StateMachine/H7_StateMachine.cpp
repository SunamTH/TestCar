#include "StateMachine/H7_StateMachine.h"
#include <Arduino.h>

// --- PIN-Definitionen und Hardware-Konstanten ---
const PinName MOTOR_LEFT_PIN_PWM = PH_15;
const PinName MOTOR_LEFT_PIN_DIR1 = PI_3;
const PinName MOTOR_LEFT_PIN_DIR2 = PI_2;

const PinName MOTOR_RIGHT_PIN_PWM = PK_1;
const PinName MOTOR_RIGHT_PIN_DIR1 = PA_9;
const PinName MOTOR_RIGHT_PIN_DIR2 = PA_10;

const PinName ENCODER_LEFT_PIN_A = PJ_9;
const PinName ENCODER_LEFT_PIN_B = PJ_8;
const PinName ENCODER_RIGHT_PIN_A = PH_11;
const PinName ENCODER_RIGHT_PIN_B = PH_12;

const int PULSES_PER_REVOLUTION = 11;
const int SERVO_PIN = D2;

// --- Zeitsteuerungs-Konstanten ---
const unsigned long RPM_UPDATE_INTERVAL_MS = 200;

// Initialisierung des statischen Instanz-Zeigers
H7_StateMachine* H7_StateMachine::_instance = nullptr;

H7_StateMachine::H7_StateMachine() :
    _currentState(WIFI_DISCONNECTED),
    _lastState(WIFI_DISCONNECTED), // Initial auf denselben Zustand setzen
    _wifiManager(WIFI_SSID, WIFI_PASSWORD),
    _motor_left(MOTOR_LEFT_PIN_PWM, MOTOR_LEFT_PIN_DIR1, MOTOR_LEFT_PIN_DIR2),
    _motor_right(MOTOR_RIGHT_PIN_PWM, MOTOR_RIGHT_PIN_DIR1, MOTOR_RIGHT_PIN_DIR2),
    _servo(SERVO_PIN, 0.0f),
    _sensor_left(ENCODER_LEFT_PIN_A, ENCODER_LEFT_PIN_B, PULSES_PER_REVOLUTION),
    _sensor_right(ENCODER_RIGHT_PIN_A, ENCODER_RIGHT_PIN_B, PULSES_PER_REVOLUTION),
    _microRosConnection(),
    _remoteCtrlSubscriberPtr(nullptr),
    _agent_con_attempts(0),
    _last_rpm_update_time(0)
{
    _instance = this; // Statischen Zeiger auf diese Instanz setzen
}

H7_StateMachine::~H7_StateMachine() {
    _sendM7ToM4.deinit();
    delete _remoteCtrlSubscriberPtr;
}

void H7_StateMachine::init() {
    Serial.begin(115200);
    Serial.println("--- Rover-Software startet ---");

    _sendM7ToM4.init(); // M4-Core und RPC starten
    Serial.println("H7_StateMachine initialisiert. Starte Zustandsmaschine...");
}

void H7_StateMachine::run_h7_statemachine() {
    // Zustandswechsel loggen
    if (_currentState != _lastState) {
        Serial.print("[State] Wechsel von ");
        Serial.print(stateToString(_lastState));
        Serial.print(" nach ");
        Serial.println(stateToString(_currentState));
        _sendM7ToM4.sendH7State(_currentState); // Sende neuen Zustand an M4
        _lastState = _currentState;
    }

    switch (_currentState) {
        case WIFI_DISCONNECTED: {
            Serial.println("[State] WIFI_DISCONNECTED");

            // Zerstören der Klassen für ROS Verbindung.
            delete _remoteCtrlSubscriberPtr; _remoteCtrlSubscriberPtr = nullptr;
            _microRosConnection.deinit();

            if (_wifiManager.connect(10000)) {
                Serial.println("  -> WLAN-Verbindung erfolgreich. Wechsle zu WIFI_CONNECTED.");
                _currentState = WIFI_CONNECTED;
            } else {
                Serial.println("  -> WLAN-Verbindung fehlgeschlagen. Versuche in 5s erneut...");
                delay(5000);
            }
            break;
        }

        case WIFI_CONNECTED: {
            if (!_wifiManager.isConnected()) {
                Serial.println("[State] WIFI_CONNECTED -> WLAN verloren! Wechsle zu WIFI_DISCONNECTED.");
                _currentState = WIFI_DISCONNECTED;
                break;
            }

            if (!_microRosConnection.isInitialized()) {
                Serial.println("[State] WIFI_CONNECTED: Versuche, micro-ROS Connection zu initialisieren...");
                MicroRosConnection::configureTransport(AGENT_IP, AGENT_PORT);

                if (!_microRosConnection.pingAgent(1000, 10)) {
                    Serial.println("[State] WIFI_CONNECTED: Ping des Agenten schlägt fehl.");
                    _agent_con_attempts++;
                    if (_agent_con_attempts >= 10) {
                        _agent_con_attempts = 0;
                        _wifiManager.disconnect();
                        _currentState = WIFI_DISCONNECTED;
                        Serial.println("  -> Zu viele Ping-Versuche. Wechsel in WIFI_DISCONNECTED");
                    }
                    break;
                }

                if (_microRosConnection.init()) {
                    Serial.println("  -> micro-ROS Kommunikation erfolgreich initialisiert.");
                } else {
                    _agent_con_attempts++;
                    if (_agent_con_attempts > 10) {
                        _agent_con_attempts = 0;
                        _wifiManager.disconnect();
                        _currentState = WIFI_DISCONNECTED;
                        Serial.println("  -> Zu viele Init-Versuche. Wechsel in WIFI_DISCONNECTED");
                    } else {
                        Serial.println("  -> FEHLER: Kommunikation-Initialisierung fehlgeschlagen. Versuche in 2s erneut...");
                        delay(2000);
                    }
                    break;
                }
            }

            if (_remoteCtrlSubscriberPtr == nullptr) {
                Serial.println("[State] WIFI_CONNECTED: Versuche, RemoteCtrlSubscriber zu initialisieren...");
                _remoteCtrlSubscriberPtr = new RemoteCtrlSubscriber(staticHandleMotorCommand, staticHandleServoCommand);

                if (_remoteCtrlSubscriberPtr->init(&_microRosConnection)) {
                    Serial.println("  -> RemoteCtrl erfolgreich initialisiert. Warte auf ersten Verbindungsnachweis...");
                    unsigned long start_time = millis();
                    while (millis() - start_time < 5000) { // Warte max 5s
                        _microRosConnection.spinSome();
                        if (_microRosConnection.isConnectionAlive(1000)) break;
                    }

                    if (_microRosConnection.isConnectionAlive(1000)) {
                        _currentState = NORMAL_OPERATION;
                        _agent_con_attempts = 0;
                    } else {
                         Serial.println("  -> FEHLER: Kein Watchdog-Signal empfangen. Starte Verbindung neu.");
                         delete _remoteCtrlSubscriberPtr; _remoteCtrlSubscriberPtr = nullptr;
                         _microRosConnection.deinit();
                         delay(2000);
                    }
                } else {
                    Serial.println("  -> FEHLER: RemoteCtrl-Initialisierung fehlgeschlagen. Starte Verbindung neu...");
                    delete _remoteCtrlSubscriberPtr; _remoteCtrlSubscriberPtr = nullptr;
                    _microRosConnection.deinit();
                    delay(2000);
                }
            }
            break;
        }

        case NORMAL_OPERATION: {
            if (!_microRosConnection.isConnectionAlive(5000)) {
                Serial.println("[State] NORMAL_OPERATION -> Agentenverbindung verloren! Wechsle zu WIFI_DISCONNECTED");
                _wifiManager.disconnect();
                _currentState = WIFI_DISCONNECTED;
                break;
            }
            _microRosConnection.spinSome();
            break;
        }
    }

    // --- Periodische Aufgaben ---
    _sensor_left.measureRPM();
    _sensor_right.measureRPM();

    unsigned long current_time = millis();
    if (current_time - _last_rpm_update_time >= RPM_UPDATE_INTERVAL_MS) {
        _last_rpm_update_time = current_time;
        // char buffer[100];
        // snprintf(buffer, sizeof(buffer), "RPM Left: %.2f, RPM Right: %.2f", _sensor_left.getRPM(), _sensor_right.getRPM());
        // Serial.println(buffer);
    }
}

// --- Implementierung der statischen Wrapper und der Instanzmethoden ---
void H7_StateMachine::staticHandleMotorCommand(float speed) {
    if (_instance) _instance->handleMotorCommand(speed);
}

void H7_StateMachine::staticHandleServoCommand(float angle) {
    if (_instance) _instance->handleServoCommand(angle);
}

void H7_StateMachine::handleMotorCommand(float speed) {
    float actuation = speed;
    _motor_left.setMotorActuation(actuation);
    _motor_right.setMotorActuation(actuation);
    _sendM7ToM4.sendMotorActuation(actuation, actuation);
}

void H7_StateMachine::handleServoCommand(float angle) {
    float servo_angle = -angle;
    _servo.setDegree(servo_angle);
    _sendM7ToM4.sendServoCommand(servo_angle);
}

const char* H7_StateMachine::stateToString(RoverState state) const {
    switch (state) {
        case WIFI_DISCONNECTED:
            return "WIFI_DISCONNECTED";
        case WIFI_CONNECTED:
            return "WIFI_CONNECTED";
        case NORMAL_OPERATION:
            return "NORMAL_OPERATION";
        default:
            return "UNKNOWN_STATE";
    }
}
