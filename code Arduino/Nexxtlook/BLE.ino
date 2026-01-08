#include <sys/_stdint.h>
/*
 *  BLE functions
 *
 *  The NimBLE library is selected to allow connection with 
 *  the Powerdale Home Nexxtender
 *
 *  references: 
 *    https://github.com/h2zero/NimBLE-Arduino
 *    https://www.arduino.cc/reference/en/libraries/nimble-arduino/
 *
 *
 */


static NimBLEAdvertisedDevice* myDevice;
static NimBLEClient* pClient;

// forward declaration
void DataAnalyser(uint8_t key, uint8_t* pData, uint8_t length);


/**
 * 
 */
static void notifyCallback(
  NimBLERemoteCharacteristic* pBLERemoteCharacteristic,
  uint8_t* pData,
  size_t length,
  bool isNotify) {

  String uuid = String(pBLERemoteCharacteristic->getUUID().toString().c_str());
  String id = uuid.substring(uuid.length() - 2);

  uint8_t key = str2byte(id);
  DataAnalyser(key, pData, length);
}



/*
 *  Read characteristic 
 *
 *
 */
NimBLEAttValue ReadCharacteristic(char service[], char characteristic[], bool callback, bool verbose) {
  NimBLEAttValue value = NimBLEAttValue(NULL, 0, 0);  // null constructor

  // Obtain a reference to the service we are after in the remote BLE server.
  NimBLERemoteService* pRemoteService = pClient->getService(service);
  if (pRemoteService == nullptr) {
    disconnectFromServer() ;
    if (verbose) {
      Serial.print("Failed to find service UUID: ");
      Serial.println(service);
    }
  }
  // Obtain a reference to the characteristic in the service of the remote BLE server.
  NimBLERemoteCharacteristic* pRemoteCharacteristic = pRemoteService->getCharacteristic(characteristic);
  if (pRemoteCharacteristic == nullptr) {
    disconnectFromServer() ;
    if (verbose) {
      Serial.print("Failed to find characteristic UUID: ");
      Serial.println(characteristic);
    }
    return value;
  }
  if (verbose) { Serial.println(" - Found characteristic"); }

  if (!callback) {
    // Read the value of the characteristic.
    if (pRemoteCharacteristic->canRead()) {
      value = pRemoteCharacteristic->readValue();
    }
  }

  // Register callback for notification
  if (callback) {
    if (pRemoteCharacteristic->canNotify()) {
      pRemoteCharacteristic->registerForNotify(notifyCallback);
      if (verbose) {
        Serial.println(" - call back registered");
      }
    }
  }
  return value;
}


/*
 *  Write characteristic 
 *
 *
 */
void WriteCharacteristic(char service[], char characteristic[], const uint8_t* data, size_t len, bool verbose) {
  // Obtain a reference to the service we are after in the remote BLE server.
  NimBLERemoteService* pRemoteService = pClient->getService(service);
  if (pRemoteService == nullptr) {
    disconnectFromServer() ;
    if (verbose) {
      Serial.print("Failed to find service UUID: ");
      Serial.println(service);
    }
  }
  // Obtain a reference to the characteristic in the service of the remote BLE server.
  NimBLERemoteCharacteristic* pRemoteCharacteristic = pRemoteService->getCharacteristic(characteristic);
  if (pRemoteCharacteristic == nullptr) {
    disconnectFromServer() ;
    if (verbose) {
      Serial.print("Failed to find characteristic UUID: ");
      Serial.println(characteristic);
    }
  }
  if (pRemoteCharacteristic->canWrite()) {
    bool success = pRemoteCharacteristic->writeValue(data, len, true);
    if (verbose) {
      if (success) {
        Serial.print("Wrote new value to: ");
        Serial.println(characteristic);
      } else {
        disconnectFromServer() ;
        Serial.print("Failed to write to: ");
        Serial.println(characteristic);
      }
    }
  } else {
    disconnectFromServer() ;
    if (verbose) {
      Serial.print("Can not write to characteristic UUID: ");
      Serial.println(characteristic);
    }
  }
}


/**
 * Scan for BLE servers and find the first one that advertises the service we are looking for.
 *
 */
/**
   * Called for each advertising BLE server.
   * Only a reference to the advertised device is passed now
   */

class MyAdvertisedDeviceCallbacks : public NimBLEAdvertisedDeviceCallbacks {
  void onResult(NimBLEAdvertisedDevice* advertisedDevice) {
    // Serial.print("BLE Advertised Device found: ");
    // Serial.println(advertisedDevice->toString().c_str());

    // We have found a device, let's check the name
    String DevName = String(advertisedDevice->getName().c_str());
    if (DevName.equalsIgnoreCase(DEVICE_NAME)) {
      advertisedDevice->getScan()->stop();
      Serial.print("Found device!  address: ");
      Serial.println(advertisedDevice->getAddress().toString().c_str());

      NimBLEDevice::getScan()->stop();
      myDevice = advertisedDevice;  // Just save the reference now
      doConnect = true;
      doScan = true;

    }  // Found our server
  }    // onResult
};     // MyAdvertisedDeviceCallbacks


/*  None of these are required as they will 
 *  be handled by the library with defaults. 
 *  customized functions kept here                  
 */
class MyClientCallback : public NimBLEClientCallbacks {
  void onConnect(NimBLEClient* pclient) {
    //Serial.println("Connected (callback)");   
  }

  void onDisconnect(NimBLEClient* pclient) {
    //Serial.println("Disconnected (callback)");
    connected = false;
  }
  uint32_t onPassKeyRequest() {
    //Serial.println("Client Passkey Request");
    uint32_t PIN  = GetPINcode();
    return PIN;
  }

  /** Pairing process complete, we can check the results in ble_gap_conn_desc */
  void onAuthenticationComplete(ble_gap_conn_desc* desc) {
    if (!desc->sec_state.encrypted) {
      //Serial.println("Encrypt connection failed - disconnecting");
      disconnectFromServer() ;
      return;
    } else {
      //Serial.println("Encrypted connection (callback)");
    }
    
  };
};


/**
 *  BLE connection so server
 */
bool connectToServer() {
  // Serial.print("Forming a connection to ");
  // Serial.println(myDevice->getAddress().toString().c_str());

  pClient = NimBLEDevice::createClient();
  //Serial.println(" - Created client");

  pClient->setClientCallbacks(new MyClientCallback());

  // Connect to the remove BLE Server.
  if (pClient->connect(myDevice)) {
    // Serial.println(" - Connected to server");
    pClient->secureConnection();
    // Serial.println(" - Secured connection");

    // test read access
    NimBLEAttValue value = ReadCharacteristic(device_information_serviceUUID, model_number_charUUID, false, false);
    if (value.length() == 0) {
      return false;
    }
    // Serial.print(" - Test read characteristic- value: ");
    // Serial.println(value.c_str());

    connected = true;
    return true;
  } else {
    return false ;
  }
}

void disconnectFromServer() {
  connected = false ;
  pClient->disconnect() ;
}

/*
 *  Setup BLE connection
 *
 */
void BLE_setup() {
  NimBLEDevice::init("");

  /** 2 different ways to set security - both calls achieve the same result.
     *  parameters: 
     *  bonding, man in the middle protection, secure connection 
     *  Note: false secure connection ==> legacy pairing
     *
     */
  NimBLEDevice::setSecurityAuth(true, false, true);
  //NimBLEDevice::setSecurityAuth(false, false, false);
  //NimBLEDevice::setSecurityAuth(/*BLE_SM_PAIR_AUTHREQ_BOND | BLE_SM_PAIR_AUTHREQ_MITM |*/ BLE_SM_PAIR_AUTHREQ_SC);
  NimBLEDevice::setSecurityIOCap(BLE_HS_IO_KEYBOARD_DISPLAY);

  // Retrieve a Scanner and set the callback we want to use to be informed when we
  // have detected a new device.  Specify that we want active scanning and start the
  // scan to run for 5 seconds.
  NimBLEScan* pBLEScan = NimBLEDevice::getScan();
  pBLEScan->setAdvertisedDeviceCallbacks(new MyAdvertisedDeviceCallbacks());
  pBLEScan->setInterval(1349);
  pBLEScan->setWindow(449);
  pBLEScan->setActiveScan(true);
  //pBLEScan->start(5, false);
  pBLEScan->start(20); // scan without time limit
}





//-------------------------- end of file ----------------------------------------------------------
