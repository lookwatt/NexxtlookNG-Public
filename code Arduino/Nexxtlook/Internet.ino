/*
 *  Functions to manage Internet communications
 *    - WiFi setup
 *    - NTP client and related time functions
 *
 *
 */

String ESP32_MAC_address = "";
String ESP32_hostname = "";


// Timezone and daylight saving
// Central European Time (Frankfurt, Paris)
TimeChangeRule CEST = { "CEST", Last, Sun, Mar, 2, 120 };  // Central European Summer Time
TimeChangeRule CET = { "CET ", Last, Sun, Oct, 3, 60 };    // Central European Standard Time
Timezone CE(CEST, CET);
TimeChangeRule* tcr;  // pointer to the time change rule, use to get TZ abbrev


// NTP client
WiFiUDP ntpUDP;
// By default 'pool.ntp.org' is used with 60 seconds update interval and no offset
//  NTPClient timeClient(ntpUDP);
// You can specify the time server pool and the offset, (in seconds)
// additionally you can specify the update interval (in milliseconds).
// NTPClient timeClient(ntpUDP, "europe.pool.ntp.org", 3600, 60000);
NTPClient timeClient(ntpUDP, "europe.pool.ntp.org", 0, 60000);


// MQTT client
#ifdef MQTT
WiFiClient espClient;
PubSubClient mqttClient(espClient);
#endif




// helper functions

/*
 * convert timeClient format to time_t for the TimeLib
 *
 *
 */
time_t getNtpTime() {
  timeClient.update();
  time_t t = timeClient.getEpochTime();
  return t;
}

/*
 * return local time
 * 
 *
 */
time_t local_epoch() {
  time_t utc = now();
  time_t local = CE.toLocal(utc, &tcr);
  return local;
}

/*
 * convert epoch to day-month-year hour:minute:second
 * 
 *
 */
String tm2datetime(time_t t) {
  char ts[20];
  sprintf(ts, "%02d-%02d-%04d %02d:%02d", day(t), month(t), year(t), hour(t), minute(t));
  //sprintf(ts, "%02d-%02d-%04d %02d:%02d:%02d", day(t), month(t), year(t), hour(t), minute(t), second(t));
  return String(ts);
}


/*
 * Retrieve ESP32 chip id
 * which is MAC address
 * and build default hostname (as seen by router)
 */
void GetESPchipid() {
  uint8_t AddrBytes[6];
  uint64_t chipid = ESP.getEfuseMac();

  for (uint8_t i = 0; i < sizeof(AddrBytes); i++) {
    AddrBytes[i] = (chipid >> (8 * i)) & 0x00FF;
  }

  char buf[6];
  ESP32_MAC_address = "";
  for (uint8_t i = 0; i < sizeof(AddrBytes); i++) {
    sprintf(buf, "%02X ", AddrBytes[i]);
    ESP32_MAC_address += String(buf);
  }
  ESP32_MAC_address.trim();

  char hostname[16];
  sprintf(hostname, "ESP32-%02X%02X%02X", AddrBytes[3], AddrBytes[4], AddrBytes[5]);
  ESP32_hostname = String(hostname);
}




//=========================================================================================
/*
 * Initialization of WiFi connection
 * NTP client, MQTT client
 *
 */
void WiFi_NTP_setup() {

  // Optional IP parameters configuration
  if (IPmode) {
    uint8_t IPaddrB[4];
    uint8_t GWaddrB[4];
    uint8_t SubnetB[4];
    IPaddr2bytes(IPaddr, IPaddrB);
    IPaddr2bytes(GWaddr, GWaddrB);
    IPaddr2bytes(Subnet, SubnetB);
    IPAddress local_IP(IPaddrB[0], IPaddrB[1], IPaddrB[2], IPaddrB[3]);  // Set Static IP address
    IPAddress gateway(GWaddrB[0], GWaddrB[1], GWaddrB[2], GWaddrB[3]);   // Set Gateway IP address
    IPAddress subnet(SubnetB[0], SubnetB[1], SubnetB[2], SubnetB[3]);
    IPAddress primaryDNS(8, 8, 8, 8);    //optional
    IPAddress secondaryDNS(8, 8, 4, 4);  //optional

    if (!WiFi.config(local_IP, gateway, subnet, primaryDNS, secondaryDNS)) {
      Serial.println("Failed to configure static IP address");
    }
  }

  // WiFi connection
  WiFi.begin(ssid, wifiPwd);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println();
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());
  Serial.print("Defined hostname: ");
  Serial.println(hostname);
  Serial.print("Default hostname: ");
  Serial.println(ESP32_hostname);


  // Initialize mDNS
  if (MDNS.begin(hostname)) {  // Set the hostname
    //Serial.println("mDNS responder started");
  } else {
    Serial.println("Error setting up MDNS responder!");
  }

  // NTP client setup and sync to local time
  timeClient.begin();
  setSyncProvider(getNtpTime);
  setSyncInterval(60);  // sync every 60s

// MQTT client setup
#ifdef MQTT
  mqttClient.setServer(MQTTbroker.c_str(), MQTTport);
  mqttClient.setSocketTimeout(1);
  mqtt_connect(10);
#endif
}

/*
 * Time synchronization status
 * 
 *
 */
bool TimeSyncValid() {
  if (APmode) {  // time sync impossible
    return false;
  }
  if (timeStatus() == timeSet) {
    return true;
  } 
  if (timeStatus() == timeNeedsSync) {
    Serial.println("Time synchronization attempt did not succeed");
  } else {
    Serial.println("Time never been set");
  }
  return false;
}

//=========================================================================================
/*
 * Initialization of WiFi AP
 * 
 *
 */
void WiFi_AP_setup() {
  WiFi.softAP(APSSID, AP_PASSWD);
  IPAddress IP = WiFi.softAPIP();
  Serial.print("AP IP address: ");
  Serial.println(IP);
  // Initialize mDNS
  if (MDNS.begin(hostname)) {  // Set the hostname
    //Serial.println("mDNS responder started");
  } else {
    Serial.println("Error setting up MDNS responder!");
  }
  ConfigWebServer_setup();
}

#ifdef MQTT
//=========================================================================================
/*
 * MQTT connect
 * 
 * return true if connected
 */
bool mqtt_connect(int max_count) {
  while ((!mqttClient.connected()) && (max_count > 0)) {
    Serial.print("Attempting MQTT connection...");
    // Attempt to connect
    if (mqttClient.connect("ESP32_Client")) {
      Serial.println("connected");
      // Once connected, publish an announcement...
      // mqttClient.publish("nexxtlook2", "hello world");
      return true;
    } else {
      Serial.print("failed, rc=");
      Serial.print(mqttClient.state());
      Serial.println(" try again in 5 seconds");
    }
    if (--max_count <= 0) return false;
    delay(5000);
  }
  return true;
}


//=========================================================================================
/*
 * MQTT loop
 * 
 *
 */
void mqtt_update() {
  mqttClient.loop();
}

//=========================================================================================
/*
 * Publish messages
 * 
 *
 */
void MQTT_publish(String subtopic, char* msg) {
  bool connected = mqttClient.connected();
  if (!connected) {
    connected = mqtt_connect(3);
  }
  if (connected) {
    String topic = hostname + "/" + subtopic;
    mqttClient.publish(topic.c_str(), msg);
    // Serial.print("MQTT publishing, topic: ");
    // Serial.println(topic);
  }
}
#endif

//-------------------------- end of file ----------------------------------------------------------
