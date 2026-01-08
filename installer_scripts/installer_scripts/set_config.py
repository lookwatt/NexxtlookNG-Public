# coding: utf-8

"""
Define configuration file

v1   MD 2024-06-26
v2   MD 2024-07-04  improve error control and split features
v2.1 MD 2024-07-11  do not restart MAC address search if a valid address
                    is available in the JSON parameters file
v3   MD 2024-07-17  added language selection and translated UI
                    added additional configuration parameters
v4   MD 2024-07-21  new version adapted to Arduino based project

"""

import os
import sys
import os.path
import string
import tkinter as tk
from tkinter import *
from tkinter import messagebox
from tkinter import filedialog
import json
import re
#import subprocess
import serial
import serial.tools.list_ports


# global variables
serport = 'COM7' # default value
param_def = 'param_template.json'
custom_param = 'param.json'
config = {}
param = {}
root = Tk()
frame = Frame(root)
locale = 'en' 
txt = {}
lang = StringVar(root, 'en')
PN0 = StringVar()
PN1 = StringVar()
SN0 = StringVar()
SN1 = StringVar()
SN2 = StringVar()
username = StringVar()
password = StringVar() 
ssid = StringVar()
wifipass = StringVar()
hostname = StringVar()
IPmode = IntVar()
IPaddr = StringVar()
GWaddr = StringVar()
Subnet = StringVar()


def NL_ui():
    global locale
    locale = 'nl'
    language_sel()


def FR_ui():
    global locale
    locale = 'fr'
    language_sel()


def EN_ui():
    global locale
    locale = 'en'
    language_sel()


def language_sel() :
    global locale
    init_ui()
    frame.destroy()
    config_window()


def init_ui():
    global locale
    global txt
    if 'fr' in locale :
        ui_f = 'ui_fr.json'
    elif 'nl' in locale :
        ui_f = 'ui_nl.json'
    else :
        ui_f = 'ui_en.json'        
    with open(ui_f, 'r', encoding='utf8') as f :
        txt = json.load(f)


def SetIPmode():
    if IPmode.get() :
        SetIPaddr.config(state="normal")
        SetGWaddr.config(state="normal")
        SetMask.config(state="normal")
    else :
        SetIPaddr.config(state="disabled")
        SetGWaddr.config(state="disabled")
        SetMask.config(state="disabled")

        
def clear_content():
    PN0.set('')
    PN1.set('')
    SN0.set('')
    SN1.set('')
    SN2.set('')
    username.set('')
    password.set('')
    ssid.set('')
    wifipass.set('')
    hostname.set('')
    IPmode.set(0)
    IPaddr.set('')
    GWaddr.set('')
    Subnet.set('')
    


def init_from_file(filename) :
    global param
    with open(filename, 'r') as file:
        param = json.load(file)
        clear_content()
        PN0.set(param['PN0'])
        PN1.set(param['PN1'])
        SN0.set(param['SN0'])
        SN1.set(param['SN1'])
        SN2.set(param['SN2'])
        username.set(param['username'])
        password.set(param['admin_pass'])
        ssid.set(param['ssid'])
        wifipass.set(param['wifi_pass'])
        hostname.set(param['hostname'])
        IPmode.set(param['IPmode'])
        IPaddr.set(param['IPaddr'])
        GWaddr.set(param['GWaddr'])
        Subnet.set(param['Subnet'])
        

        
def open_file_dialog():
    file_path = filedialog.askopenfilename(title=txt['File_Select'], filetypes=[(txt['File_Type'], "*.json"), (txt['File_All'], "*.*")])
    if file_path:
        init_from_file(file_path)
    SetIPmode()


def validate():
    global param
    global frame

    IPregex = r"^((25[0-5]|2[0-4][0-9]|1[0-9][0-9]|[1-9]?[0-9])\.){3}(25[0-5]|2[0-4][0-9]|1[0-9][0-9]|[1-9]?[0-9])$"

    host = hostname.get()
    user = username.get()
    passwd = password.get()
    mode = IPmode.get()
    ip = IPaddr.get()
    gw = GWaddr.get()
    mask = Subnet.get()

    SerialNr = PN0.get() + "-" + PN1.get() + "-" + SN0.get() + "-" + SN1.get() + "-" + SN2.get()
    SNmatch = re.search(r'\d{5}-\w\w-\d{4}-\d{5}-\w\w', SerialNr)
    if SNmatch is None:
        messagebox.showerror(txt['Error_PN_SN'], txt['Error_PNSN_Msg'])
        return

    if (re.search(r'[^a-zA-Z0-9]', host)) or (len(host) < 2):
        messagebox.showerror(txt['Error_hostname'], txt['Error_host_Msg'])    
        return

    if re.search(r"[^a-zA-Z0-9]", user) :
        messagebox.showerror(txt['Error_Username'], txt['Error_user_Msg'])    
        return
    
    if re.search(r'[^a-zA-Z0-9]', passwd) :
        messagebox.showerror(txt['Error_Passwd'], txt['Error_Pwd_Msg1'])    
        return 
    
##    if len(passwd) < 8 :
##        messagebox.showerror(txt['Error_Pwd_Title'], txt['Error_Pwd_Msg2'])    
##        return

    if mode :
        if not (re.search(IPregex, ip)): 
            messagebox.showerror(txt['Error_node_IP'], txt['Invalid_IP_Msg']) 
            return
        if not (re.search(IPregex, gw)): 
            messagebox.showerror(txt['Error_GW_IP'], txt['Invalid_IP_Msg']) 
            return
        if not (re.search(IPregex, mask)): 
            messagebox.showerror(txt['Error_mask'], txt['Invalid_IP_Msg']) 
            return

    param['locale'] = locale
    param['PN0'] = PN0.get()
    param['PN1'] = PN1.get()
    param['SN0'] = SN0.get()
    param['SN1'] = SN1.get()
    param['SN2'] = SN2.get()
    param['hostname'] = host
    param['username'] = user
    param['admin_pass'] = passwd
    param['ssid'] = ssid.get()
    param['wifi_pass'] = wifipass.get()
    param['IPmode'] = mode
    param['IPaddr'] = ip
    param['GWaddr'] = gw
    param['Subnet'] = mask

    with open(custom_param, 'w') as file:
        json.dump(param, file)
    frame.destroy()
    prog_window()


def do_upload():
    global serport
    # retrieve complete parameters
    file = open(custom_param, 'r')
    param = file.readline()        
    print(param)
    
    # retrieve port number based on USB chip description
    ports = serial.tools.list_ports.grep("CP210x")
    for p in ports:
        serport = p.device
        break

    try :
        ser = serial.Serial(serport, 115200, timeout=3)
    except:
        print ('failed to open port %s' % serport)
        sys.exit()

    while True:
        data = ser.readline()
        data = data.rstrip()
        msg = data.decode('ascii')
        if re.search(r'config?', msg) :
            ser.write(param.encode('ascii'))
            ser.write(b'\r\n')

            # to allow to visualize response in terminal
            count = 5
            while count > 0 :
                count = count -1
                resp = ser.readline()
                msgresp = resp.decode('ascii')
                print(msgresp)
                
            messagebox.showinfo(txt['Info_Prog_Title'], txt['Info_Prog_Msg'])
            ser.close()
            return


def config_window():
    global frame
    global SetIPaddr
    global SetGWaddr
    global SetMask

    root.geometry("450x450")
    root.resizable(width=False, height=False)
    root.title(txt['AppTitle'])
    menubar = Menu(root)
    menubar.add_command(label=txt['Lbl_New'], command=init_from_file(param_def))
    menubar.add_command(label=txt['Lbl_Open'], command=open_file_dialog)
    for i in range(13):
        menubar.add_separator()
    menubar.add_command(label="NL", command=NL_ui)
    menubar.add_command(label="FR", command=FR_ui)
    menubar.add_command(label="EN", command=EN_ui)
    menubar.add_command(label=txt['Lbl_Quit'], command=root.destroy)
    root.config(menu=menubar)
    
    frame = Frame(root, width=430, height=420)
    frame.pack()
    Label(frame, text=txt['Lbl_PN_SN'], anchor="e", padx=10, pady=10).grid(sticky = E, row=0, column=0)
    Entry(frame, textvariable=PN0, width=7).grid(sticky = W, row=0, column=1)
    Label(frame, text="-", padx=2, pady=5).grid(row=0, column=2)
    Entry(frame, textvariable=PN1, width=3).grid(sticky = W, row=0, column=3)
    Label(frame, text=" SN", padx=2, pady=5).grid(sticky = W, row=0, column=4)
    Entry(frame, textvariable=SN0, width=5).grid(sticky = W, row=0, column=5)
    Label(frame, text="-", padx=2, pady=5).grid(row=0, column=6)
    Entry(frame, textvariable=SN1, width=7).grid(sticky = W, row=0, column=7)
    Label(frame, text="-", padx=2, pady=5).grid(row=0, column=8)
    Entry(frame, textvariable=SN2, width=3).grid(sticky = W, row=0, column=9)

    Label(frame, text=txt['Lbl_hostname'],justify = RIGHT, anchor="e", padx=10, pady=5).grid(sticky = E, row=1, column=0)
    Entry(frame, textvariable=hostname, width=20).grid(sticky = W, row=1, column=1, columnspan = 5)
    
    Label(frame, text=txt['Lbl_SSID'],justify = RIGHT, anchor="e", padx=10, pady=5).grid(sticky = E, row=2, column=0)
    Entry(frame, textvariable=ssid, width=20).grid(sticky = W, row=2, column=1, columnspan = 5)

    Label(frame, text=txt['Lbl_WiFi_pwd'],justify = RIGHT, anchor="e", padx=10, pady=5).grid(sticky = E, row=3, column=0)
    Entry(frame, textvariable=wifipass, width=20).grid(sticky = W, row=3, column=1, columnspan = 5)
    Label(frame, text="", padx=10, pady=5).grid(sticky = E, row=4, column=0)   # blank line

    Label(frame, text=txt['Lbl_options'], justify = LEFT, anchor="e", padx=10, pady=5).grid(sticky = W, row=5, column=0, columnspan = 9)
    Label(frame, text=txt['Lbl_User'], justify = RIGHT, anchor="e", padx=10, pady=5).grid(sticky = E, row=6, column=0)
    Entry(frame, textvariable=username, width=20).grid(sticky = W, row=6, column=1, columnspan = 5)
    Label(frame, text=txt['Lbl_User_pwd'], justify = RIGHT, anchor="e", padx=10, pady=5).grid(sticky = E, row=7, column=0)
    Entry(frame, textvariable=password, width=20).grid(sticky = W, row=7, column=1, columnspan = 5)
        
    #Label(frame, text="", padx=10, pady=5).grid(sticky = E, row=8, column=0)   # blank line
    Checkbutton(frame, text=txt['IPmode'],variable=IPmode, onvalue=1, offvalue=0, command=SetIPmode).grid(sticky = W, row=9, column=0, columnspan = 7)
    Label(frame, text=txt['IP_address'],justify = RIGHT, anchor="e", padx=10, pady=3).grid(sticky = E, row=10, column=0, columnspan = 3)
    Label(frame, text=txt['GW_address'],justify = RIGHT, anchor="e", padx=10, pady=3).grid(sticky = E, row=11, column=0, columnspan = 3)
    Label(frame, text=txt['Mask'],justify = RIGHT, anchor="e", padx=10, pady=3).grid(sticky = E, row=12, column=0, columnspan = 3)
    Label(frame, text="", padx=10, pady=5).grid(sticky = E, row=13, column=0)   # blank line  
    SetIPaddr = Entry(frame, textvariable=IPaddr, state="disabled", width=15)
    SetIPaddr.grid(sticky = W, row=10, column=3, columnspan = 4)
    SetGWaddr = Entry(frame, textvariable=GWaddr, state="disabled", width=15)
    SetGWaddr.grid(sticky = W, row=11, column=3, columnspan = 4)
    SetMask = Entry(frame, textvariable=Subnet, state="disabled", width=15)
    SetMask.grid(sticky = W, row=12, column=3, columnspan = 4)

    btn = Button(frame, text=txt['Btn_Validate'], command=validate).grid(sticky = E, row=14, column=5, columnspan = 4)
    frame.tkraise()



def prog_window():   
    root.title(txt['SendParamTitle'])
    menubar = Menu(root)
    menubar.add_command(label=txt['Lbl_Quit'], command=root.destroy)
    root.config(menu=menubar)
    
    frame = Frame(root, width=350, height=400)
    frame.pack()
    info1 = Label(frame, text=txt['Lbl_Param_Info1'],justify = LEFT, pady=5)
    info1.pack()
    info2 = Label(frame, text=txt['Lbl_Param_Info2'],justify = LEFT, pady=5)
    info2.pack()
    btnUpload = Button(frame, text=txt['Btn_SendParam'], command=do_upload)
    btnUpload.pack()



# start main loop
if __name__ == '__main__':
    #init_from_file(param_def)
    init_ui()
    config_window()
    root.mainloop()


#-------------------- end of file -----------------------------------------
