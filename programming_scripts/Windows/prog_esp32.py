#!/usr/bin/env python3
# coding: utf-8

"""
Upload binary code and set configuration file

    v 1.0 initial release - MD - 08/08/6024
    v 1.1 updated to config hw key only and trace exchange

"""

import os
import sys
import os.path
import subprocess
import time
import re
import serial
import serial.tools.list_ports



# global variables
serport = 'COM7' # default value
hwkey = r'..\distcode\key.json'
param = 'param.json'
dist_dir = r'..\distcode'

        
def do_setconfig(fname):
    # retrieve complete parameters
    file = open(fname, 'r')
    param = file.readline()        
    # print(param)

    while True:
        data = ser.readline()
        msg = data.decode('ascii')
        msg = msg.rstrip()
        print(msg)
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
        
    # erase esp32 flash memory
    cmd  = 'esptool --chip esp32 erase_flash' 
    result = subprocess.run(cmd, cwd=dist_dir, shell=True)   

    # upload code to device
    cmd  = 'esptool --chip esp32 --port "' + serport + '" --baud 921600 '
    cmd += '--before default_reset --after hard_reset write_flash  -z --flash_mode keep --flash_freq keep '
    cmd += '--flash_size keep 0x1000 "Nexxtlook.ino.bootloader.bin" 0x8000 "Nexxtlook.ino.partitions.bin" '
    cmd += '0xe000 boot_app0.bin 0x10000 Nexxtlook.ino.bin'
    #result = subprocess.run(cmd, cwd=dist_dir, shell=True, capture_output=True, text=True)
    result = subprocess.run(cmd, cwd=dist_dir, shell=True)

    time.sleep(3)

    try :
        ser = serial.Serial(serport, 115200, timeout=3)
    except:
        print ('failed to open port %s' % serport)
        sys.exit()
        
    count = 4
    while count > 0 :
        resp = ser.readline()
        try : 
            msgresp = resp.decode('ascii')
        except :
            continue
        msgresp = msgresp.rstrip()
        if re.search(r'task_wdt', msgresp) :
            continue
        print(msgresp)
        count = count -1

    # set hw key
    print("Send hw key")
    do_setconfig(hwkey)

     # set configuration
    # print("Send parameters")
    # do_setconfig(param)
       
    ser.close()

#-------------------- end of file -----------------------------------------
