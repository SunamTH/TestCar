#include <Arduino.h>
#include <RPC.h>
#include <functional> // WICHTIG: Header für std::function einbinden

/**
 * @brief Empfängt einen Integer-Wert vom M7-Core und gibt ihn aus.
 * 
 * @param receive Der empfangene Integer-Wert.
 */
void receiveH7State(int receive) {
    static unsigned long lastPrintTime = 0;
    unsigned long currentTime = millis();

    if (currentTime - lastPrintTime >= 1000) {
        lastPrintTime = currentTime;
        // HINWEIS: Hier könnte eine Validierung des empfangenen Wertes stattfinden, z.B.:
        // if (receive < MIN_WERT || receive > MAX_WERT) {
        //   Serial.println("Fehler: Ungültiger Wert empfangen.");
        //   return;
        // }
        Serial.print("M4-Core: H7-Status empfangen, Wert: ");
        Serial.println(receive);
    }
}

void setup() {
  Serial.begin(115200);
  // Geben Sie dem Serial Monitor einen Moment Zeit, sich zu verbinden.
  delay(1500); 
  Serial.println("\nM4-Core ist bereit und wartet auf RPC-Aufrufe.");

  // HINWEIS: Es ist eine gute Praxis, den Rückgabewert von bind() zu prüfen,
  // um sicherzustellen, dass die Bindung erfolgreich war.
  // if (!RPC.bind("receiveH7State", receiveH7State)) {
  //   Serial.println("FATAL: RPC-Bindung fehlgeschlagen!");
  //   // Hier könnte eine Fehlerbehandlung stattfinden, z.B. Endlosschleife
  //   while(1) delay(100);
  // }
  RPC.bind("receiveH7State", receiveH7State);
  Serial.println("RPC-Handler 'receiveH7State' erfolgreich gebunden.");
}

void loop() {
  // Der Haupt-Loop kann leer bleiben. RPC-Aufrufe werden
  // im Hintergrund per Interrupt behandelt.
  delay(1000);
}
