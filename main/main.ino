#include <WiFi.h>
#include <esp_wifi.h>
#include <map>

// ================= CONFIGURATION =================
const unsigned long TIME_WINDOW = 10000; 
const unsigned int ATTEMPT_THRESHOLD = 5; 

unsigned long lastResetTime = 0;

// ================= DATA STRUCTURES =================
std::map<String, unsigned int> attemptCounts;
std::map<String, unsigned long> firstAttemptTime;

unsigned int totalPacketCount = 0;

// ================= HELPER FUNCTION =================
String getMacAddressFromPacket(void* buf) {
  const wifi_promiscuous_pkt_t* pkt = (wifi_promiscuous_pkt_t*)buf;
  const uint8_t* mac = pkt->payload + 10; 

  char macStr[18];
  snprintf(macStr, sizeof(macStr),
           "%02X:%02X:%02X:%02X:%02X:%02X",
           mac[0], mac[1], mac[2],
           mac[3], mac[4], mac[5]);

  return String(macStr);
}

// ================= PACKET SNIFFER CALLBACK =================
void snifferCallback(void* buf, wifi_promiscuous_pkt_type_t type) {

  totalPacketCount++;
  unsigned long currentTime = millis();

  String detectedMac = getMacAddressFromPacket(buf);

  // If new MAC or time window expired, reset tracking
  if (firstAttemptTime.find(detectedMac) == firstAttemptTime.end() ||
      currentTime - firstAttemptTime[detectedMac] > TIME_WINDOW) {

    firstAttemptTime[detectedMac] = currentTime;
    attemptCounts[detectedMac] = 0;
  }

  // Increase attempt count
  attemptCounts[detectedMac]++;

  Serial.println("Detected MAC: " + detectedMac +
                 " | Attempt Count: " +
                 String(attemptCounts[detectedMac]));

  // If threshold reached
  if (attemptCounts[detectedMac] >= ATTEMPT_THRESHOLD) {

    Serial.println("Iteration Detected from Device: " + detectedMac);

    digitalWrite(2, HIGH); 
    delay(500);
    digitalWrite(2, LOW);   

    attemptCounts[detectedMac] = 0;
  }
}

// ================= SETUP =================
void setup() {

  Serial.begin(115200);

  pinMode(2, OUTPUT);

  WiFi.mode(WIFI_MODE_STA);

  // Enable promiscuous mode
  esp_wifi_set_promiscuous(true);
  esp_wifi_set_promiscuous_rx_cb(snifferCallback);

  Serial.println("WiFi Sniffer Started...");
}

// ================= LOOP =================
void loop() {

  unsigned long currentTime = millis();

  if (currentTime - lastResetTime > TIME_WINDOW) {

    Serial.println("Total Packets in Last 10 Seconds: " +
                   String(totalPacketCount));

    totalPacketCount = 0;
    lastResetTime = currentTime;
  }
}
