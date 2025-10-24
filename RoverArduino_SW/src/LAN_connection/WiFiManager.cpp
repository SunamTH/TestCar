#include "LAN_connection/WiFiManager.h"

/**
 * @brief Konstruktor-Implementierung
 */
WiFiManager::WiFiManager(const char* ssid, const char* password)
    : _ssid(ssid), _password(password), _connection_active(false) {
}

/**
 * @brief Blockierender Verbindungsversuch mit Timeout.
 */
bool WiFiManager::connect(unsigned long timeout_ms) {
    if (WiFi.status() == WL_CONNECTED) {
        return true;
    }

    Serial.print("Verbinde mit WLAN: ");
    Serial.println(_ssid);

    WiFi.begin(_ssid, _password);

    unsigned long start_time = millis();
    while (WiFi.status() != WL_CONNECTED) {
        if (millis() - start_time > timeout_ms) {
            Serial.println("\nVerbindungsaufbau fehlgeschlagen (Timeout).");
            _connection_active = false;
            WiFi.disconnect(); // Beendet den Versuch
            return false;
        }
        Serial.print(".");
        delay(500);
    }

    Serial.println("\nVerbindung erfolgreich hergestellt!");
    Serial.print("IP-Adresse: ");
    Serial.println(WiFi.localIP());
    _connection_active = true;
    return true;
}

/**
 * @brief Nicht-blockierender Verbindungsstart.
 */
void WiFiManager::beginConnect() {
    if (WiFi.status() == WL_CONNECTED) {
        return; // Bereits verbunden
    }
    Serial.println("Starte nicht-blockierenden Verbindungsversuch...");
    WiFi.begin(_ssid, _password);
    // Der Status wird in update() geprüft
}

/**
 * @brief Trennt die bestehende WLAN-Verbindung.
 */
void WiFiManager::disconnect() {
    if (_connection_active) {
        Serial.println("[WiFiManager] Trenne WLAN-Verbindung...");
        // Der Parameter 'true' sorgt dafür, dass das WiFi-Modul auch abgeschaltet wird.
        WiFi.disconnect(); 
        _connection_active = false;
        Serial.println("  [WiFiManager] WLAN-Verbindung wurde getrennt.");
    }
}

/**
 * @brief Überwacht und verwaltet die Verbindung.
 */
void WiFiManager::update() {
    // Prüft, ob der aktuelle Status "verbunden" ist
    if (WiFi.status() == WL_CONNECTED) {
        if (!_connection_active) {
            // Die Verbindung wurde gerade (wieder)hergestellt
            _connection_active = true;
            Serial.println("WLAN-Verbindung ist jetzt aktiv.");
            Serial.print("IP-Adresse: ");
            Serial.println(WiFi.localIP());
        }
    } else {
        if (_connection_active) {
            // Die Verbindung wurde gerade verloren
            _connection_active = false;
            Serial.println("WARNUNG: WLAN-Verbindung verloren!");
        }
        // Hier könnte man eine automatische Wiederverbindung starten, z.B.:
        // static unsigned long last_reconnect_attempt = 0;
        // if (millis() - last_reconnect_attempt > 30000) { // Versuche alle 30s
        //     last_reconnect_attempt = millis();
        //     beginConnect();
        // }
    }
}

/**
 * @brief Prüft die Verfügbarkeit des Netzwerks durch einen Scan.
 */
bool WiFiManager::isNetworkAvailable() {
    Serial.println("Suche nach verfügbaren Netzwerken...");
    int n = WiFi.scanNetworks();
    Serial.print(n);
    Serial.println(" Netzwerke gefunden.");

    for (int i = 0; i < n; ++i) {
        if (strcmp(_ssid, WiFi.SSID(i)) == 0) {
            Serial.print("Netzwerk '");
            Serial.print(_ssid);
            Serial.println("' ist verfügbar.");
            return true;
        }
    }
    Serial.print("Netzwerk '");
    Serial.print(_ssid);
    Serial.println("' nicht gefunden.");
    return false;
}

bool WiFiManager::isConnected() const {
    return _connection_active;
}

long WiFiManager::getSignalStrength() const {
    if (_connection_active) {
        return WiFi.RSSI();
    }
    return 0; // Oder ein anderer Indikator für "nicht verbunden"
}
