/*
 * Project: ESP32 Multi-Channel Audio-Visual Music Synthesizer
 * Hardware: ESP32 DevKit, Passive Buzzer (GPIO 18), 5x LEDs (GPIO 16, 17, 19, 22, 21)
 * Description: Plays synchronized multi-note melodies with dynamic 5-LED choreography.
 */

const int BUZZER = 18;
const int LED1 = 16; // RX2
const int LED2 = 17; // TX2
const int LED3 = 19; // D19
const int LED4 = 22; // D22
const int LED5 = 21; // D21

// Musical Note Frequencies (Hz)
#define REST     0
#define NOTE_D4  294
#define NOTE_E4  330
#define NOTE_F4  349
#define NOTE_FS4 370
#define NOTE_G4  392
#define NOTE_GS4 415
#define NOTE_A4  440
#define NOTE_AS4 466
#define NOTE_B4  494
#define NOTE_C5  523
#define NOTE_CS5 554
#define NOTE_D5  587
#define NOTE_DS5 622
#define NOTE_E5  659
#define NOTE_F5  698
#define NOTE_FS5 740
#define NOTE_G5  784
#define NOTE_GS5 831
#define NOTE_A5  880
#define NOTE_AS5 932
#define NOTE_B5  988
#define NOTE_C6  1047
#define NOTE_CS6 1109
#define NOTE_D6  1175
#define NOTE_E6  1319

// ==========================================
// SONG 1: CAROL OF THE BELLS (106 Notes)
// ==========================================
const int NOTES_CAROL = 106;
int melodyCarol[NOTES_CAROL] = {
  NOTE_G5, NOTE_FS5, NOTE_G5, NOTE_E5, NOTE_G5, NOTE_FS5, NOTE_G5, NOTE_E5,
  NOTE_G5, NOTE_FS5, NOTE_G5, NOTE_E5, NOTE_G5, NOTE_FS5, NOTE_G5, NOTE_E5,
  NOTE_B5, NOTE_A5, NOTE_B5, NOTE_G5, NOTE_B5, NOTE_A5, NOTE_B5, NOTE_G5,
  NOTE_B5, NOTE_A5, NOTE_B5, NOTE_G5, NOTE_B5, NOTE_A5, NOTE_B5, NOTE_G5,
  NOTE_E6, NOTE_E6, NOTE_E6, NOTE_D6, NOTE_C6, NOTE_B5,
  NOTE_B5, NOTE_B5, NOTE_B5, NOTE_C6, NOTE_B5, NOTE_A5,
  NOTE_A5, NOTE_A5, NOTE_A5, NOTE_B5, NOTE_A5, NOTE_G5,
  NOTE_E5, NOTE_E5, NOTE_E5, NOTE_FS5, NOTE_E5, NOTE_D5,
  NOTE_B4, NOTE_C5, NOTE_D5, NOTE_E5, NOTE_FS5, NOTE_G5, NOTE_A5, NOTE_B5,
  NOTE_C6, NOTE_B5, NOTE_A5, NOTE_G5, NOTE_FS5, NOTE_E5, NOTE_DS5, NOTE_E5,
  NOTE_B4, NOTE_C5, NOTE_D5, NOTE_E5, NOTE_FS5, NOTE_G5, NOTE_A5, NOTE_B5,
  NOTE_C6, NOTE_B5, NOTE_A5, NOTE_G5, NOTE_FS5, NOTE_E5, NOTE_DS5, NOTE_E5,
  NOTE_G5, NOTE_FS5, NOTE_G5, NOTE_E5, NOTE_G5, NOTE_FS5, NOTE_G5, NOTE_E5,
  NOTE_B5, NOTE_A5, NOTE_B5, NOTE_G5, NOTE_E5, NOTE_FS5, NOTE_G5, NOTE_A5, NOTE_B5, NOTE_E6
};
int durCarol[NOTES_CAROL] = {
  4, 8, 8, 4, 4, 8, 8, 4, 4, 8, 8, 4, 4, 8, 8, 4,
  4, 8, 8, 4, 4, 8, 8, 4, 4, 8, 8, 4, 4, 8, 8, 4,
  4, 8, 8, 8, 8, 4, 4, 8, 8, 8, 8, 4, 4, 8, 8, 8, 8, 4, 4, 8, 8, 8, 8, 4,
  8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 4,
  8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 4,
  4, 8, 8, 4, 4, 8, 8, 4, 4, 8, 8, 4, 4, 4, 4, 4, 4, 1
};

// ==========================================
// SONG 2: GTA SAN ANDREAS THEME (92 Notes)
// ==========================================
const int NOTES_GTA = 92;
int melodyGTA[NOTES_GTA] = {
  NOTE_C5, REST, NOTE_F5, NOTE_GS5, NOTE_G5, NOTE_F5, NOTE_DS5, NOTE_F5, NOTE_C5, REST, NOTE_AS4,
  NOTE_C5, REST, NOTE_F5, NOTE_GS5, NOTE_G5, NOTE_F5, NOTE_DS5, NOTE_F5, NOTE_G5, REST, NOTE_GS5,
  NOTE_AS5, NOTE_C6, NOTE_AS5, NOTE_GS5, NOTE_G5, NOTE_GS5, NOTE_G5, NOTE_F5, NOTE_DS5, NOTE_F5, NOTE_C5, REST,
  NOTE_AS4, NOTE_C5, NOTE_CS5, NOTE_C5, NOTE_AS4, NOTE_GS4, NOTE_G4, NOTE_GS4, NOTE_G4, NOTE_F4, NOTE_F4, REST,
  NOTE_C5, REST, NOTE_F5, NOTE_GS5, NOTE_G5, NOTE_F5, NOTE_DS5, NOTE_F5, NOTE_C5, REST, NOTE_AS4,
  NOTE_C5, REST, NOTE_F5, NOTE_GS5, NOTE_G5, NOTE_F5, NOTE_DS5, NOTE_F5, NOTE_G5, REST, NOTE_GS5,
  NOTE_AS5, NOTE_C6, NOTE_AS5, NOTE_GS5, NOTE_G5, NOTE_GS5, NOTE_G5, NOTE_F5, NOTE_DS5, NOTE_F5, NOTE_G5, NOTE_GS5,
  NOTE_AS5, NOTE_GS5, NOTE_G5, NOTE_F5, NOTE_DS5, NOTE_F5, NOTE_C5, NOTE_AS4, NOTE_C5, NOTE_F5, NOTE_GS5, NOTE_C6
};
int durGTA[NOTES_GTA] = {
  4, 8, 4, 8, 8, 4, 8, 4, 2, 8, 8,
  4, 8, 4, 8, 8, 4, 8, 4, 2, 8, 8,
  8, 8, 8, 8, 8, 8, 8, 8, 8, 4, 2, 4,
  8, 8, 8, 8, 8, 8, 8, 8, 8, 4, 2, 4,
  4, 8, 4, 8, 8, 4, 8, 4, 2, 8, 8,
  4, 8, 4, 8, 8, 4, 8, 4, 2, 8, 8,
  8, 8, 8, 8, 8, 8, 8, 8, 8, 4, 4, 4,
  8, 8, 8, 8, 8, 4, 4, 4, 4, 4, 4, 1
};

// ==========================================
// SONG 3: MEMORY REBOOT (104 Notes)
// ==========================================
const int NOTES_MEMORY = 104;
int melodyMemory[NOTES_MEMORY] = {
  NOTE_FS4, NOTE_A4, NOTE_CS5, NOTE_E5, NOTE_CS5, NOTE_A4,
  NOTE_D4, NOTE_FS4, NOTE_A4, NOTE_D5, NOTE_A4, NOTE_FS4,
  NOTE_A4, NOTE_CS5, NOTE_E5, NOTE_A5, NOTE_E5, NOTE_CS5,
  NOTE_E4, NOTE_GS4, NOTE_B4, NOTE_E5, NOTE_B4, NOTE_GS4,
  NOTE_CS6, REST, NOTE_B5, NOTE_A5, NOTE_GS5, NOTE_A5, NOTE_E5, REST,
  NOTE_FS5, NOTE_A5, NOTE_B5, NOTE_CS6, NOTE_B5, NOTE_A5, NOTE_GS5,
  NOTE_FS5, NOTE_E5, NOTE_FS5, NOTE_GS5, NOTE_A5,
  NOTE_CS6, REST, NOTE_B5, NOTE_A5, NOTE_GS5, NOTE_A5, NOTE_E5, REST,
  NOTE_D5, NOTE_FS5, NOTE_A5, NOTE_B5, NOTE_A5, NOTE_GS5, NOTE_FS5,
  NOTE_E5, NOTE_GS5, NOTE_B5, NOTE_CS6, NOTE_B5,
  NOTE_A5, NOTE_GS5, NOTE_A5, NOTE_CS6, NOTE_B5, NOTE_A5, NOTE_GS5, NOTE_E5,
  NOTE_FS5, NOTE_E5, NOTE_FS5, NOTE_A5, NOTE_GS5, NOTE_FS5, NOTE_E5, NOTE_CS5,
  NOTE_D5, NOTE_CS5, NOTE_D5, NOTE_FS5, NOTE_E5, NOTE_D5, NOTE_CS5, NOTE_B4,
  NOTE_CS5, NOTE_E5, NOTE_FS5, NOTE_A5, NOTE_GS5, NOTE_E5, NOTE_CS5, NOTE_A4,
  NOTE_B4, NOTE_CS5, NOTE_E5, NOTE_GS5, NOTE_FS5, NOTE_E5, NOTE_CS5, NOTE_FS5
};
int durMemory[NOTES_MEMORY] = {
  8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8,
  2, 8, 8, 4, 8, 8, 2, 8, 8, 8, 8, 4, 8, 8, 4, 8, 8, 8, 8, 2,
  2, 8, 8, 4, 8, 8, 2, 8, 8, 8, 8, 4, 8, 8, 4, 8, 8, 8, 8, 2,
  8, 8, 4, 8, 8, 8, 8, 4, 8, 8, 4, 8, 8, 8, 8, 4, 8, 8, 4, 8, 8, 8, 8, 4,
  8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 4, 4, 4, 1
};

// ==========================================
// LED HELPER FUNCTIONS
// ==========================================
void allLedsOff() {
  digitalWrite(LED1, LOW);
  digitalWrite(LED2, LOW);
  digitalWrite(LED3, LOW);
  digitalWrite(LED4, LOW);
  digitalWrite(LED5, LOW);
}

void allLedsOn() {
  digitalWrite(LED1, HIGH);
  digitalWrite(LED2, HIGH);
  digitalWrite(LED3, HIGH);
  digitalWrite(LED4, HIGH);
  digitalWrite(LED5, HIGH);
}

// Mode 1: Forward Wave (1 -> 2 -> 3 -> 4 -> 5)
void ledWave(int step) {
  int pos = step % 5;
  if (pos == 0) digitalWrite(LED1, HIGH);
  if (pos == 1) digitalWrite(LED2, HIGH);
  if (pos == 2) digitalWrite(LED3, HIGH);
  if (pos == 3) digitalWrite(LED4, HIGH);
  if (pos == 4) digitalWrite(LED5, HIGH);
}

// Mode 2: Center-Outward Lowrider Pulse
void ledCenterPulse(int step) {
  int pos = step % 4;
  if (pos == 0) digitalWrite(LED3, HIGH);
  else if (pos == 1 || pos == 3) { digitalWrite(LED2, HIGH); digitalWrite(LED4, HIGH); }
  else if (pos == 2) { digitalWrite(LED1, HIGH); digitalWrite(LED5, HIGH); }
}

// Mode 3: Pitch-Reactive Equalizer Bar
void ledEqualizer(int freq) {
  int level = 1;
  if (freq >= NOTE_B5) level = 5;
  else if (freq >= NOTE_GS5) level = 4;
  else if (freq >= NOTE_E5) level = 3;
  else if (freq >= NOTE_A4) level = 2;

  if (level >= 1) digitalWrite(LED1, HIGH);
  if (level >= 2) digitalWrite(LED2, HIGH);
  if (level >= 3) digitalWrite(LED3, HIGH);
  if (level >= 4) digitalWrite(LED4, HIGH);
  if (level >= 5) digitalWrite(LED5, HIGH);
}

// ==========================================
// GENERIC TRACK PLAYER ENGINE
// ==========================================
void playTrack(const char* title, int melody[], int durations[], int totalNotes, int tempoBase, int ledMode) {
  Serial.print("Now Playing: ");
  Serial.println(title);

  for (int i = 0; i < totalNotes; i++) {
    int duration = tempoBase / durations[i];
    allLedsOff();

    if (melody[i] == REST) {
      noTone(BUZZER);
      delay(duration);
      continue;
    }

    if (i >= totalNotes - 4) {
      allLedsOn(); // Finale highlight
    } else if (ledMode == 1) {
      ledWave(i);
    } else if (ledMode == 2) {
      ledCenterPulse(i);
    } else {
      ledEqualizer(melody[i]);
    }

    tone(BUZZER, melody[i], duration);
    delay(duration * 1.20);

    noTone(BUZZER);
    allLedsOff();
  }

  delay(2500); // Pause between songs
}

void setup() {
  Serial.begin(115200);
  pinMode(LED1, OUTPUT);
  pinMode(LED2, OUTPUT);
  pinMode(LED3, OUTPUT);
  pinMode(LED4, OUTPUT);
  pinMode(LED5, OUTPUT);
}

void loop() {
  playTrack("Carol of the Bells", melodyCarol, durCarol, NOTES_CAROL, 820, 1);
  playTrack("GTA San Andreas Theme", melodyGTA, durGTA, NOTES_GTA, 1250, 2);
  playTrack("Memory Reboot", melodyMemory, durMemory, NOTES_MEMORY, 1150, 3);
}
