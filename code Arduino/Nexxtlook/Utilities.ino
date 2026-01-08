/*
 *  Utilities
 *
 *  Notes : 
 *  - the PIN code calculation was translated from Python with the help of
 *    https://www.codeconvert.ai/python-to-c++-converter
 *    and manually adjusted to use Arduino libraries
 *  - helper functions have been copied from nexxtender.h in the Nexxtender project on GitHub
 *    author : Geert Meersman (https://github.com/geertmeersman/nexxtender)
 *  - due to compilation errors of the jsonlib (https://github.com/wyolum/jsonlib/tree/master)
 *    (missing important functions). Its source code has been copied here.
 * 
 *
 */


uint8_t str2byte(String s) {
  s.toLowerCase();
  char c = s.charAt(0);
  uint8_t val = (c <= '9' ? c - '0' : (c - 'a') + 10) << 4;
  c = s.charAt(1);
  val += (c <= '9' ? c - '0' : (c - 'a') + 10);
  return val;
}


void IPaddr2bytes(String IP, uint8_t* IPval) {
  uint8_t pos1 = 0;
  uint8_t pos2 = IP.indexOf('.');
  String buf = "";

  for (uint8_t i = 0; i < 4; i++) {
    buf = IP.substring(pos1, pos2);
    IPval[i] = buf.toInt();
    pos1 = pos2 + 1;
    pos2 = IP.indexOf('.', pos1);
  }
}


void TimeStr2bytes(String t, uint8_t* buf) {
  uint8_t pos = t.indexOf(':');
  uint16_t h = t.substring(0, pos).toInt();
  uint16_t m = t.substring(pos + 1).toInt();
  uint16_t mm = 60 * h + m;
  buf[0] = mm & 0x00FF ;
  buf[1] = (mm >> 8) & 0x00FF ;
}



//====================== PIN code calculation ==========================================================


uint32_t gen_pin(byte input[], byte input_size) {
    // REMOVED
}

uint32_t calc_default_pin(String sMN0, String sMN1, String sSN0, String sSN1) {
    // REMOVED
}

//====================== Helper functions ==========================================================
// functions adapted from nexxtender.h
uint32_t getInt(uint8_t* x, int i) {
  return (uint32_t(x[i + 3]) << 24) | (uint32_t(x[i + 2]) << 16) | (uint32_t(x[i + 1]) << 8) | uint32_t(x[i]);
}

int16_t getByte(uint8_t* x, int i) {
  return x[i] & 0xFF;
}

int16_t getShort(uint8_t* x, int i) {
  return (int16_t(x[i + 1]) << 8) | int16_t(x[i]);
}

int8_t getInt8(uint8_t* x, int i) {
  uint8_t byte = x[i];
  if (byte & 0x80) {
    return static_cast<int8_t>(byte) | 0xFF00;
  } else {
    return static_cast<int8_t>(byte);
  }
}

uint16_t crc16(uint8_t* data, size_t length) {
  uint16_t crc = 0xFFFF;
  const uint16_t polynomial = 0xA001;

  for (size_t i = 0; i < length; ++i) {
    crc ^= static_cast<uint16_t>(data[i]);
    for (size_t j = 0; j < 8; ++j) {
      if ((crc & 0x0001) != 0) {
        crc = (crc >> 1) ^ polynomial;
      } else {
        crc >>= 1;
      }
    }
  }
  return crc;
}

void add_crc_to_data(uint8_t* data, size_t length) {
  // Calculate CRC for the original data excluding the last two bytes
  uint16_t crc = crc16(data, length - 2);

  // Add the CRC to the end of the data array
  data[length - 2] = crc & 0xFF;         // LSB of CRC
  data[length - 1] = (crc >> 8) & 0xFF;  // MSB of CRC
}

bool check_crc(uint8_t* data, size_t length) {
  // Calculate CRC for the original data excluding the last two bytes
  uint16_t calculated_crc = crc16(data, length - 2);

  // Extract the CRC bytes from the data array
  uint16_t received_crc = (data[length - 1] << 8) | data[length - 2];

  // Compare the calculated CRC with the received CRC
  return calculated_crc == received_crc;
}

String getTimeString(int minutes) {
  char time_string[20];
  //minutes += 60; // add 1 hour due to timezone
  int hours = minutes / 60;
  int remaining_minutes = minutes % 60;
  sprintf(time_string, "%02d:%02d", hours, remaining_minutes);
  return String(time_string);
}

//====================== JSON functions ==========================================================
// remove all white space from the json string... preserving strings
String jsonRemoveWhiteSpace(const String& json) {
  int i = 0;
  int cursor = 0;
  int quote_count = 0;
  String out = String();
  char out_chars[json.length() + 1];

  for (i = 0; i < json.length(); i++) {
    if (json[i] == ' ' || json[i] == '\n' || json[i] == '\t' || json[i] == '\r') {
      if (quote_count % 2) {  // inside a string
        out_chars[cursor++] = json[i];
      } else {  // outside a string!
      }
    } else {
      if (json[i] == 34) {  // ascii dounble quote
        //check for escaped quote
        if (i > 0 && json[i - 1] == '\\') {
          //escaped!
        } else {  // not escaped
          quote_count++;
        }
      }
      out_chars[cursor++] = json[i];
    }
  }
  out_chars[cursor] = 0;
  out = String(out_chars);
  return out;
}


String jsonIndexList(const String& json, int idx) {
  int count = 1;  // number of braces seen { = +1 } = -1
  int i = 1;
  int item_idx = 0;
  int start = i;
  int stop = json.length() - 1;

  while (i < json.length() && count > 0) {
    if (json.charAt(i) == ']' or json.charAt(i) == '}') {
      count--;
    }
    if (json.charAt(i) == '{' or json.charAt(i) == '[') {
      count++;
    }
    if (count == 1 && json.charAt(i) == ',' && item_idx == idx) {
      //item separator!
      stop = i;
      return json.substring(start, stop);
    }
    if (count == 1 && json.charAt(i) == ']' && item_idx == idx) {
      stop = i + 1;
      return json.substring(start, stop);
    }
    if (count == 1 && json.charAt(i) == ',') {
      item_idx++;
      start = i + 1;
    }
    i++;
  }
  return json.substring(start, stop);
}

// return a sub-json struct
String jsonExtract(const String& json, const String& nameArg) {
  char next;
  int start = 0, stop = 0;
  static const size_t npos = -1;
  const String QUOTE = "\"";

  String name = QUOTE + nameArg + QUOTE;
  if (json.indexOf(name) == npos) return json.substring(0, 0);
  start = json.indexOf(name) + name.length() + 1;
  next = json.charAt(start);

  while (start < json.length() && next == ' ') {  // filters blanks before value if there
    start++;
    next = json.charAt(start);
  }

  if (next == '\"') {
    //Serial.println(".. a string");
    start = start + 1;
    stop = json.indexOf('"', start);
  } else if (next == '[') {
    //Serial.println(".. a list");
    int count = 1;
    int i = start;
    while (count > 0 && i++ < json.length()) {
      if (json.charAt(i) == ']') {
        count--;
      } else if (json.charAt(i) == '[') {
        count++;
      }
    }
    stop = i + 1;
  } else if (next == '{') {
    //Serial.println(".. a struct");
    int count = 1;
    int i = start;
    while (count > 0 && i++ < json.length()) {
      if (json.charAt(i) == '}') {
        count--;
      } else if (json.charAt(i) == '{') {
        count++;
      }
    }
    stop = i + 1;
  } else if (next == 't') {
    //Serial.println("... a boolean true");
    int i = start;

    while (i++ < json.length()) {
      if (json.charAt(i) == 't' && json.charAt(i + 1) == 'r' && json.charAt(i + 2) == 'u' && json.charAt(i + 3) == 'e') {
        stop = i + 3;
        break;
      } else if (json.charAt(i) == ',' || json.charAt(i) == '}' || json.charAt(i) == ']' || json.charAt(i) == ']') {
        stop = i;
        break;
      }
    }
  } else if (next == 'f') {
    //Serial.println("... a boolean false");
    int i = start;

    if (json.charAt(i) == 'f' && json.charAt(i + 1) == 'a' && json.charAt(i + 2) == 'l' && json.charAt(i + 3) == 's' && json.charAt(i + 4) == 'e') {
      stop = i + 4;
    } else {
      stop = i;
    }
  } else if (next == 'n') {
    //Serial.println("... a null");
    int i = start;
    if (json.charAt(i) == 'n' && json.charAt(i + 1) == 'u' && json.charAt(i + 2) == 'l' && json.charAt(i + 3) == 'l') {
      stop = i + 3;
    } else {
      stop = i;
    }
  } else if (next == '.' || next == '-' || ('0' <= next && next <= '9')) {
    //Serial.println(".. a number");
    int i = start;
    while (i++ < json.length() && (json.charAt(i) == '.' || ('0' <= json.charAt(i) && json.charAt(i) <= '9'))) {
    }
    stop = i;
  }
  return json.substring(start, stop);
}


//-------------------------------------------- end of file ----------------------------------------------------------
