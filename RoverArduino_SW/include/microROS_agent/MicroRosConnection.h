#ifndef MICRO_ROS_CONNECTION_H
#define MICRO_ROS_CONNECTION_H

#include <micro_ros_platformio.h>
#include <rcl/rcl.h>
#include <rclc/rclc.h>
#include <rclc/executor.h>

#include <std_msgs/msg/float64.h>

/**
 * @class MicroRosConnection
 * @brief Verwaltet die grundlegende micro-ROS-Verbindung und einen Watchdog.
 *
 * Diese Klasse ist verantwortlich für:
 * 1. Die Konfiguration der Transportschicht (z.B. WiFi).
 * 2. Die Initialisierung der zentralen micro-ROS-Objekte (Support, Node, Executor).
 * 3. Die Aufrechterhaltung eines Watchdogs (Heartbeat) über einen Publisher und Subscriber,
 *    um die Lebendigkeit der Verbindung aktiv zu prüfen.
 * 4. Das Bereitstellen der zentralen ROS-Objekte für andere Klassen.
 */
class MicroRosConnection {
public:
    MicroRosConnection();
    ~MicroRosConnection();

    /**
     * @brief Initialisiert die micro-ROS-Verbindung und den Watchdog.
     * @return true bei Erfolg, false bei Misserfolg.
     */
    bool init();

    /**
     * @brief Gibt alle von micro-ROS belegten Ressourcen explizit frei.
     */
    void deinit();

    /**
     * @brief Verarbeitet anstehende ROS-Events für alle registrierten Handler.
     */
    void spinSome();

    /**
     * @brief Führt einen aktiven Ping zum Agenten durch.
     * @param timeout_ms Timeout pro Versuch.
     * @param attempts Anzahl der Versuche.
     * @return true, wenn der Agent antwortet, sonst false.
     */
    bool pingAgent(int timeout_ms = 200, uint8_t attempts = 3);

    /**
     * @brief Prüft, ob der Watchdog kürzlich eine Nachricht vom Agenten empfangen hat.
     * @param timeout_ms Das Zeitfenster in ms, in dem eine Nachricht erwartet wird.
     * @return true, wenn die Verbindung als aktiv gilt, sonst false.
     */
    bool isConnectionAlive(unsigned long timeout_ms = 5000);

    // --- Getter für zentrale Objekte ---
    rcl_node_t* getNode() { return &_node; }
    rclc_executor_t* getExecutor() { return &_executor; }
    rcl_allocator_t* getAllocator() { return &_allocator; }

    /**
     * @brief Prüft, ob die init() Methode erfolgreich durchlaufen wurde.
     * @return true, wenn initialisiert, sonst false.
     */
    bool isInitialized() const { return _is_initialized; }

    /**
     * @brief Konfiguriert die micro-ROS Transport-Schicht (statische Methode).
     * @param agent_ip IP-Adresse des Agenten.
     * @param agent_port Port des Agenten.
     */
    static void configureTransport(const char* agent_ip, int agent_port);

private:
    // Watchdog-Callbacks
    void watchdogTimerCallback(rcl_timer_t* timer, int64_t last_call_time);
    void watchdogSubCallback(const void* msgin);

    // Statische Wrapper für C-Callbacks
    static void staticWatchdogTimerCallback(rcl_timer_t* timer, int64_t last_call_time);
    static void staticWatchdogSubCallback(const void* msgin, void* context);

    // Zentrale micro-ROS Objekte
    rcl_allocator_t _allocator;
    rclc_support_t _support;
    rcl_node_t _node;
    rclc_executor_t _executor;

    // Watchdog-Objekte
    rcl_publisher_t _watchdog_publisher;
    rcl_subscription_t _watchdog_subscriber;
    rcl_timer_t _watchdog_timer;
    std_msgs__msg__Float64 _watchdog_pub_msg;
    std_msgs__msg__Float64 _watchdog_sub_msg;

    // Zustandsvariablen für den Watchdog
    volatile unsigned long _last_watchdog_msg_time;
    bool _is_initialized;

    // Statischer Zeiger auf die einzige Instanz, um C-Callbacks zu ermöglichen.
    static MicroRosConnection* _instance;
};

#endif // MICRO_ROS_CONNECTION_H