
"""
   script to upload Arduino sketch code
   to ESP32 module using Arduino cli
   and set the hw lock key
   
   v 1.0  - 12/08/2024 initial release (by MD)
"""

import sys
import os
import re
import serial
import serial.tools.list_ports
import subprocess

sketch = "Nexxtlook"
fqbn = "esp32:esp32:esp32da"
arduino_dir = r'..\Arduino'
device = 'COM7' # default value
hwkey = 'key.json'


def do_setconfig(fname):
    # retrieve complete parameters
    file = open(fname, 'r')
    param = file.readline()        
    # print(param)

    while True:
        data = ser.readline()
        data = data.rstrip()
        msg = data.decode('ascii')
        if re.search(r'config?', msg) :
            ser.write(param.encode('ascii'))
            ser.write(b'\r\n')

            # to allow to visualize response in terminal
            count = 8
            while count > 0 :
                count = count -1
                resp = ser.readline()
                msgresp = resp.decode('ascii')
                msgresp = msgresp.rstrip()
                print(msgresp)
            return


# start main loop
if __name__ == '__main__':
    # retrieve port number based on USB chip description
    ports = serial.tools.list_ports.grep("CP210")
    for p in ports:
        serport = p.device
        break

    cmd = "arduino-cli upload -p " + serport + " -b " + fqbn + " " + sketch

    result = subprocess.run(cmd, cwd=arduino_dir, shell=True)

    try :
        ser = serial.Serial(serport, 115200, timeout=3)
    except:
        print ('failed to open port %s' % serport)
        sys.exit()

    # set hw key
    print("Send hw key")
    do_setconfig(hwkey)


#-------------------- end of file -----------------------------------------





