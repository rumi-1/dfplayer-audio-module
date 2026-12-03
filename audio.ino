#include <SoftwareSerial.h>
#include <DFRobotDFPlayerMini.h>

SoftwareSerial dfSerial(A0, A1);  // (RX, TX)
DFRobotDFPlayerMini player;

// track numbers from NOTE_MAP.csv use for Hot Cross Buns
const int C4 = 37;
const int D4 = 39;
const int E4 = 41;

// Hot Cross Buns
int notes[]     = { E4, D4, C4,   E4, D4, C4,   C4, C4, C4, C4,  D4, D4, D4, D4,  E4, D4, C4 };
int durations[] = { 500,500,1000, 500,500,1000, 250,250,250,250, 250,250,250,250, 500,500,1000 };
const int numNotes = sizeof(notes) / sizeof(notes[0]);

void setup() {
  Serial.begin(9600);
  dfSerial.begin(9600);
  delay(1500);  // delay time to allow boot to finish

  if (!player.begin(dfSerial)) {
    Serial.println("ERROR: DFPlayer not found. Check TX/RX wiring, SD card, power/GND");
    while (true) {}
  }
  Serial.println("DFPlayer OK");
  player.volume(15);  // volume level from 0-30
}

void loop() {
  for (int i = 0; i < numNotes; i++) {
    player.playMp3Folder(notes[i]);
    delay(durations[i]);
  }
  delay(2000);  // pause two seconds before repeating
}
