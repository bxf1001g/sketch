#include <PZEM004Tv30.h>

// Three PZEM objects with different UARTs/pins
PZEM004Tv30 pzem1(Serial2, 16, 17);  // RX=16, TX=17
PZEM004Tv30 pzem2(Serial1, 26, 27);  // RX=26, TX=27
PZEM004Tv30 pzem3(Serial1, 32, 33);  // RX=32, TX=33

// Relay pins
#define RELAY1 15
#define RELAY2 18
#define RELAY3 19
#define RELAY4 23

unsigned long lastUpdateTime = 0;

void setup() {
  Serial.begin(115200);

  // Start UARTs
  Serial2.begin(9600, SERIAL_8N1, 16, 17);
  Serial1.begin(9600, SERIAL_8N1, 26, 27);

  // Relay setup
  pinMode(RELAY1, OUTPUT);
  pinMode(RELAY2, OUTPUT);
  pinMode(RELAY3, OUTPUT);
  pinMode(RELAY4, OUTPUT);

  // Turn relays OFF at startup (active LOW boards)
  digitalWrite(RELAY1, HIGH);
  digitalWrite(RELAY2, HIGH);
  digitalWrite(RELAY3, HIGH);
  digitalWrite(RELAY4, HIGH);

  Serial.println("Three PZEM Monitoring + Relays Ready...");
}

void printPZEM(PZEM004Tv30 &pzem, const char *name) {
  float v = pzem.voltage();
  float c = pzem.current();
  float p = pzem.power();
  float e = pzem.energy();
  float f = pzem.frequency();
  float pf = pzem.pf();

  Serial.println(name);
  if (isnan(v)) {
    Serial.println("  Error reading");
  } else {
    Serial.printf("  Voltage: %.2f V\n", v);
    Serial.printf("  Current: %.2f A\n", c);
    Serial.printf("  Power:   %.2f W\n", p);
    Serial.printf("  Energy:  %.2f kWh\n", e);
    Serial.printf("  Freq:    %.1f Hz\n", f);
    Serial.printf("  PF:      %.2f\n", pf);
  }
  Serial.println("-------------------------");
}

void loop() {
  if (millis() - lastUpdateTime >= 3000) { // update every 3s
    lastUpdateTime = millis();

    // Read each PZEM
    printPZEM(pzem1, "PZEM1");
    printPZEM(pzem2, "PZEM2");
    printPZEM(pzem3, "PZEM3");

    // 🔹 Relay test (you can replace this with conditions later)
    static bool state = false;
    state = !state;

    digitalWrite(RELAY1, state ? LOW : HIGH);
    digitalWrite(RELAY2, state ? LOW : HIGH);
    digitalWrite(RELAY3, state ? LOW : HIGH);
    digitalWrite(RELAY4, state ? LOW : HIGH);

    Serial.printf("Relays toggled %s\n", state ? "ON" : "OFF");
  }
}
