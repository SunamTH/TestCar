#ifndef REMOTE_CTRL_SUBSCRIBER_H
#define REMOTE_CTRL_SUBSCRIBER_H

#include "microROS_agent/MicroRosConnection.h" // Benötigt für die zentralen Objekte
#include <functional>
#include <geometry_msgs/msg/point32.h>

/**
 * @class RemoteCtrlSubscriber
 * @brief Kapselt den Subscriber für die Fernsteuerung des Rovers.
 *
 * Diese Klasse ist dafür verantwortlich, sich bei einem bestehenden micro-ROS-Knoten
 * für Steuerbefehle zu registrieren und diese über Callbacks an die Motor-/Servosteuerung
 * weiterzuleiten.
 */
class RemoteCtrlSubscriber {
public:
    /**
     * @brief Konstruktor.
     * @param motor_cb Callback für Motorbefehle.
     * @param servo_cb Callback für Servobefehle.
     */
    RemoteCtrlSubscriber(std::function<void(float)> motor_cb, std::function<void(float)> servo_cb);

    /**
     * @brief Destruktor. Gibt die Subscriber-Ressourcen frei.
     */
    ~RemoteCtrlSubscriber();

    /**
     * @brief Initialisiert den Subscriber und fügt ihn zum Executor hinzu.
     * @param connection Ein Zeiger auf die bestehende MicroRosConnection-Instanz.
     * @return true bei Erfolg, false bei Misserfolg.
     */
    bool init(MicroRosConnection* connection);

private:
    // Callback-Implementierung
    void subscriptionCallbackImpl(const void* msgin);

    // Statischer Wrapper für den C-Callback
    static void subscriptionCallback(const void* msgin, void* context);

    // Callbacks für die Anwendungslogik
    std::function<void(float)> _motor_callback;
    std::function<void(float)> _servo_callback;

    // micro-ROS Objekte
    rcl_subscription_t _subscriber;
    geometry_msgs__msg__Point32 _incoming_msg;
    rcl_node_t* _node_ptr; // Zeiger auf den Knoten aus der Connection-Klasse
};

#endif // REMOTE_CTRL_SUBSCRIBER_H