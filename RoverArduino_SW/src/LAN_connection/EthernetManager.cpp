#include "LAN_connection/EthernetManager.h"

/**
 * @brief Konstruktor-Implementierung.
 */
EthernetManager::EthernetManager(byte mac_address[6])
    : _mac_address(mac_address), _connection_active(false) {
}

/**
 * @brief Blockierender Verbindungsversuch mit Timeout.
 */
bool EthernetManager::connect(unsigned long timeout_ms) {
    Serial.println("Versuche, eine Ethernet-Verbindung via DHCP herzustellen...");
    
    // Ethernet.begin() gibt 0 bei Fehler (z.B. kein Kabel) und 1 bei Erfolg (IP bezogen) zurück.
    if (Ethernet.begin(_mac_address, timeout_ms) == 0) {
        Serial.println("Verbindungsaufbau fehlgeschlagen. Prüfe Kabel und DHCP-Server.");
        _connection_active = false;
        return false;
    }

    Serial.println("Verbindung erfolgreich hergestellt!");
    Serial.print("IP-Adresse: ");
    Serial.println(Ethernet.localIP());
    _connection_active = true;
    return true;
}

/**
 * @brief Nicht-blockierender Verbindungsstart.
 */
void EthernetManager::beginConnect() {
    if (isConnected()) {
        return; // Bereits verbunden
    }
    Serial.println("Starte nicht-blockierenden Ethernet-Verbindungsversuch...");
    Ethernet.begin(_mac_address);
    // Der Status wird in update() geprüft
}

/**
 * @brief Überwacht und verwaltet die Verbindung.
 */
void EthernetManager::update() {
    // Ethernet.maintain() hält die DHCP-Lease aktuell.
    // Gibt zurück: 1 (nichts zu tun), 2 (erneuert), 3 (neu gebunden), 4 (Fehler)
    switch (Ethernet.maintain()) {
        case 1: // Nothing to do
        case 2: // Renewed
        case 3: // Rebound
            if (!_connection_active && Ethernet.localIP() != IPAddress(0,0,0,0)) {
                _connection_active = true;
                Serial.println("Ethernet-Verbindung ist jetzt aktiv.");
                Serial.print("IP-Adresse: ");
                Serial.println(Ethernet.localIP());
            }
            break;
        case 4: // Error
            if (_connection_active) {
                _connection_active = false;
                Serial.println("WARNUNG: Ethernet-Verbindung verloren (DHCP-Fehler)!");
            }
            break;
    }
}

bool EthernetManager::isConnected() const {
    // Eine Verbindung gilt als aktiv, wenn eine gültige IP-Adresse ungleich 0.0.0.0 vorhanden ist.
    return _connection_active && (Ethernet.localIP() != IPAddress(0,0,0,0));
}

bool EthernetManager::isLinkUp() const {
    // Prüft den physischen Link-Status des Ethernet-Controllers.
    return Ethernet.linkStatus() == LinkON;
}
