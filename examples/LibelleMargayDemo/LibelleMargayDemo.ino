// Two Libelles on a Margay: one facing up and one facing down, which is the
// net-radiation pair. One line each states the sensor, where it is and its
// column order; the logger writes the file's header and every row from them.
#include <Margay.h>
#include <Libelle.h>

Margay Logger(MODEL_1v0);  // update to match your hardware version
Libelle pyroUp(UP);        // bridge at 0x4C, accelerometer at 0x1D
Libelle pyroDown(DOWN);    // bridge at 0x0C, accelerometer at 0x53

unsigned long updateRate = 60;  // seconds between readings

void setup() {
	Logger.watch(pyroUp);
	Logger.watch(pyroDown);
	Logger.begin();
}

void loop() {
	Logger.run(updateRate);
}
