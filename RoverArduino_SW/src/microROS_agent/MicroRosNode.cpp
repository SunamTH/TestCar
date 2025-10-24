#include "microROS_agent/MicroRosNode.h"


MicroRosNode::MicroRosNode(std::function<void(float)> motor_cb, std::function<void(float)> servo_cb)
    : _motor_callback(motor_cb), _servo_callback(servo_cb) 
{
    // Die Initialisierung der micro-ROS-Objekte erfolgt in der init()-Methode.
}

MicroRosNode::~MicroRosNode() {
    Serial.println("  [MicroRosNode] Destruktor aufgerufen. Räume Ressourcen auf...");

    // Die rclc_support_t muss initialisiert sein, bevor wir versuchen aufzuräumen.
    // Wenn init() fehlgeschlagen ist, sind die Handles eventuell nicht gültig.
    // Ein einfacher Check auf den Node-Handle kann Abstürze verhindern.
    if (rcl_node_is_valid(&_node)) {
        // Ressourcen in umgekehrter Reihenfolge der Initialisierung freigeben.
        rclc_executor_fini(&_executor);
        rcl_subscription_fini(&_subscriber, &_node);
        rcl_node_fini(&_node);
        rclc_support_fini(&_support);
        Serial.println("  [MicroRosNode] Ressourcen erfolgreich freigegeben.");
    } else {
        Serial.println("  [MicroRosNode] Knoten war nicht gültig, Aufräumen übersprungen.");
    }
}

bool MicroRosNode::init() {
    // Initialisiere den Speicher-Allocator
    _allocator = rcl_get_default_allocator();
    Serial.println("  [MicroRosNode] Allocator initialisiert.");

    // --- WICHTIG: ROS Domain ID setzen ---
    // Initialisiere die Init-Optionen, um die ROS_DOMAIN_ID zu setzen.
    // Der Agent läuft mit ID 17, also muss der Client das auch tun.
    // Standard ist 0, was zu keiner Kommunikation führen würde.
    rcl_init_options_t init_options = rcl_get_zero_initialized_init_options();
    if (rcl_init_options_init(&init_options, _allocator) != RCL_RET_OK) {
        Serial.println("  [MicroRosNode] FEHLER bei rcl_init_options_init.");
        return false;
    }
    if (rcl_init_options_set_domain_id(&init_options, 17) != RCL_RET_OK) {
        Serial.println("  [MicroRosNode] FEHLER bei rcl_init_options_set_domain_id.");
        rcl_init_options_fini(&init_options); // Aufräumen vor dem Verlassen
        return false;
    }

    // --- Robuste Initialisierung mit Wiederholungsversuchen ---
    // rclc_support_init_with_options versucht, eine Verbindung zum Agenten herzustellen.
    // Dies kann fehlschlagen, wenn das Netzwerk noch nicht ganz bereit ist.
    // Wir versuchen es daher mehrmals, bevor wir aufgeben.
    const int max_retries = 5;
    const int retry_delay_ms = 500;
    rcl_ret_t ret = RCL_RET_ERROR;

    // Puffer für formatierte Log-Nachrichten, da Serial.printf nicht verfügbar ist.
    char log_buffer[128];

    for (int i = 0; i < max_retries; ++i) {
        ret = rclc_support_init_with_options(&_support, 0, NULL, &init_options, &_allocator);
        if (ret == RCL_RET_OK) {
            break; // Erfolg!
        }
        snprintf(log_buffer, sizeof(log_buffer), "  [MicroRosNode] Versuch %d/%d fehlgeschlagen. Wiederhole in %dms...", i + 1, max_retries, retry_delay_ms);
        Serial.println(log_buffer);
        delay(retry_delay_ms);
    }

    // Init-Optionen aufräumen und Rückgabewert prüfen.
    if (rcl_init_options_fini(&init_options) != RCL_RET_OK) {
        Serial.println("  [MicroRosNode] WARNUNG: Fehler bei rcl_init_options_fini.");
    }

    if (ret != RCL_RET_OK) {
        Serial.println("  [MicroRosNode] FEHLER: Konnte nach mehreren Versuchen keine Verbindung zum Agenten herstellen.");
        return false;
    }

    Serial.println("  [MicroRosNode] Support initialisiert.");

    // Erstelle den Knoten "portenta_node"
    if (rclc_node_init_default(&_node, "portenta_node", "", &_support) != RCL_RET_OK) {
        Serial.println("  [MicroRosNode] FEHLER bei rclc_node_init_default.");
        return false;
    }
    Serial.println("  [MicroRosNode] Knoten erstellt.");

    // Erstelle den Subscriber für das Topic "rover_remote_com"
    // Wir verwenden "Best Effort" QoS, da bei Steuerbefehlen über WLAN die Latenz wichtiger ist
    // als die garantierte Zustellung jeder einzelnen (schnell veraltenden) Nachricht.
    if (rclc_subscription_init_best_effort(
            &_subscriber,
            &_node,
            ROSIDL_GET_MSG_TYPE_SUPPORT(geometry_msgs, msg, Point32),
            "rover_remote_com") != RCL_RET_OK) {
        Serial.println("  [MicroRosNode] FEHLER bei rclc_subscription_init_best_effort.");
        return false;
    }
    Serial.println("  [MicroRosNode] Subscriber erstellt.");

    // Initialisiere den Executor mit einem Subscriber
    if (rclc_executor_init(&_executor, &_support.context, 1, &_allocator) != RCL_RET_OK) {
        Serial.println("  [MicroRosNode] FEHLER bei rclc_executor_init.");
        return false;
    }
    Serial.println("  [MicroRosNode] Executor initialisiert.");

    // Füge den Subscriber zum Executor hinzu. Der letzte Parameter ist der Kontext (this-Zeiger),
    // der in der Callback-Funktion übergeben wird.
    if (rclc_executor_add_subscription_with_context(
            &_executor,
            &_subscriber,
            &_incoming_msg,
            MicroRosNode::subscriptionCallback, // Übergabe des statischen Wrappers
            this,
            ON_NEW_DATA) != RCL_RET_OK) {
        Serial.println("  [MicroRosNode] FEHLER bei rclc_executor_add_subscription_with_context.");
        return false;
    }
    Serial.println("  [MicroRosNode] Subscriber zum Executor hinzugefügt.");

    return true;
}

rcl_ret_t MicroRosNode::spinSome() {
    // Verarbeite anstehende Events. Ein kleiner Timeout (10ms) ist effizient,
    // da der Prozessor nicht ständig pollt, sondern kurz wartet.
    // Der Rückgabewert signalisiert den Verbindungsstatus.
    return rclc_executor_spin_some(&_executor, RCL_MS_TO_NS(10));
}

bool MicroRosNode::pingAgent(int timeout_ms) {
    // rmw_uros_ping_agent ist die offizielle Funktion, um die Verbindung aktiv zu testen.
    // Sie sendet einen Ping und wartet auf eine Antwort.
    // Das zweite Argument ist die Anzahl der Versuche.
    return rmw_uros_ping_agent(timeout_ms, 1) == RCL_RET_OK;
}

void MicroRosNode::subscriptionCallback(const void* msgin, void* context) {
    // Den Kontext zurück zum Klassenobjekt casten und die eigentliche Implementierung aufrufen.
    MicroRosNode* self = static_cast<MicroRosNode*>(context);
    self->subscriptionCallbackImpl(msgin);
}

void MicroRosNode::subscriptionCallbackImpl(const void* msgin) {
    const auto* msg = static_cast<const geometry_msgs__msg__Point32*>(msgin);

    // Rufe die registrierten Callback-Funktionen mit den neuen Werten auf
    // msg.x wird für die Motor-Geschwindigkeit und msg.y für den Lenkwinkel verwendet.
    _motor_callback(msg->x);
    _servo_callback(msg->y);
}

void MicroRosNode::configureTransport(const char* agent_ip, int agent_port) {
    Serial.println("  [MicroRosNode] Konfiguriere Transport-Schicht...");

    // Erstelle eine Locator-Struktur mit der IP und dem Port des Agenten.
    // Diese muss 'static' sein, da micro-ROS intern nur einen Zeiger darauf speichert.
    static struct micro_ros_agent_locator locator;
    locator.address.fromString(agent_ip);
    locator.port = agent_port;

    // Registriere die benutzerdefinierten Transportfunktionen bei micro-ROS.
    // Die eigentlichen Funktionen (platformio_transport_open etc.) sind bereits
    // Teil der micro_ros_platformio Bibliothek für den WiFi-Transport.
    rmw_uros_set_custom_transport(false, (void*)&locator, platformio_transport_open, platformio_transport_close, platformio_transport_write, platformio_transport_read);
    Serial.println("  [MicroRosNode] Transport konfiguriert.");
}
