#include "microROS_agent/RemoteCtrlSubscriber.h"

RemoteCtrlSubscriber::RemoteCtrlSubscriber(std::function<void(float)> motor_cb, std::function<void(float)> servo_cb)
    : _motor_callback(motor_cb), _servo_callback(servo_cb), _node_ptr(nullptr) 
{
    Serial.println("[RemoteCtrlSubscriber] Konstruktor aufgerufen.");
}

RemoteCtrlSubscriber::~RemoteCtrlSubscriber() {
    Serial.println("[RemoteCtrlSubscriber] Destruktor aufgerufen. Räume Ressourcen auf...");
    if (_node_ptr != nullptr && rcl_node_is_valid(_node_ptr)) {
        rcl_subscription_fini(&_subscriber, _node_ptr);
        Serial.println("  [RemoteCtrlSubscriber] Subscriber-Ressourcen freigegeben.");
    } else {
        Serial.println("  [RemoteCtrlSubscriber] Knoten war nicht gültig oder nicht gesetzt, Aufräumen übersprungen.");
    }
}

bool RemoteCtrlSubscriber::init(MicroRosConnection* connection) {
    Serial.println("[RemoteCtrlSubscriber] Initialisiere Subscriber...");
    if (!connection) {
        Serial.println("  [RemoteCtrlSubscriber] FEHLER: MicroRosConnection-Objekt ist NULL.");
        return false;
    }

    // Hole die zentralen Objekte von der Connection-Klasse
    Serial.println("  [RemoteCtrlSubscriber] Hole Node und Executor von MicroRosConnection...");
    _node_ptr = connection->getNode();
    rclc_executor_t* executor = connection->getExecutor();

    if (!_node_ptr || !executor) {
        Serial.println("  [RemoteCtrlSubscriber] FEHLER: Node oder Executor von MicroRosConnection ist NULL.");
        return false;
    }
    Serial.println("  [RemoteCtrlSubscriber] Node und Executor erfolgreich erhalten.");

    // Erstelle den Subscriber für das Topic "rover_remote_com"
    Serial.println("  [RemoteCtrlSubscriber] Versuche, Subscriber für 'rover_remote_com' zu erstellen...");
    if (rclc_subscription_init_best_effort(
            &_subscriber,
            _node_ptr,
            ROSIDL_GET_MSG_TYPE_SUPPORT(geometry_msgs, msg, Point32),
            "rover_remote_com") != RCL_RET_OK) {
        return false;
    }
    Serial.println("  [RemoteCtrlSubscriber] Subscriber für 'rover_remote_com' erfolgreich erstellt.");

    // Füge den Subscriber zum Executor hinzu, der von der Connection-Klasse verwaltet wird.
    Serial.println("  [RemoteCtrlSubscriber] Füge Subscriber zum Executor hinzu...");
    if (rclc_executor_add_subscription_with_context(
            executor,
            &_subscriber,
            &_incoming_msg,
            RemoteCtrlSubscriber::subscriptionCallback,
            this,
            ON_NEW_DATA) != RCL_RET_OK) {
        Serial.println("  [RemoteCtrlSubscriber] FEHLER: Subscriber konnte nicht zum Executor hinzugefügt werden.");
        return false;
    }
    Serial.println("  [RemoteCtrlSubscriber] Subscriber erfolgreich zum Executor hinzugefügt.");
    Serial.println("[RemoteCtrlSubscriber] Initialisierung erfolgreich abgeschlossen.");

    return true;
}

void RemoteCtrlSubscriber::subscriptionCallback(const void* msgin, void* context) {
    RemoteCtrlSubscriber* self = static_cast<RemoteCtrlSubscriber*>(context);
    self->subscriptionCallbackImpl(msgin);
}

void RemoteCtrlSubscriber::subscriptionCallbackImpl(const void* msgin) {
    const auto* msg = static_cast<const geometry_msgs__msg__Point32*>(msgin);
    _motor_callback(msg->x);
    _servo_callback(msg->y);
}