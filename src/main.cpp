#include <Arduino.h>
#include <SPI.h>
#include <nRF24L01.h>
#include <RF24.h>
#include <printf.h>

// --- PIN DEFINITIONS ---
#if defined(ARDUINO_ARCH_ESP32)
  // ESP32 Pins (VSPI)
  #define CE_PIN   4
  #define CSN_PIN  5
#elif defined(ARDUINO_ARCH_AVR)
  // Arduino Uno/Nano Pins
  #define CE_PIN   9
  #define CSN_PIN  10
#endif

RF24 radio(CE_PIN, CSN_PIN);

const byte address[6] = "00001";

struct Payload {
  char message[32];
  unsigned long counter;
};

Payload payload;

void setup() {
  Serial.begin(115200);
  while (!Serial) {} // Wait for serial port to connect

  Serial.println("Initializing RF24...");

  if (!radio.begin()) {
    Serial.println("Radio hardware not responding!");
    while (1) {
      // Hold here on failure
      delay(1000);
      Serial.println("Check wiring...");
    }
  }

  // Set RF24L01 PA Level to High or Max. 
  // RF24_PA_MIN, RF24_PA_LOW, RF24_PA_HIGH, RF24_PA_MAX
  radio.setPALevel(RF24_PA_LOW); 
  
  // Set data rate (RF24_250KBPS, RF24_1MBPS, RF24_2MBPS)
  radio.setDataRate(RF24_1MBPS);

  // Debugging: Dump the configuration of the rf unit for debugging
  printf_begin();
  radio.printPrettyDetails();

#ifdef IS_TRANSMITTER
  Serial.println("Role: TRANSMITTER");
  radio.openWritingPipe(address);
  radio.stopListening(); // Put radio in TX mode
  payload.counter = 0;
#else // IS_RECEIVER
  Serial.println("Role: RECEIVER");
  radio.openReadingPipe(0, address);
  radio.startListening(); // Put radio in RX mode
#endif

  Serial.println("Setup Complete.");
}

void loop() {
#ifdef IS_TRANSMITTER
  // --- TRANSMITTER LOGIC ---
  payload.counter++;
  snprintf(payload.message, sizeof(payload.message), "Hello #%lu", payload.counter);

  Serial.print("Sending: ");
  Serial.print(payload.message);
  
  bool report = radio.write(&payload, sizeof(payload));
  
  if (report) {
    Serial.println(" ... Success!");
  } else {
    Serial.println(" ... Failed.");
  }
  
  delay(1000); // Send every second

#else
  // --- RECEIVER LOGIC ---
  if (radio.available()) {
    radio.read(&payload, sizeof(payload));
    
    Serial.print("Received: ");
    Serial.print(payload.message);
    Serial.print(" | Counter: ");
    Serial.println(payload.counter);
  }
#endif
}
