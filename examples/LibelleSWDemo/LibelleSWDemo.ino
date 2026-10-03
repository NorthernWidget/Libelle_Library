// LibelleSWDemo.ino
#include <Libelle.h>

Libelle pyroUp(UP);

void setup() {
	Serial.begin(38400);
	if (!pyroUp.begin()) {
		Serial.print("Libelle not found: ");
		pyroUp.printNote(Serial, true); //NotAnswering, NotSchema1, WrongName, OldFirmware, NoAccel
		Serial.println();
		while (1);
	}
	pyroUp.printDataHeader(Serial);
	Serial.println();
}

void loop() {
	pyroUp.acquire();
	pyroUp.printDataRow(Serial);
	Serial.println();
	delay(1000);
}
