// Libelle_Demo: one row per second from a Libelle shortwave pyranometer over
// I2C. Header once, then a reading and a row each loop.
#include <Libelle.h>

Libelle pyro;   // facing UP: bridge at 0x4C, accelerometer at 0x1D

void setup() {
    Serial.begin(9600);
    Serial.println("Libelle shortwave pyranometer");
    Serial.println("Measures UV-B, UV-A, visible, near-IR, tilt, and temperature.");

    if (!pyro.begin()) {
        Serial.print("Libelle not found: ");
        pyro.printNote(Serial, true);  // NotAnswering, NotSchema1, WrongName, OldFirmware, NoAccel
        Serial.println();
        while (1);
    }

    pyro.printDataHeader(Serial);  // straight to the port: no row is built in RAM
    Serial.println();
}

void loop() {
    pyro.acquire();             // take the readings; printDataRow() prints what they left
    pyro.printDataRow(Serial);  // -9999 where a reading failed
    Serial.println();
    if (pyro.anyFault()) {
        pyro.printReport(Serial);  // e.g. "VEML6075: not answering"
        Serial.println();
    }
    delay(1000);
}
