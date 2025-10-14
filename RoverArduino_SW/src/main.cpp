#include <Arduino.h>
#include "saf/credentials.h" // Diese Datei enthält WIFI_SSID und WIFI_PASSWORD

// --- Eigene Klassen für eine saubere Architektur ---
#include "LAN_connection/WiFiManager.h"
#include "motor_interface/MotorActuationDC_L298PWM.h"
#include "srv_interface/ServoActuationPWM.h"
#include "microROS_agent/MicroRosNode.h"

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
const PinName MOTOR_LEFT_PIN_PWM =  PH_15;// Platzhalter für ENA
const PinName MOTOR_LEFT_PIN_DIR1 = PI_3;// Platzhalter für IN1
const PinName MOTOR_LEFT_PIN_DIR2 = PI_2 ; // Platzhalter für IN2

const PinName MOTOR_RIGHT_PIN_PWM  = PK_1;  // Platzhalter für ENB
const PinName MOTOR_RIGHT_PIN_DIR1 = PA_9; // Platzhalter für IN3
const PinName MOTOR_RIGHT_PIN_DIR2  = PA_10; // Platzhalter für IN4

const int SERVO_PIN = D2;  // Platzhalter

MotorActuationDC_L298PWM motor_left(MOTOR_LEFT_PIN_PWM, MOTOR_LEFT_PIN_DIR1, MOTOR_LEFT_PIN_DIR2);
MotorActuationDC_L298PWM motor_right(MOTOR_RIGHT_PIN_PWM, MOTOR_RIGHT_PIN_DIR1, MOTOR_RIGHT_PIN_DIR2);
ServoActuationPWM servo(SERVO_PIN, 90.0f); // Startet in Mittelstellung (90 Grad)


// --- Vereinfachte Zustandsmaschine ---
enum RoverState {
  WIFI_DISCONNECTED,
  WIFI_CONNECTED
};
RoverState currentState = WIFI_DISCONNECTED;

// Deklaration der Callback-Funktionen, die an den MicroRosNode übergeben werden.
void handleMotorCommand(float speed);
void handleServoCommand(float angle);

// Deklaration eines Zeigers für die dynamische Erstellung des micro-ROS Knotens.
// Dies ermöglicht ein sauberes Erstellen und Zerstören (und damit Wiederverbinden).
MicroRosNode* microRosNodePtr = nullptr;

/**
 * @brief Callback, der vom MicroRosNode aufgerufen wird, um den Motor zu steuern.
 */
void handleMotorCommand(float speed) {
  Serial.print("Motor-Befehl empfangen: Geschwindigkeit = ");
  Serial.println(speed);
  motor_left.setMotorActuation(speed*0.4);
  motor_right.setMotorActuation(speed*0.4);
}

/**
 * @brief Callback, der vom MicroRosNode aufgerufen wird, um das Servo zu steuern.
 */
void handleServoCommand(float angle) {
  Serial.print("Servo-Befehl empfangen: Winkel = ");
  Serial.println(-angle);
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

      // Stelle sicher, dass der micro-ROS Knoten zerstört ist, bevor neu verbunden wird.
      if (microRosNodePtr != nullptr) {
        Serial.println("  -> Zerstöre alten micro-ROS Knoten...");
        delete microRosNodePtr;
        microRosNodePtr = nullptr;
      }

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

      // Wenn wir im verbundenen Zustand sind, aber noch keinen Knoten haben,
      // versuchen wir, einen zu erstellen und zu initialisieren.
      if (microRosNodePtr == nullptr) {
        Serial.println("[State] WIFI_CONNECTED: Versuche, micro-ROS Knoten zu initialisieren...");
        
        // 2. Knotenobjekt erstellen
        microRosNodePtr = new MicroRosNode(handleMotorCommand, handleServoCommand);
        // 1. Transport konfigurieren (muss nach WLAN-Verbindung geschehen)
        microRosNodePtr->configureTransport(AGENT_IP, AGENT_PORT);

        
        // 3. Knoten initialisieren (dies versucht, sich mit dem Agenten zu verbinden)
        if (microRosNodePtr->init()) {
          Serial.println("  -> micro-ROS Knoten erfolgreich initialisiert. Rover ist betriebsbereit.");
        } else {
          Serial.println("  -> FEHLER: Knoten-Initialisierung fehlgeschlagen. Versuche in 2s erneut...");
          delete microRosNodePtr;
          microRosNodePtr = nullptr;
          delay(2000);
        }
      }
      
      // Wenn der Knoten existiert und initialisiert ist, verarbeite ROS-Nachrichten.
      if (microRosNodePtr != nullptr) {
        microRosNodePtr->spinSome();
      }

      break;
    }
  }
}
