#ifndef MICRO_ROS_NODE_H
#define MICRO_ROS_NODE_H

#include <micro_ros_platformio.h>
#include <rcl/rcl.h>
#include <rclc/rclc.h>
#include <rclc/executor.h>

#include <functional>

// Standard-Nachricht, die zwei float32-Werte aufnehmen kann.
#include <geometry_msgs/msg/point32.h>

/**
 * @class MicroRosNode
 * @brief Kapselt die Funktionalität eines micro-ROS-Knotens für den Rover.
 *
 * Diese Klasse initialisiert einen micro-ROS-Knoten, richtet einen Subscriber
 * für Steuerbefehle ein und leitet die empfangenen Daten über Callbacks weiter.
 */
class MicroRosNode {
public:
    /**
     * @brief Konstruktor.
     * @param motor_cb Callback-Funktion, die bei Empfang eines neuen Motorwerts aufgerufen wird.
     * @param servo_cb Callback-Funktion, die bei Empfang eines neuen Servowerts aufgerufen wird.
     */
    MicroRosNode(std::function<void(float)> motor_cb, std::function<void(float)> servo_cb);

    /**
     * @brief Destruktor. Gibt alle von micro-ROS belegten Ressourcen frei.
     */
    ~MicroRosNode();

    /**
     * @brief Initialisiert den micro-ROS-Knoten und den Subscriber.
     * WICHTIG: Die Transport-Schicht (WiFi/Ethernet) muss vorher global
     * mit set_microros_wifi_transports() oder set_microros_ethernet_transports()
     * konfiguriert worden sein.
     * @return true bei Erfolg, false bei Misserfolg.
     */
    bool init();

    /**
     * @brief Verarbeitet anstehende ROS-Events. Muss in der Hauptschleife (loop) aufgerufen werden.
     * @return rcl_ret_t Der Status der Operation. RCL_RET_OK bei Erfolg, andernfalls ein Fehlercode.
     */
    rcl_ret_t spinSome();

    /**
     * @brief Führt einen aktiven Ping zum micro-ROS Agenten durch, um die Verbindung zu prüfen.
     * Dies ist nützlich, um einen stillen Verbindungsabbruch zu erkennen.
     * @param timeout_ms Die maximale Zeit, die auf eine Antwort gewartet wird.
     * @return true, wenn der Agent geantwortet hat, sonst false.
     */
    bool pingAgent(int timeout_ms = 200);

    /**
     * @brief Konfiguriert die micro-ROS Transport-Schicht für WiFi.
     * Diese statische Methode muss vor init() aufgerufen werden.
     * @param agent_ip Die IP-Adresse des micro-ROS Agenten.
     * @param agent_port Der Port des micro-ROS Agenten.
     */
    static void configureTransport(const char* agent_ip, int agent_port);

    /**
     * @brief Setzt einen kombinierten Callback für Motor- und Servowerte.
     * @param combined_cb Callback, der mit (motor_speed, servo_angle) aufgerufen wird.
     */
    void setCallbacks(std::function<void(float, float)> combined_cb);

private:
    // Callback-Funktion, die direkt von micro-ROS aufgerufen wird.
    void subscriptionCallbackImpl(const void* msgin);

    // Statischer Wrapper, der als C-Callback für den Executor dient.
    static void subscriptionCallback(const void* msgin, void* context);


    // Member-Variablen für die Callbacks
    std::function<void(float)> _motor_callback;
    std::function<void(float)> _servo_callback;
    std::function<void(float, float)> _combined_callback;

    // micro-ROS Objekte
    rcl_allocator_t _allocator;
    rclc_support_t _support;
    rcl_node_t _node;
    rclc_executor_t _executor;
    rcl_subscription_t _subscriber;
    geometry_msgs__msg__Point32 _incoming_msg; // Speicher für die eingehende Nachricht
};

#endif // MICRO_ROS_NODE_H