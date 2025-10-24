#ifndef WIFI_MANAGER_H
#define WIFI_MANAGER_H

#include <WiFi.h>

/**
 * @class WiFiManager
 * @brief Verwaltet die WLAN-Verbindung für den Arduino Portenta.
 *
 * Diese Klasse kapselt die Logik zum Scannen, Verbinden, Überwachen
 * und Wiederverbinden mit einem WLAN-Netzwerk.
 */
class WiFiManager {
public:
    /**
     * @brief Konstruktor für den WiFiManager.
     * @param ssid Der Name (SSID) des WLAN-Netzwerks.
     * @param password Das Passwort für das WLAN-Netzwerk.
     */
    WiFiManager(const char* ssid, const char* password);

    /**
     * @brief Versucht, eine Verbindung zum WLAN herzustellen (blockierend mit Timeout).
     * @param timeout_ms Die maximale Zeit in Millisekunden, die auf eine Verbindung gewartet wird.
     * @return true, wenn die Verbindung erfolgreich hergestellt wurde, sonst false.
     */
    bool connect(unsigned long timeout_ms = 15000);

    /**
     * @brief Trennt die bestehende WLAN-Verbindung.
     */
    void disconnect();

    /**
     * @brief Startet einen nicht-blockierenden Verbindungsversuch.
     * Muss regelmäßig durch `update()` in der Hauptschleife verfolgt werden.
     */
    void beginConnect();

    /**
     * @brief Überwacht und verwaltet den Verbindungsstatus.
     * Muss regelmäßig in der `loop()`-Funktion aufgerufen werden.
     * Kümmert sich um nicht-blockierende Verbindungsversuche und prüft, ob eine bestehende Verbindung noch aktiv ist.
     */
    void update();

    /**
     * @brief Prüft, ob das konfigurierte WLAN-Netzwerk in Reichweite ist.
     * @return true, wenn das Netzwerk gefunden wurde, sonst false.
     */
    bool isNetworkAvailable();

    /**
     * @brief Gibt den aktuellen Verbindungsstatus zurück.
     * @return true, wenn eine aktive WLAN-Verbindung besteht.
     */
    bool isConnected() const;

    /**
     * @brief Gibt die Signalstärke der aktuellen Verbindung in dBm (RSSI) zurück.
     * @return Die Signalstärke als long. Gibt 0 zurück, wenn keine Verbindung besteht.
     */
    long getSignalStrength() const;

private:
    const char* _ssid;
    const char* _password;
    bool _connection_active;
};

#endif // WIFI_MANAGER_H
