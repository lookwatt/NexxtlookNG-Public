/*
 *  Functions for the web server
 *
 *
 *
 */

#include "webpages.h"

// Web server
AsyncWebServer server(80);
String ServerName = "";

// HTTP GET tokens
const char* PARAM_MESSAGE = "message";
const char* PARAM_CH_MODE = "chargeMode";
const char* PARAM_GRIDMAX = "GridMax";
const char* PARAM_CARMAX = "CarMax";
const char* PAR_NET_TYPE = "NetType";
const char* PARAM_WEEK_ST = "WeekS";
const char* PARAM_WEEK_ED = "WeekE";
const char* PAR_WEEKED_ST = "WeekES";
const char* PAR_WEEKED_ED = "WeekEE";
const char* PARAM_USER = "user";
const char* PARAM_PN0 = "pn0";
const char* PARAM_PN1 = "pn1";
const char* PARAM_SN0 = "sn0";
const char* PARAM_SN1 = "sn1";
const char* PARAM_SN2 = "sn2";
const char* PARAM_HOSTNAME = "hostname";
const char* PARAM_SSID = "ssid";
const char* PARAM_WIFIPASS = "wifipass";
const char* PARAM_SET_USER = "user";
const char* PARAM_SET_USERPASS = "userpass";
const char* PARAM_FIXEDIP = "fixedIP";
const char* PARAM_IPADDRESS = "IPaddress";
const char* PARAM_GWADDRESS = "GWaddress";
const char* PARAM_NETMASK = "netmask";


// store new values set by web form
uint8_t NewGenDataBuf[16] = { 0 };


/*
 *  Helper method to return server name 
 *  
 *
 */
String GetServerName() {
  return ServerName;
}


/*
 *  Helper method to return server name 
 *  
 *
 */
uint8_t GetNewGenData(uint8_t i) {
  return NewGenDataBuf[i];
}

/*
 * default web page
 * 
 *
 */
void notFound(AsyncWebServerRequest* request) {
  request->send(404, "text/plain", "Not found");
}


/*
 * dynamic home page
 * 
 *
 */
void sendHomePage(AsyncWebServerRequest* request) {
  if (ChargeModeStr.indexOf("Open") >= 0) {
    request->send_P(200, "text/html", index_html, processor_home);
  } else {
    request->send_P(200, "text/html", index_priv_html, processor_home);
  }
}


/*
 * Initialization of Web server
 * 
 *
 */
void WebServer_setup() {
  String l = hostname.substring(0, 1);
  l.toUpperCase();
  ServerName = l + hostname.substring(1);

  server.on("/", HTTP_GET, [](AsyncWebServerRequest* request) {
    if ((strlen(username) > 0) && (strlen(userPwd) > 0) && (!request->authenticate(username, userPwd))) {
      return request->requestAuthentication();
    }
    sendHomePage(request);
  });

  server.on("/history", HTTP_GET, [](AsyncWebServerRequest* request) {
    String message;
    if ((strlen(username) > 0) && (strlen(userPwd) > 0) && (!request->authenticate(username, userPwd))) {
      return request->requestAuthentication();
    }
    if (request->hasParam(PARAM_USER)) {
      message = request->getParam(PARAM_USER)->value();
      uint8_t UserId = message.toInt();
      if (UserId > 0) {
        SetUserCurrentId(UserId);
      }
    } else {
      SetUserCurrentId(0);  // safe fallback
    }
    request->send_P(200, "text/html", history_html, processor_history);
  });

  server.on("/data", HTTP_GET, [](AsyncWebServerRequest* request) {
    if ((strlen(username) > 0) && (strlen(userPwd) > 0) && (!request->authenticate(username, userPwd))) {
      return request->requestAuthentication();
    }
    request->send_P(200, "text/html", data_html, processor_data);
  });

  server.on("/pref", HTTP_GET, [](AsyncWebServerRequest* request) {
    if ((strlen(username) > 0) && (strlen(userPwd) > 0) && (!request->authenticate(username, userPwd))) {
      return request->requestAuthentication();
    }
    request->send_P(200, "text/html", pref_html, processor_pref);
  });

  server.on("/user", HTTP_GET, [](AsyncWebServerRequest* request) {
    if ((strlen(username) > 0) && (strlen(userPwd) > 0) && (!request->authenticate(username, userPwd))) {
      return request->requestAuthentication();
    }
    request->send_P(200, "text/html", user_html, processor_user);
  });

  server.on("/info", HTTP_GET, [](AsyncWebServerRequest* request) {
    if ((strlen(username) > 0) && (strlen(userPwd) > 0) && (!request->authenticate(username, userPwd))) {
      return request->requestAuthentication();
    }
    request->send_P(200, "text/html", info_html, processor_info);
  });

  server.on("/charge/default", HTTP_GET, [](AsyncWebServerRequest* request) {
    if ((strlen(username) > 0) && (strlen(userPwd) > 0) && (!request->authenticate(username, userPwd))) {
      return request->requestAuthentication();
    }
    cmd_Start_Charge_Default();
    sendHomePage(request);
  });

  server.on("/charge/auto", HTTP_GET, [](AsyncWebServerRequest* request) {
    if ((strlen(username) > 0) && (strlen(userPwd) > 0) && (!request->authenticate(username, userPwd))) {
      return request->requestAuthentication();
    }
    cmd_Start_Charge_Auto();
    sendHomePage(request);
  });

  server.on("/charge/max", HTTP_GET, [](AsyncWebServerRequest* request) {
    if ((strlen(username) > 0) && (strlen(userPwd) > 0) && (!request->authenticate(username, userPwd))) {
      return request->requestAuthentication();
    }
    cmd_Start_Charge_Max();
    sendHomePage(request);
  });

  server.on("/charge/eco", HTTP_GET, [](AsyncWebServerRequest* request) {
    if ((strlen(username) > 0) && (strlen(userPwd) > 0) && (!request->authenticate(username, userPwd))) {
      return request->requestAuthentication();
    }
    cmd_Start_Charge_Eco();
    sendHomePage(request);
  });

  server.on("/charge/stop", HTTP_GET, [](AsyncWebServerRequest* request) {
    if ((strlen(username) > 0) && (strlen(userPwd) > 0) && (!request->authenticate(username, userPwd))) {
      return request->requestAuthentication();
    }
    cmd_Stop_Charging();
    if (ChargingStatus == "Unplugged") {  // abort charging sequence in private mode, before effective start
      SetUserCurrentId(0);
    }
    sendHomePage(request);
  });


  // Send a GET request to <IP>/get?message=<message>
  server.on("/get", HTTP_GET, [](AsyncWebServerRequest* request) {
    String message, NewWeekStart, NewWeekEnd, NewWeekendStart, NewWeekendEnd;
    if ((strlen(username) > 0) && (strlen(userPwd) > 0) && (!request->authenticate(username, userPwd))) {
      return request->requestAuthentication();
    }

    if (request->hasParam(PARAM_GRIDMAX)) {
      message = request->getParam(PARAM_GRIDMAX)->value();
      NewGenDataBuf[0] = message.toInt();
      // Serial.print("Max avail capacity = "); Serial.println(message);
    }

    if (request->hasParam(PARAM_CARMAX)) {
      message = request->getParam(PARAM_CARMAX)->value();
      NewGenDataBuf[1] = message.toInt();
      // Serial.print("Max car charging speed = "); Serial.println(message);
    }

    if (request->hasParam(PARAM_CH_MODE)) {
      message = request->getParam(PARAM_CH_MODE)->value();
      NewGenDataBuf[2] = message.toInt();
      // Serial.print("Charge mode = "); Serial.println(message);
    }

    if (request->hasParam(PAR_NET_TYPE)) {
      message = request->getParam(PAR_NET_TYPE)->value();
      NewGenDataBuf[4] = message.toInt();
      // Serial.print("Net Type code = "); Serial.println(message);
    }

    if (request->hasParam(PARAM_WEEK_ST)) {
      NewWeekStart = request->getParam(PARAM_WEEK_ST)->value();
      TimeStr2bytes(NewWeekStart, &NewGenDataBuf[5]);
      // Serial.print("Week Start time = "); Serial.println(NewWeekStart);
    }

    if (request->hasParam(PARAM_WEEK_ED)) {
      NewWeekEnd = request->getParam(PARAM_WEEK_ED)->value();
      TimeStr2bytes(NewWeekEnd, &NewGenDataBuf[7]);
      // Serial.print("Week End time = "); Serial.println(message);
    }

    if (request->hasParam(PAR_WEEKED_ST)) {
      NewWeekendStart = request->getParam(PAR_WEEKED_ST)->value();
      TimeStr2bytes(NewWeekendStart, &NewGenDataBuf[9]);
      // Serial.print("Weekend Start time = "); Serial.println(NewWeekendStart);
    }

    if (request->hasParam(PAR_WEEKED_ED)) {
      NewWeekendEnd = request->getParam(PAR_WEEKED_ED)->value();
      TimeStr2bytes(NewWeekendEnd, &NewGenDataBuf[11]);
      // Serial.print("Weekend End time = "); Serial.println(message);
    }

    bool changed = false;
    for (uint8_t i = 0; i < 13; i++) {
      if (i == 3) continue;
      if (NewGenDataBuf[i] != GetGenData(i)) {
        changed = true;
        break;
      }
    }

    if (changed) {
      // update state variables to avoid delay in display refresh
      Imax = NewGenDataBuf[0];
      I_evse_max = NewGenDataBuf[1];
      switch (NewGenDataBuf[2]) {
        case 0:
          ChargeModeStr = "Eco Private";
          break;
        case 1:
          ChargeModeStr = "Max Private";
          break;
        case 4:
          ChargeModeStr = "Eco Open";
          break;
        case 5:
          ChargeModeStr = "Max Open";
          break;
        default:
          ChargeModeStr = "unknown";
      }
      uint8_t val = (3 & NewGenDataBuf[4]) >> 1;  // strange algo, copied from app code analysis
      switch (val) {
        case 0:
          ConnectionType = "Mono/Tri+N";
          break;
        case 1:  // added, as the above val calculation should lead to only 0 or 1
        case 3:
          ConnectionType = "Tri";
          break;
        default:
          ConnectionType = "unknown";
      }
      Week_Start = NewWeekStart;
      Week_End = NewWeekEnd;
      Weekend_Start = NewWeekendStart;
      Weekend_End = NewWeekendEnd;

      // and send command to charging station to start update process
      cmd_send_config_old();
    }

    sendHomePage(request);
  });


  // Send a GET request to <IP>/get?message=<message>
  server.on("/priveco", HTTP_GET, [](AsyncWebServerRequest* request) {
    String message;
    if ((strlen(username) > 0) && (strlen(userPwd) > 0) && (!request->authenticate(username, userPwd))) {
      return request->requestAuthentication();
    }

    if (request->hasParam(PARAM_USER)) {
      message = request->getParam(PARAM_USER)->value();
      uint8_t UserId = message.toInt();
      if (UserId > 0) {  
        SetUserCurrentId(UserId);
        cmd_Start_Charge_Eco();
        // Serial.print("Start charging in Eco mode for User Id "); Serial.println(UserId);
      }
    }
    sendHomePage(request);
  });


  // Send a GET request to <IP>/get?message=<message>
  server.on("/privmax", HTTP_GET, [](AsyncWebServerRequest* request) {
    String message;
    if ((strlen(username) > 0) && (strlen(userPwd) > 0) && (!request->authenticate(username, userPwd))) {
      return request->requestAuthentication();
    }

    if (request->hasParam(PARAM_USER)) {
      message = request->getParam(PARAM_USER)->value();
      uint8_t UserId = message.toInt();
      if (UserId > 0) {  
        SetUserCurrentId(UserId);
        cmd_Start_Charge_Max();
        // Serial.print("Start charging in Max mode for User Id "); Serial.println(UserId);
      }
    }
    sendHomePage(request);
  });


  // Send a GET request to <IP>/get?message=<message>
  server.on("/userlist", HTTP_GET, [](AsyncWebServerRequest* request) {
    String message;
    char parId[8];
    if ((strlen(username) > 0) && (strlen(userPwd) > 0) && (!request->authenticate(username, userPwd))) {
      return request->requestAuthentication();
    }

    for (uint8_t i = 1; i <= MAX_PRIV_USERS; i++) {
      sprintf(parId, "name%02d", i);
      if (request->hasParam(parId)) {
        message = request->getParam(parId)->value();
        NewUname[i] = message;
      }
    }
    UpdateUserList();
    request->send_P(200, "text/html", user_html, processor_user);
  });


  server.onNotFound(notFound);
  server.begin();
}


/*
 * Initialization of Web server
 * for configuration
 *
 */
void ConfigWebServer_setup() {
  server.on("/", HTTP_GET, [](AsyncWebServerRequest* request) {
    request->send_P(200, "text/html", config_html, processor_config);
  });

  server.on("/", HTTP_GET, [](AsyncWebServerRequest* request) {
    request->send_P(200, "text/html", reboot_html, processor_reboot);
  });

  // Send a GET request to <IP>/get?message=<message>
  server.on("/get", HTTP_GET, [](AsyncWebServerRequest* request) {
    String message;
    IPmode = false;  // default value

    if (request->hasParam(PARAM_PN0)) {
      message = request->getParam(PARAM_PN0)->value();
      ModelNr0 = message;
      // Serial.print("PN0 = "); Serial.println(message);
    }

    if (request->hasParam(PARAM_PN1)) {
      message = request->getParam(PARAM_PN1)->value();
      ModelNr1 = message;
      // Serial.print("PN1 = "); Serial.println(message);
    }

    if (request->hasParam(PARAM_SN0)) {
      message = request->getParam(PARAM_SN0)->value();
      SerialNr0 = message;
      // Serial.print("SN0 = "); Serial.println(message);
    }

    if (request->hasParam(PARAM_SN1)) {
      message = request->getParam(PARAM_SN1)->value();
      SerialNr1 = message;
      // Serial.print("SN1 = "); Serial.println(message);
    }

    if (request->hasParam(PARAM_SN2)) {
      message = request->getParam(PARAM_SN2)->value();
      SerialNr2 = message;
      // Serial.print("SN2 = "); Serial.println(message);
    }

    if (request->hasParam(PARAM_HOSTNAME)) {
      message = request->getParam(PARAM_HOSTNAME)->value();
      hostname = message;
      // Serial.print("hostname = "); Serial.println(message);
    }

    if (request->hasParam(PARAM_SSID)) {
      message = request->getParam(PARAM_SSID)->value();
      ssid = message;
      // Serial.print("SSID = "); Serial.println(message);
    }

    if (request->hasParam(PARAM_WIFIPASS)) {
      message = request->getParam(PARAM_WIFIPASS)->value();
      wifiPwd = message;
      // Serial.print("WiFi pwd = "); Serial.println(message);
    }

    if (request->hasParam(PARAM_SET_USER)) {
      message = request->getParam(PARAM_SET_USER)->value();
      if (message.length() < sizeof(username)) {  // protect against overflow
        message.toCharArray(username, sizeof(username));
      } else {
        username[0] = '\0';
      }
      // Serial.print("user = "); Serial.println(message);
    }

    if (request->hasParam(PARAM_SET_USERPASS)) {
      message = request->getParam(PARAM_SET_USERPASS)->value();
      if (message.length() < sizeof(userPwd)) {  // protect against overflow
        message.toCharArray(userPwd, sizeof(userPwd));
      } else {
        userPwd[0] = '\0';
      }
      // Serial.print("user pwd = "); Serial.println(message);
    }

    // TODO : handle fixed IP parameters only if PARAM_FIXEDIP == 1
    if (request->hasParam(PARAM_FIXEDIP)) {
      message = request->getParam(PARAM_FIXEDIP)->value();
      if (message.toInt() > 0) {
        IPmode = true;
      }
      // Serial.print("fixed IP = "); Serial.println(message);
    }

    if (request->hasParam(PARAM_IPADDRESS)) {
      message = request->getParam(PARAM_IPADDRESS)->value();
      IPaddr = message;
      // Serial.print("IP address = "); Serial.println(message);
    }

    if (request->hasParam(PARAM_GWADDRESS)) {
      message = request->getParam(PARAM_GWADDRESS)->value();
      GWaddr = message;
      // Serial.print("GW address = "); Serial.println(message);
    }

    if (request->hasParam(PARAM_NETMASK)) {
      message = request->getParam(PARAM_NETMASK)->value();
      Subnet = message;
      // Serial.print("subnet mask = "); Serial.println(message);
    }

    WebConfig = true;
    request->send_P(200, "text/html", reboot_html, processor_reboot);
  });

  server.onNotFound(notFound);
  server.begin();
}


//-------------------------- end of file ----------------------------------------------------------
