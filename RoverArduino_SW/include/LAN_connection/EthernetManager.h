#ifndef ETHERNET_MANAGER_H
#define ETHERNET_MANAGER_H

#include <Ethernet.h>

/**
 * @class EthernetManager
 * @brief Verwaltet die kabelgebundene Ethernet-Verbindung für den Arduino Portenta.
 *
 * Diese Klasse kapselt die Logik zum Verbinden (via DHCP), Überwachen
 * und Verwalten einer Ethernet-Verbindung.
 */
class EthernetManager {
public:
    /**
     * @brief Konstruktor für den EthernetManager.
     * @param mac_address Ein 6-Byte-Array, das die MAC-Adresse des Geräts enthält.
     */
    explicit EthernetManager(byte mac_address[6]);

    /**
     * @brief Versucht, eine Verbindung herzustellen (blockierend mit Timeout).
     * Bezieht eine IP-Adresse via DHCP.
     * @param timeout_ms Die maximale Zeit in Millisekunden, die auf eine IP gewartet wird.
     * @return true, wenn eine IP-Adresse bezogen wurde, sonst false.
     */
    bool connect(unsigned long timeout_ms = 10000);

    /**
     * @brief Startet einen nicht-blockierenden Verbindungsversuch via DHCP.
     * Muss regelmäßig durch `update()` in der Hauptschleife verfolgt werden.
     */
    void beginConnect();

    /**
     * @brief Überwacht und verwaltet den Verbindungsstatus.
     * Muss regelmäßig in der `loop()`-Funktion aufgerufen werden.
     */
    void update();

    /**
     * @brief Gibt den aktuellen Verbindungsstatus zurück (d.h. ob eine IP-Adresse vorhanden ist).
     * @return true, wenn eine aktive Verbindung besteht.
     */
    bool isConnected() const;

    /**
     * @brief Prüft, ob eine physische Kabelverbindung besteht (Link-Status).
     * @return true, wenn der Link-Status "UP" ist, sonst false.
     */
    bool isLinkUp() const;

private:
    byte* _mac_address;
    bool _connection_active;
};

#endif // ETHERNET_MANAGER_H
