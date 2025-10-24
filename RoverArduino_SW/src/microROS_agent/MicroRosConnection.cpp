#include "microROS_agent/MicroRosConnection.h"

// Initialisiere den statischen Instanz-Zeiger.
MicroRosConnection* MicroRosConnection::_instance = nullptr;

MicroRosConnection::MicroRosConnection() : _last_watchdog_msg_time(0), _is_initialized(false) {
    // Setze den statischen Zeiger auf diese Instanz.
    _instance = this;
}

MicroRosConnection::~MicroRosConnection() {
    // Der Destruktor stellt sicher, dass beim Verlassen des Scopes aufgeräumt wird.
    deinit();
}

void MicroRosConnection::deinit() {
    Serial.println("[MicroRosConnection] deinit() aufgerufen. Räume Ressourcen auf...");
    // Wir prüfen, ob init() erfolgreich war, anstatt rcl_node_is_valid.
    // Das stellt sicher, dass wir auch dann aufräumen, wenn die Verbindung bereits unterbrochen ist.
    if (_is_initialized) {
        rcl_publisher_fini(&_watchdog_publisher, &_node);
        rcl_subscription_fini(&_watchdog_subscriber, &_node);
        rcl_timer_fini(&_watchdog_timer);
        rclc_executor_fini(&_executor);
        rcl_node_fini(&_node);
        rclc_support_fini(&_support);
        _is_initialized = false; // Wichtig: Zustand zurücksetzen!
        Serial.println("  [MicroRosConnection] Ressourcen erfolgreich freigegeben.");
    } else {
        Serial.println("  [MicroRosConnection] War nicht initialisiert, Aufräumen übersprungen.");
    }
}

bool MicroRosConnection::init() {
    Serial.println("[MicroRosConnection] Initialisiere Verbindung...");
    _allocator = rcl_get_default_allocator();
    Serial.println("  [MicroRosConnection] Allocator initialisiert.");

    // Init-Optionen mit ROS_DOMAIN_ID setzen
    rcl_init_options_t init_options = rcl_get_zero_initialized_init_options();
    rcl_init_options_init(&init_options, _allocator);
    rcl_init_options_set_domain_id(&init_options, ROS_DOMAIN_ID);
    Serial.println("  [MicroRosConnection] Init-Optionen gesetzt.");

    // Support-Struktur initialisieren (Verbindung zum Agenten)
    Serial.println("  [MicroRosConnection] Versuche, Verbindung zum Agenten herzustellen...");
    if (rclc_support_init_with_options(&_support, 0, NULL, &init_options, &_allocator) != RCL_RET_OK) {
        rcl_init_options_fini(&init_options); // Wichtig: Ressourcen freigeben, auch bei Fehler
        Serial.println("  [MicroRosConnection] FEHLER: Verbindung zum Agenten fehlgeschlagen.");
        return false;
    }
    Serial.println("  [MicroRosConnection] Verbindung zum Agenten erfolgreich (Support initialisiert).");
    rcl_init_options_fini(&init_options); // Ressourcen freigeben, wenn erfolgreich

    // Knoten erstellen
    if (rclc_node_init_default(&_node, "portenta_connection_node", "", &_support) != RCL_RET_OK) {
        Serial.println("  [MicroRosConnection] FEHLER: Knoten konnte nicht erstellt werden.");
        return false;
    }
    Serial.println("  [MicroRosConnection] Knoten 'portenta_connection_node' erstellt.");

    // Watchdog Publisher erstellen (Client -> Agent)
    if (rclc_publisher_init_default(
            &_watchdog_publisher,
            &_node,
            ROSIDL_GET_MSG_TYPE_SUPPORT(std_msgs, msg, Float64),
            "ConnCLAG") != RCL_RET_OK) {
        Serial.println("  [MicroRosConnection] FEHLER: Watchdog-Publisher konnte nicht erstellt werden.");
        return false;
    }
    Serial.println("  [MicroRosConnection] Watchdog-Publisher für 'ConnCLAG' erstellt.");

    // Watchdog Subscriber erstellen (Agent -> Client)
    if (rclc_subscription_init_default(
            &_watchdog_subscriber,
            &_node,
            ROSIDL_GET_MSG_TYPE_SUPPORT(std_msgs, msg, Float64),
            "ConnAGCL") != RCL_RET_OK) {
        Serial.println("  [MicroRosConnection] FEHLER: Watchdog-Subscriber konnte nicht erstellt werden.");
        return false;
    }
    Serial.println("  [MicroRosConnection] Watchdog-Subscriber für 'ConnAGCL' erstellt.");

    // Watchdog Timer erstellen, der alle 2 Sekunden den Heartbeat sendet
    if (rclc_timer_init_default(
            &_watchdog_timer,
            &_support,
            RCL_MS_TO_NS(2000),
            MicroRosConnection::staticWatchdogTimerCallback) != RCL_RET_OK) {
        Serial.println("  [MicroRosConnection] FEHLER: Watchdog-Timer konnte nicht erstellt werden.");
        return false;
    }
    Serial.println("  [MicroRosConnection] Watchdog-Timer mit 2000ms Intervall erstellt.");

    // Executor initialisieren. Wir brauchen Platz für den Watchdog-Subscriber und den Timer.
    // Wir reservieren mehr Platz (z.B. 5 Handles), damit andere Klassen ihre Subscriber hinzufügen können.
    const int num_handles = 5;
    if (rclc_executor_init(&_executor, &_support.context, num_handles, &_allocator) != RCL_RET_OK) {
        Serial.println("  [MicroRosConnection] FEHLER: Executor konnte nicht initialisiert werden.");
        return false;
    }
    Serial.println("  [MicroRosConnection] Executor initialisiert.");

    // Watchdog Subscriber zum Executor hinzufügen
    if (rclc_executor_add_subscription_with_context(
            &_executor,
            &_watchdog_subscriber,
            &_watchdog_sub_msg,
            MicroRosConnection::staticWatchdogSubCallback,
            this,
            ON_NEW_DATA) != RCL_RET_OK) {
        Serial.println("  [MicroRosConnection] FEHLER: Watchdog-Subscriber konnte nicht zum Executor hinzugefügt werden.");
        return false;
    }
    Serial.println("  [MicroRosConnection] Watchdog-Subscriber zum Executor hinzugefügt.");

    // Watchdog Timer zum Executor hinzufügen
    // Wir verwenden die ältere Funktion ohne Kontext, da die neuere nicht verfügbar ist.
    if (rclc_executor_add_timer(&_executor, &_watchdog_timer) != RCL_RET_OK) {
        Serial.println("  [MicroRosConnection] FEHLER: Watchdog-Timer konnte nicht zum Executor hinzugefügt werden.");
        return false;
    }
    Serial.println("  [MicroRosConnection] Watchdog-Timer zum Executor hinzugefügt.");

    _last_watchdog_msg_time = millis(); // Initialisiere den Watchdog-Timer
    _is_initialized = true; // Markiere die Initialisierung als erfolgreich.
    Serial.println("[MicroRosConnection] Initialisierung erfolgreich abgeschlossen.");
    return true;
}

void MicroRosConnection::spinSome() {
    rclc_executor_spin_some(&_executor, RCL_MS_TO_NS(10));
}

bool MicroRosConnection::pingAgent(int timeout_ms, uint8_t attempts) {
    return rmw_uros_ping_agent(timeout_ms, attempts) == RCL_RET_OK;
}

bool MicroRosConnection::isConnectionAlive(unsigned long timeout_ms) {
    return (millis() - _last_watchdog_msg_time) < timeout_ms;
}

void MicroRosConnection::configureTransport(const char* agent_ip, int agent_port) {
    char buffer[100];
    snprintf(buffer, sizeof(buffer), "[MicroRosConnection] Konfiguriere Transport für Agent auf %s:%d...", agent_ip, agent_port);
    Serial.println(buffer);

    static struct micro_ros_agent_locator locator;
    locator.address.fromString(agent_ip);
    locator.port = agent_port;

    rmw_uros_set_custom_transport(false, (void*)&locator, platformio_transport_open, platformio_transport_close, platformio_transport_write, platformio_transport_read);
    Serial.println("  [MicroRosConnection] Transport konfiguriert.");
}

// --- Private Callback-Implementierungen ---

void MicroRosConnection::watchdogTimerCallback(rcl_timer_t* timer, int64_t last_call_time) {
    (void)last_call_time;
    if (timer != NULL) {
        // Sende die aktuelle Uptime als Heartbeat-Nachricht
        _watchdog_pub_msg.data = millis() / 1000.0;
        rcl_publish(&_watchdog_publisher, &_watchdog_pub_msg, NULL);
    }
}

void MicroRosConnection::watchdogSubCallback(const void* msgin) {
    // Es ist egal, was in der Nachricht steht. Allein der Empfang
    // ist die Bestätigung, dass der Agent lebt.
    (void)msgin;
    _last_watchdog_msg_time = millis();
}

// --- Statische Wrapper für C-Callbacks ---

void MicroRosConnection::staticWatchdogTimerCallback(rcl_timer_t* timer, int64_t last_call_time) {
    // Greife über den statischen Zeiger auf die Instanzmethode zu.
    if (_instance) {
        _instance->watchdogTimerCallback(timer, last_call_time);
    }
}

void MicroRosConnection::staticWatchdogSubCallback(const void* msgin, void* context) {
    MicroRosConnection* self = static_cast<MicroRosConnection*>(context);
    self->watchdogSubCallback(msgin);
}