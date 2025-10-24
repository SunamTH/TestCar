#include <Arduino.h>
#include "saf/credentials.h" // Diese Datei enthält WIFI_SSID und WIFI_PASSWORD

// --- Eigene Klassen für eine saubere Architektur ---
#include "LAN_connection/WiFiManager.h"
#include "motor_interface/MotorActuationDC_L298PWM.h"
#include "srv_interface/ServoActuationPWM.h"
#include "motor_interface/SpeedSensor_hallABinc.h"
#include "microROS_agent/MicroRosConnection.h"
#include "microROS_agent/RemoteCtrlSubscriber.h"


// --- Manuelle micro-ROS Transport-Konfiguration ---
// Diese Header werden benötigt, um den Transport manuell zu konfigurieren,
// da die Standard-Hilfsfunktion set_microros_wifi_transports() die Verbindung
// selbst aufbauen will, was mit unserem WiFiManager kollidiert.
#include <micro_ros_platformio.h>
#include <WiFi.h>

// --- Globale Objekte unserer Manager-Klassen ---
// (In einer komplexeren Anwendung könnten diese auch in einer Haupt-App-Klasse gekapselt sein)

WiFiManager wifiManager(WIFI_SSID, WIFI_PASSWORD);

// --- PIN-Definitionen und Hardware-Objekte ---
// Bitte die korrekten PIN-Nummern eintragen.
const PinName MOTOR_LEFT_PIN_PWM =  PH_15;// Motor 1 PWM
const PinName MOTOR_LEFT_PIN_DIR1 = PI_3;// Motor 1 IN1
const PinName MOTOR_LEFT_PIN_DIR2 = PI_2 ; //Motor 1 IN2

const PinName MOTOR_RIGHT_PIN_PWM  = PK_1;  // Motor 2 PWM
const PinName MOTOR_RIGHT_PIN_DIR1 = PA_9; // Motor 2 IN3
const PinName MOTOR_RIGHT_PIN_DIR2  = PA_10; // Motor 2 IN4

// --- PIN-Definitionen für die Encoder ---
const PinName ENCODER_LEFT_PIN_A = PJ_9;  // linker Encoder Pin A
const PinName ENCODER_LEFT_PIN_B = PJ_8;  // linker Encoder Pin B
const PinName ENCODER_RIGHT_PIN_A = PH_11; // rechter Encoder Pin A
const PinName ENCODER_RIGHT_PIN_B = PH_12; // rechter Encoder Pin B

const int PULSES_PER_REVOLUTION = 11; // Gemäß Motordokumentation

const int SERVO_PIN = D2;  // Servo PWM Pin

MotorActuationDC_L298PWM motor_left(MOTOR_LEFT_PIN_PWM, MOTOR_LEFT_PIN_DIR1, MOTOR_LEFT_PIN_DIR2);
MotorActuationDC_L298PWM motor_right(MOTOR_RIGHT_PIN_PWM, MOTOR_RIGHT_PIN_DIR1, MOTOR_RIGHT_PIN_DIR2);
ServoActuationPWM servo(SERVO_PIN, 0.0f); // Startet in Mittelstellung (0 Grad)

// --- Sensor-Objekte erstellen ---
SpeedSensor_hallABinc sensor_left(ENCODER_LEFT_PIN_A, ENCODER_LEFT_PIN_B, PULSES_PER_REVOLUTION);
SpeedSensor_hallABinc sensor_right(ENCODER_RIGHT_PIN_A, ENCODER_RIGHT_PIN_B, PULSES_PER_REVOLUTION);


// --- Vereinfachte Zustandsmaschine ---
enum RoverState {
  WIFI_DISCONNECTED,
  WIFI_CONNECTED,
  NORMAL_OPERATION
};
RoverState currentState = WIFI_DISCONNECTED;

// Deklaration der Callback-Funktionen, die an den MicroRosNode übergeben werden.
void handleMotorCommand(float speed);
void handleServoCommand(float angle);

// Statisches Objekt für die micro-ROS-Verbindung anstelle eines Zeigers
MicroRosConnection microRosConnection;
RemoteCtrlSubscriber* remoteCtrlSubscriberPtr = nullptr;

int agent_con_attempts = 0;

// --- Zeitsteuerung für periodische Aufgaben ---
unsigned long last_rpm_update_time = 0;
const unsigned long RPM_UPDATE_INTERVAL_MS = 200; // 0,2 Sekunden
unsigned long last_spin_status_print_time = 0;
const unsigned long SPIN_STATUS_PRINT_INTERVAL_MS = 2000; // 2 Sekunden
unsigned long last_agent_ping_time = 0;
const unsigned long AGENT_PING_INTERVAL_MS = 3000; // Alle 3 Sekunden pingen

/**
 * @brief Callback, der vom MicroRosNode aufgerufen wird, um den Motor zu steuern.
 */
void handleMotorCommand(float speed) {
  //Serial.print("Motor-Befehl empfangen: Geschwindigkeit = ");
  //Serial.println(speed);
  motor_left.setMotorActuation(speed*0.4);
  motor_right.setMotorActuation(speed*0.4);
}

/**
 * @brief Callback, der vom MicroRosNode aufgerufen wird, um das Servo zu steuern.
 */
void handleServoCommand(float angle) {
  //Serial.print("Servo-Befehl empfangen: Winkel = ");
  //Serial.println(-angle);
  servo.setDegree(-angle);
}

/**
 * @brief Setup-Funktion: Initialisiert serielle Kommunikation, WLAN und micro-ROS.
 */
void setup() {
  Serial.begin(115200);
  //while (!Serial) { delay(10); } // Warten auf serielle Verbindung

  // Die Pin-Konfiguration (pinMode) wird bereits im Konstruktor der Motor-Klasse erledigt.
  // Ein expliziter init()-Aufruf ist hier nicht nötig.

  Serial.println("--- Rover-Software startet ---");
  Serial.println("Setup abgeschlossen. Starte Zustandsmaschine in loop().");
}

void loop() {
  switch (currentState) {
    case WIFI_DISCONNECTED: {
      Serial.println("[State] WIFI_DISCONNECTED");

      // Stelle sicher, dass die micro-ROS-Ressourcen freigegeben sind, bevor neu verbunden wird.
      // Die Reihenfolge ist wichtig! Erst Subscriber, dann die Connection.
      delete remoteCtrlSubscriberPtr; remoteCtrlSubscriberPtr = nullptr;
      microRosConnection.deinit();

      // Versuche, eine WLAN-Verbindung herzustellen.
      if (wifiManager.connect(10000)) {
        Serial.println("  -> WLAN-Verbindung erfolgreich. Wechsle zu WIFI_CONNECTED.");
        currentState = WIFI_CONNECTED;
      } else {
        Serial.println("  -> WLAN-Verbindung fehlgeschlagen. Versuche in 5s erneut...");
        delay(5000);
      }
      break;
    }
    
    case WIFI_CONNECTED: {
      // Prüfe, ob die WLAN-Verbindung noch besteht. Wenn nicht, wechsle den Zustand.
      if (!wifiManager.isConnected()) {
        Serial.println("[State] WIFI_CONNECTED -> WLAN verloren! Wechsle zu WIFI_DISCONNECTED.");
        currentState = WIFI_DISCONNECTED;
        break; // Verlasse diesen Zustand sofort
      }


      // Wenn wir im verbundenen Zustand sind, aber noch keinen microRosConnectionPtr Knoten haben,
      // versuchen wir, einen zu erstellen und zu initialisieren.
      if (!microRosConnection.isInitialized()) {
        Serial.println("[State] WIFI_CONNECTED: Versuche, micro-ROS Knoten MicroRosConnection zu initialisieren...");
        
        // 1. Transport konfigurieren (muss nach WLAN-Verbindung geschehen)
        MicroRosConnection::configureTransport(AGENT_IP, AGENT_PORT);

        // 2. Agenten pingen bis einer Antwortet
        if (!microRosConnection.pingAgent(1000,10)) { 
          Serial.println("[State] WIFI_CONNECTED: Ping des Agenten schlägt fehl. Es wird weiterversucht zu verbinden.");
          if (!microRosConnection.pingAgent(1000,10) && agent_con_attempts < 10) {
            agent_con_attempts++; 
          } else {
            agent_con_attempts = 0; 
            currentState = WIFI_DISCONNECTED;
            wifiManager.disconnect();
            Serial.println("  -> mehr als 10 Versuche. Wechsel in WIFI_DISCONNECTED");
            break;
          }
        }
       
        // 3. Knoten initialisieren (dies versucht, sich mit dem Agenten zu verbinden)
        if (microRosConnection.init()) {
          Serial.println("  -> micro-ROS Kommunikation erfolgreich initialisiert.");
        } else {
          agent_con_attempts++;
          if (agent_con_attempts > 10) {
            agent_con_attempts = 0; 
            bool reset_next = true;
            currentState = WIFI_DISCONNECTED;
            wifiManager.disconnect();
            Serial.println("  -> mehr als 10 Versuche. Wechsel in WIFI_DISCONNECTED");
            break;
          }
          Serial.println("  -> FEHLER: Kommunikation-Initialisierung fehlgeschlagen. Versuche in 2s erneut...");
          // deinit() wird nicht benötigt, da init() fehlgeschlagen ist und _is_initialized false ist
          delay(2000);
          // Wir bleiben in diesem Zustand und versuchen es im nächsten Durchlauf erneut.
          break;
        }
      }

      // Wenn wir im verbundenen Zustand sind, aber noch keinen RemoteCtrlSubscriber Knoten haben,
      // versuchen wir, einen zu erstellen und zu initialisieren.
      if (remoteCtrlSubscriberPtr == nullptr) {
        Serial.println("[State] WIFI_CONNECTED: Versuche, micro-ROS Knoten RemoteCtrlSubscriber zu initialisieren...");
        
        // 1. Knotenobjekt erstellen
        remoteCtrlSubscriberPtr = new RemoteCtrlSubscriber(handleMotorCommand, handleServoCommand);
       
        // 2. Knoten initialisieren (dies versucht, sich mit dem Agenten zu verbinden)
        if (remoteCtrlSubscriberPtr->init(&microRosConnection)) {
          Serial.println("  -> RemoteCrtl erfolgreich initialisiert. Warte auf ersten Verbindungsnachweis.");
          while (!microRosConnection.isConnectionAlive(5000)) {
            microRosConnection.spinSome();
          }
          Serial.println("[State] WIFI_CONNECTED: Wechsel in Zustand NORMAL_OPERATION");
          currentState = NORMAL_OPERATION;
          agent_con_attempts = 0;
        } else {
          Serial.println("  -> FEHLER: RemoteCrtl-Initialisierung fehlgeschlagen. Versuche in 2s erneut...");
          microRosConnection.deinit(); // Auch die Connection zurücksetzen, um sauber neu zu starten
          delay(2000);
        }
      }
      
      break;
    }
    
    case NORMAL_OPERATION: {

      // Überprüft ob microRos Agentenverbindung noch in Orndung
      if (!microRosConnection.isConnectionAlive(5000)) {
        Serial.println("[State] NORMAL_OPERATION -> Agentenverbindung verloren! Wechsle zu WIFI_DISCONNECTED");
        currentState = WIFI_DISCONNECTED;
        wifiManager.disconnect();

        break; // Verlasse diesen Zustand sofort
        }

      //verarbeite ROS-Nachrichten.
      microRosConnection.spinSome();

      break;
    }
  }

  // --- Periodische Aufgaben, die immer ausgeführt werden ---

  // 1. Drehzahlmessung durchführen.
  // Diese Funktion sollte so oft wie möglich aufgerufen werden, um die internen Zähler
  // der Sensoren zu verarbeiten und die RPM zu berechnen.
  sensor_left.measureRPM();
  sensor_right.measureRPM();

  // 2. Drehzahlwerte alle 200ms über die serielle Schnittstelle ausgeben.
  unsigned long current_time = millis();
  if (current_time - last_rpm_update_time >= RPM_UPDATE_INTERVAL_MS) {
    last_rpm_update_time = current_time;

    //char buffer[100];
    //snprintf(buffer, sizeof(buffer), "RPM Left: %.2f, RPM Right: %.2f", sensor_left.getRPM(), sensor_right.getRPM());
    //Serial.println(buffer);
  }
}
