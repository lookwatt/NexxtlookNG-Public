/*
 *  Web server pages content
 *    
 *
 *  Note : double % sign in template to avoid conflict with placeholders.
 *
 *
 */

#ifndef WEBPAGES_H
#define WEBPAGES_H


//-------------------------------------------------------------------------------------------------
const char index_html[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<HTML style="font-family: Helvetica; display: inline-block; margin: 0px auto; text-align: center;">
<HEAD>
<META http-equiv="Content-Type" content="text/html; charset=iso-8859-1">
<meta http-equiv="refresh" content="20"/>
<meta name="viewport" content="width=device-width, initial-scale=1">
%FAVICON%
<script> 
    /* to clean persistent HTTP GET string in URL bar ==> repeating commands */   
    if(typeof window.history.pushState == 'function') {
        window.history.pushState({}, "Hide", "/");
    }
</script>
<style>
.button { background-color: transparent; border: none;}
</style>
<TITLE>%SERVERNAME%</TITLE>
</HEAD>
<BODY style="max-width: 450px; text-align: center;">
<TABLE style="table-layout: fixed; width: 100%%;">
<TR>
<td style="align=center; width=25%%;"></td>
<td style="align=center; width=25%%;"><A HREF="/history">%COUNTER_ICON%</A></td>
<td style="align=center; width=25%%;"><A HREF="/pref">%PREF_ICON%</A></td>
<td style="align=center; width=25%%;"><A HREF="/info">%INFO_ICON%</A></td>
</TR>
</TABLE>
<TABLE style="width:100%%;">
<TR><TD style="width:20%%;">&nbsp;</TD>
<TD style="width:20%%; text-align:center;"><H1>%SERVERNAME%</H1></TD>
<TD style="width:20%%; text-align:right;"><em><font color="#00f900">%CONNECTED%</font></em></TD>
</TR>
</TABLE>
%CONNECTION_ALERT%
%BEGIN_COMMENT%
<TABLE style="width:100%%; margin-left:auto; margin-right:auto;">
<TR><TD style="width:50%%; text-align:right;">Station time</TD><TD>%LAST_SEEN_TIME%</TD></TR>
<TR><TD align=right>Charging Status</TD><TD><b>%CHARGING_STATUS%</b></TD></TR>
<TR><TD align=right>Car Power Mode</TD><TD><b>%CAR_POWER_MODE%</b></TD></TR>
<TR><TD align=right>Charging Seconds</TD><TD>%CHARGING_SECONDS% s</TD></TR>
<TR><TD align=right>Charging Energy</TD><TD>%CHARGING_ENERGY% kWh</TD></TR>
<TR><TD align=right>Cumulated Energy</TD><TD>%CUMULATED_ENERGY% kWh</TD></TR>
</TABLE>
<br>
<TABLE style="width:100%%; margin-left:auto; margin-right:auto;">
<TR>
<TD style="align=center;">
<A HREF="/charge/stop"><button id="stopbtn" class="button" onclick="call('stopbtn')">%BTN_STOP_ICON%</button></A></TD>
</TR>
<TR><TD style="align=center;">Stop</TD></TR>
</TABLE>
<TABLE style="width:100%%; margin-left:auto; margin-right:auto;">
<TR>
<TD style="align=center;">
<A HREF="/charge/eco"><button id="ecobtn" class="button" onclick="call('ecobtn')">%BTN_ONG_ICON%</button></A></TD>
<TD style="align=center;">
<A HREF="/charge/max"><button id="maxbtn" class="button" onclick="call('maxbtn')">%BTN_ONB_ICON%</button></A></TD>
</TR>
<TR><TD style="align=center;">Eco</TD><TD style="align=center;">Max</TD></TR>
</TABLE>
%END_COMMENT%
<!-- Script functionality of backgroundColor property-->
<script>
var call = function changeBackgroundColor(elementId) {
    document.getElementById(elementId).style.backgroundColor = "lightblue";
}
</script>
</BODY></HTML>
)rawliteral";


//-------------------------------------------------------------------------------------------------
const char index_priv_html[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<HTML style="font-family: Helvetica; display: inline-block; margin: 0px auto; text-align: center;">
<HEAD>
<META http-equiv="Content-Type" content="text/html; charset=iso-8859-1">
<meta http-equiv="refresh" content="20"/>
<meta name="viewport" content="width=device-width, initial-scale=1">
%FAVICON%
<script> 
    /* to clean persistent HTTP GET string in URL bar ==> repeating commands */   
    if(typeof window.history.pushState == 'function') {
        window.history.pushState({}, "Hide", "/");
    }
</script>
<style>
.radioLeft {text-align:left; line-height: 25px; margin: 0px 0px 0px 0px}
.button { background-color: transparent; border: none;}
</style>
<TITLE>%SERVERNAME%</TITLE>
</HEAD>
<BODY style="max-width: 450px; text-align: center;" onload="fillUser()">
<TABLE style="table-layout: fixed; width: 100%%;">
<TR>
<td style="align=center; width=25%%;"></td>
<td style="align=center; width=25%%;"><A HREF="/history">%COUNTER_ICON%</A></td>
<td style="align=center; width=25%%;"><A HREF="/pref">%PREF_ICON%</A></td>
<td style="align=center; width=25%%;"><A HREF="/info">%INFO_ICON%</A></td>
</TR>
</TABLE>
<TABLE style="width:100%%;">
<TR><TD style="width:20%%;">&nbsp;</TD>
<TD style="width:20%%; text-align:center;"><H1>%SERVERNAME%</H1></TD>
<TD style="width:20%%; text-align:right;"><em><font color="#00f900">%CONNECTED%</font></em></TD>
</TR>
</TABLE>
%CONNECTION_ALERT%
%BEGIN_COMMENT%
<TABLE style="width:100%%; margin-left:auto; margin-right:auto;">
<TR><TD style="width:50%%; text-align:right;">Station time</TD><TD>%LAST_SEEN_TIME%</TD></TR>
<TR><TD align=right>Status</TD><TD><b>%CHARGING_STATUS%</b></TD></TR>
<TR><TD align=right>Car Power Mode</TD><TD><b>%CAR_POWER_MODE%</b></TD></TR>
<TR><TD align=right>Charging Seconds</TD><TD>%CHARGING_SECONDS% s</TD></TR>
<TR><TD align=right>Charging Energy</TD><TD>%CHARGING_ENERGY% kWh</TD></TR>
<TR><TD align=right>Cumulated Energy</TD><TD>%CUMULATED_ENERGY% kWh</TD></TR>
</TABLE>
<br>
<TABLE style="width:100%%; margin-left:5px; margin-right:5px;">
<TR>
<TD style="align=center;">
<A HREF="/charge/stop"><button id="stopbtn" class="button" onclick="call('stopbtn')">%BTN_STOP_ICON%</button></A>
</TD>
</TR>
<TR>
<TD style="align=center;">Stop</TD>
</TR>
</TABLE>

<form action="/priveco" method="get" style="width:100%%; margin-left:5px; margin-right:5px;">
  <fieldset>
  <TABLE style="width:100%%; margin-left:auto; margin-right:auto;">
  <TR>
  <TD style="align=center;">
    <button type="submit" formaction="/priveco" id="ecobtn" class="button" onclick="call('ecobtn')">%BTN_ONG_ICON%</button>
  </TD>
  <TD style="align=center;">
    <button type="submit" formaction="/privmax" id="maxbtn" class="button" onclick="call('maxbtn')">%BTN_ONB_ICON%</button>
  </TD>
    <TD style="align=center;">
    <button type="submit" formaction="/history" id="maxbtn" class="button" onclick="call('maxbtn')">%COUNTER_ICON%</button>
  </TD>
  </TR>
  <TR>
  <TD style="align=center;">Eco</TD>
  <TD style="align=center;">Max</TD>
  <TD style="align=center;">History</TD>
  </TR>
  </TABLE>
  <div class="radioLeft">
    <div id="table-container"></div>  
  </div>
  </fieldset>
</form>
%END_COMMENT%

<script>
<!-- Script to manage private user list and data -->
const data = [ %USER_DATA% ]; 

function generateTable(data) {  
    let idx = 0 ;
    let table = '<CENTER><TABLE style="width:80%%;">';   
    data.forEach(item => {  
    idx += 1 ;
    table += `<TR><TD style="text-align:left;">`;
    if (item.active == 0) {
      table += `<input type="radio" id="name${idx}" name="user" value="${item.userid} " />`;
    } else {
      if (item.userid == item.active) {
        table += `<input type="radio" id="name${idx}" name="user" value="${item.userid}" checked="checked"/>`; 
      } else { 
        table += `<input type="radio" id="name${idx}" name="user" value="${item.userid} " disabled/>`;
      } 
    }
    table += `<label for="name${idx}">${item.name}</label><br/></TD>`;
    table += `<TD style="text-align:right;">${item.counter}</TD></TR>`;
    });  
    table += '</TABLE></CENTER>';  
    if (idx > 0) {
      return table; 
    } else {
      let alert = `<p style="text-align:center;"><b>No user defined</b></p>`;
      return alert;
    }
}

function fillUser() {
    const tableContainer = document.getElementById('table-container');  
    tableContainer.innerHTML = generateTable(data);  
}  
</script>
<!-- Script functionality of backgroundColor property-->
<script>
var call = function changeBackgroundColor(elementId) {
    document.getElementById(elementId).style.backgroundColor = "lightblue";
}
</script>
</BODY></HTML>
)rawliteral";

//-------------------------------------------------------------------------------------------------
const char history_html[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<HTML style="font-family: Helvetica; display: inline-block; margin: 0px auto; text-align: center;">
<HEAD>
<META http-equiv="Content-Type" content="text/html; charset=iso-8859-1">
<meta http-equiv="refresh" content="30"/>
<meta name="viewport" content="width=device-width, initial-scale=1">
%FAVICON%
<TITLE>%SERVERNAME%</TITLE>
</HEAD>
<BODY style="max-width: 450px; text-align: center;">
<TABLE style="table-layout: fixed; width: 100%%;">
<TR>
<td style="align=center; width=25%%;"><A HREF="/">%HOME_ICON%</A></td>
<td style="align=center; width=25%%;"><A HREF="/data">%DATA_ICON%</A></td>
<td style="align=center; width=25%%;"></td>
<td style="align=center; width=25%%;"></td>
</TR>
</TABLE>
<br>
<TABLE style="table-layout: fixed; width:50%%; margin-left:25px; margin-right:auto;text-align: right;">
<TR><TH>month</TH><TH>%UNAME% kWh</TH></TR>
%DATA_ROWS%
</TABLE>
<br>
</BODY></HTML>
)rawliteral";


//-------------------------------------------------------------------------------------------------
const char data_html[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<HTML style="font-family: Helvetica; display: inline-block; margin: 0px auto; text-align: center;">
<HEAD>
<META http-equiv="Content-Type" content="text/html; charset=iso-8859-1">
<meta http-equiv="refresh" content="30"/>
<meta name="viewport" content="width=device-width, initial-scale=1">
%FAVICON%
<TITLE>%SERVERNAME%</TITLE>
</HEAD>
<BODY style="max-width: 450px; text-align: center;">
<TABLE style="table-layout: fixed; width: 100%%;">
<TR>
<td style="align=center; width=25%%;"><A HREF="/">%HOME_ICON%</A></td>
<td style="align=center; width=25%%;"></td>
<td style="align=center; width=25%%;"></td>
<td style="align=center; width=25%%;"></td>
</TR>
</TABLE>
<br>
<TABLE style="table-layout: fixed; width:70%%; margin-left:auto; margin-right:auto;">
<TR><TH align=center>&nbsp;</TH><TH align=center>Power</TH><TH align=center>&nbsp;</TH></TR>
<TR><TH align=center>Phase</TH><TH align=center>Grid</TH><TH align=center>Car</TH></TR>
<TR><TD>Total</TD><TD>%GRID_POWER% W</TD><TD>%CAR_POWER% kW</TD></TR>
<TR><TD>L1</TD><TD></TD><TD>%L1_CAR_PWR% kW</TD></TR>
<TR><TD>L2</TD><TD></TD><TD>%L2_CAR_PWR% kW</TD></TR>
<TR><TD>L3</TD><TD></TD><TD>%L3_CAR_PWR% kW</TD></TR>
</TABLE>
<br>
<TABLE style="table-layout: fixed; width:70%%; margin-left:auto; margin-right:auto;">
<TR><TH align=center>&nbsp;</TH><TH align=center>Current</TH><TH align=center>&nbsp;</TH></TR>
<TR><TH align=center>Phase</TH><TH align=center>Grid</TH><TH align=center>Car</TH></TR>
<!--
<TR><TD>Total</TD><TD></TD><TD>%CAR_CURRENT% A</TD></TR>
-->
<TR><TD>L1</TD><TD>%L1_GRID_A% A</TD><TD>%L1_CAR_A% A</TD></TR>
<TR><TD>L2</TD><TD>%L2_GRID_A% A</TD><TD>%L2_CAR_A% A</TD></TR>
<TR><TD>L3</TD><TD>%L3_GRID_A% A</TD><TD>%L3_CAR_A% A</TD></TR>
</TABLE>
<br>
<TABLE style="width:70%%; margin-left:auto; margin-right:auto;">
<TR><TD style="width:65%%; text-align:right;">Charging Phase Count&nbsp;</TD>
<TD style="text-align:left;">%PHASE_COUNT%</TD></TR>
<!--
<TR><TD align=right>Grid Consumed</TD><TD>%GRID_CONSUMED% W</TD></TR>
<TR><TD align=right>Grid Interval</TD><TD>%GRID_INTERVAL%</TD></TR>
-->
</TABLE>

</BODY></HTML>
)rawliteral";


//-------------------------------------------------------------------------------------------------
const char pref_html[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<HTML style="font-family: Helvetica; display: inline-block; margin: 0px auto; text-align: center;">
<HEAD>
<META http-equiv="Content-Type" content="text/html; charset=iso-8859-1">
<!--<meta http-equiv="refresh" content="15"/>-->
<meta name="viewport" content="width=device-width, initial-scale=1">
%FAVICON%
<style>
.radioLeft {text-align:left; line-height: 25px; margin: 0px 0px 0px 0px}
.slidecontainer { width: 100%%}
.slider { -webkit-appearance: none; width: 100%%; height: 15px; border-radius: 5px; background: #d3d3d3;
          outline: none; opacity: 0.7; -webkit-transition: .2s; transition: opacity .2s; }
.slider:hover { opacity: 1; }
.slider::-webkit-slider-thumb { -webkit-appearance: none; appearance: none; width: 25px; height: 25px;
                                border-radius: 50%%; background: #04AA6D; cursor: pointer; }
.slider::-moz-range-thumb { width: 25px; height: 25px; border-radius: 50%%; background: #04AA6D;
                            cursor: pointer; }
</style>
<TITLE>%SERVERNAME%</TITLE>
</HEAD>
<BODY style="max-width: 450px; text-align: center;">
<TABLE style="table-layout: fixed; width: 100%%;">
<TR>
<td style="align=center; width=25%%;"><A HREF="/">%HOME_ICON%</A></td>
<td style="align=center; width=25%%;"></td>
<td style="align=center; width=25%%;"></td>
<td style="align=center; width=25%%;"><A HREF="/user">%USER_ICON%</A></td>
</TR>
</TABLE>
<form action="/get" method="get" style="width:100%%; margin-left:5px; margin-right:5px;">
  <fieldset>
    <div class="radioLeft">
    <TABLE style="width:100%%;">
    <TR><TH style="width:40%%; text-align:left;">Charge mode</TH><TD style="text-align:left;">
        <input type="radio" id="EcoPrivate" name="chargeMode" value="0"  %SEL_ECO_PRIV% />
        <label for="EcoPrivate">Eco Private</label><br/>
        </TD></TR>
    <TR><TD>&nbsp;</TD><TD style="text-align:left;">
        <input type="radio" id="MaxPrivate" name="chargeMode" value="1" %SEL_MAX_PRIV% />
        <label for="MaxPrivate">Max Private</label><br/>
        </TD></TR>
    <TR><TD>&nbsp;</TD><TD style="text-align:left;">        
        <input type="radio" id="EcoOPen" name="chargeMode" value="4" %SEL_ECO_OPEN% />
        <label for="EcoOPen">Eco Open</label><br/>
        </TD></TR>
    <TR><TD>&nbsp;</TD><TD style="text-align:left;">  
        <input type="radio" id="MaxOPen" name="chargeMode" value="5" %SEL_MAX_OPEN% />
        <label for="MaxOPen">Max Open</label><br/>
        </TD></TR>      
    </TABLE>
    </div>
<br>
    <TABLE style="width:100%%;">
    <TR><TH style="width:40%%; text-align:left;">Week schema</TH>
    <TD style="text-align:left;">
    <input type="time" id="weekS" name="WeekS" value="%WEEK_S%"> - 
    <input type="time" id="weekE" name="WeekE" value="%WEEK_E%">
    </TD></TR>
    <TR><TH style="width:40%%; text-align:left;">Weekend schema</TH>
    <TD style="text-align:left;">
    <input type="time" id="weekES" name="WeekES" value="%WEEKEND_S%"> - 
    <input type="time" id="weekEE" name="WeekEE" value="%WEEKEND_E%">
    </TD></TR>    
    </TABLE>

    <TABLE style="width:100%%;">
    <TR><TD style="width:15%%;">&nbsp;</TD><TD style="width:70%%; align:center;">&nbsp;</TD><TD></TD></TR>
    <TR><TH colspan=2 style="text-align:left;">Maximum car charging speed</TH>
    <TH style="text-align: left;"><span id="OutAmps"></span> A</TH></TR>
    <TR><TD style="text-align: right;">%MIN_CURRENT% A</TD>
    <TD><div class="slidecontainer">
      <input type="range" min="%MIN_CURRENT%" max="%MAX_CAR_CURRENT%" value="%ImaxCar%" class="slider" id="OutAmpsRange" name="CarMax">
    </div></TD>
    <TD style="text-align: left;">%MAX_CAR_CURRENT% A</TD>
    </TR>
    <TR><TD colspan=3>&nbsp;</TD></TR>
    <TR><TH colspan=2 style="text-align:left;">Maximum available capacity</TH>
    <TH style="text-align: left;"><span id="InAmps"></span> A</TH></TR>
    <TR><TD style="text-align: right; ">%MIN_CURRENT% A</TD>
    <TD><div class="slidecontainer">
      <input type="range" min="%MIN_CURRENT%" max="%MAX_GRID_CURRENT%" value="%Imax%" class="slider" id="InAmpsRange" name="GridMax">
    </div></TD>
    <TD style="text-align: left; ">%MAX_GRID_CURRENT% A</TD>
    </TR>
    </TABLE>
<br>
    <div class="radioLeft">
    <TABLE style="width:100%%;">
    <TR><TH style="width:40%%; text-align:left;">Connection Type</TH>
        <TD style="text-align:left;">
        <input type="radio" id="Mono_Tri" name="NetType" value="0"  %SEL_NET_MONO% />
        <label for="Mono_Tri">Mono/Tri+N</label><br/>
        </TD>
        <TD style="width:20%%; text-align:left;">
        <input type="radio" id="Tri" name="NetType" value="3" %SEL_NET_TRI% />
        <label for="Tri">Tri</label><br/>
        </TD>
    </TR>    
    </TABLE>
    </div>
    <TABLE style="width:100%%;"><TR><TD style="width:80%%; ">&nbsp;</TD><TD>
      <button type="submit" style="border:none; background-color: transparent; ">%BTN_OK%</button>
    </TD></TR></TABLE>
  </fieldset>
</form>
<!--
<p style="text-align: left;">
DEBUG: <br>
Current charge mode: %CURRENT_CHARGE_MODE%<br>
Max available capacity: %Imax%<br>
Offloading minimum : %Imin%<br>
Max car charging speed: %ImaxCar%<br>
Min car charging speed: %IminCar%
</p>
-->

<script>
var slider1 = document.getElementById("InAmpsRange");
var out1 = document.getElementById("InAmps");
out1.innerHTML = slider1.value;;
slider1.oninput = function() {
  out1.innerHTML = this.value;
}
</script>
<script>
var slider2 = document.getElementById("OutAmpsRange");
var out2 = document.getElementById("OutAmps");
out2.innerHTML = slider2.value;
slider2.oninput = function() {
  out2.innerHTML = this.value;
}
</script>
</BODY></HTML>
)rawliteral";


//-------------------------------------------------------------------------------------------------
const char user_html[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<HTML style="font-family: Helvetica; display: inline-block; margin: 0px auto; text-align: center;">
<HEAD>
<META http-equiv="Content-Type" content="text/html; charset=iso-8859-1">
<meta name="viewport" content="width=device-width, initial-scale=1">
%FAVICON%
<TITLE>%SERVERNAME%</TITLE>
</HEAD>
<BODY style="max-width: 450px; text-align: center;">
<TABLE style="table-layout: fixed; width: 100%%;">
<TR>
<td style="align=center; width=25%%;"><A HREF="/">%HOME_ICON%</A></td>
<td style="align=center; width=25%%;"></td>
<td style="align=center; width=25%%;"><A HREF="/pref">%PREF_ICON%</A></td>
<td style="align=center; width=25%%;"></td>
</TR>
</TABLE>
<P><B>User names</B></P>
<div align="center">
<form action="/userlist" method="get" style="width:75%%; margin-left:5px; margin-right:5px;">
  <fieldset>
    <TABLE>
    %USER_TABLE% 
    <TR><TD>&nbsp;</TD></TR>   
    <TR><TD style="text-align:right;">
      <button type="submit" style="border:none; background-color: transparent; ">%BTN_OK%</button>
    </TD></TR>
    </TABLE>
  </fieldset>
</form>
</div>
</BODY></HTML>
)rawliteral";


//-------------------------------------------------------------------------------------------------
const char info_html[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<HTML style="font-family: Helvetica; display: inline-block; margin: 0px auto; text-align: center;">
<HEAD>
<META http-equiv="Content-Type" content="text/html; charset=iso-8859-1">
<meta http-equiv="refresh" content="30"/>
<meta name="viewport" content="width=device-width, initial-scale=1">
%FAVICON%
<TITLE>%SERVERNAME%</TITLE>
</HEAD>
<BODY style="max-width: 450px; text-align: center;">
<TABLE style="table-layout: fixed; width: 100%%;">
<TR>
<td style="align=center; width=25%%;"><A HREF="/">%HOME_ICON%</A></td>
<td style="align=center; width=25%%;"></td>
<td style="align=center; width=25%%;"></td>
<td style="align=center; width=25%%;"></td>
</TR>
</TABLE>
<br>

<p><b>Charging station</b></p>
<TABLE style="width:90%%; margin-left:auto; margin-right:auto;">
<!--
<TR><TD style="width:40%%; text-align:left;">Last seen time</TD><TD align=left>%LAST_SEEN_TIME%</TD></TR>
<TR><TD style="text-align:left;">Week schema</TD><TD align=left>%WEEK_SCHEMA%</TD></TR>
<TR><TD style="text-align:left;">Weekend schema</TD><TD align=left>%WEEKEND_SCHEMA%</TD></TR>
<TR><TD colspan=2>&nbsp;</TD></TR>
<TR><TD style="text-align:left;">Connection Type</TD><TD align=left>%CONNECTION_TYPE%</TD></TR>
<TR><TD style="text-align:left;">Peak consumption limit</TD><TD align=left>%I_PEAK% A</TD></TR>
<TR><TD style="text-align:left;">Charging phases</TD><TD align=left>%CHARGING_PHASES%</TD></TR>
<TR><TD colspan=2>&nbsp;</TD></TR>
-->
<TR><TD style="width:40%%; text-align:left;">Model Number</TD><TD align=left>%MODEL_NR%</TD></TR>
<TR><TD style="text-align:left;">Hardware Revision</TD><TD align=left>%HW_V%</TD></TR>
<TR><TD style="text-align:left;">Serial Number</TD><TD align=left>%SERIAL_NR%</TD></TR>
<TR><TD style="text-align:left;">Firmware Revision</TD><TD align=left>%FW_V%</TD></TR>
</TABLE>
<br>

<br>
<HR>
<p><b>%SERVERNAME%</b></p>
<TABLE  style="width:90%%; margin-left:auto; margin-right:auto;">
<TR><TD style="width:40%%; text-align:left;">Defined hostname</TD><TD align=left>%DEFHOSTNAME%</TD></TR>
<TR><TD style="text-align:left;">Default hostname</TD><TD align=left>%ESPHOSTNAME%</TD></TR>
<TR><TD style="text-align:left;">IP address</TD><TD align=left>%IP_ADDRESS%</TD></TR>
<TR><TD style="text-align:left;">MAC address</TD><TD align=left>%ESP_MAC_ADDRESS%</TD></TR>
<TR><TD style="text-align:left;">Version Date</TD><TD align=left>%VERSION%</TD></TR>
</TABLE>

</BODY></HTML>
)rawliteral";


//-------------------------------------------------------------------------------------------------
const char config_html[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<HTML style="font-family: Helvetica; display: inline-block; margin: 0px auto; text-align: center;">
<HEAD>
<META http-equiv="Content-Type" content="text/html; charset=iso-8859-1">
<meta name="viewport" content="width=device-width, initial-scale=1">
%FAVICON%
<TITLE>Nexxtlook Configuration</TITLE>
<script>
function handleClick() {
  var elements = document.getElementsByClassName("fixedIP");
  var el = document.getElementById("fixedIP");;
  for (var i = 0; i < elements.length; i++) {
    if (el.checked) {
      elements[i].disabled = false;
    } else {
      elements[i].disabled = true;
    }
  }
}
</script>
</HEAD>
<BODY style="max-width: 450px; text-align: center;" onload="handleClick()">
<H1>Nexxtlook Configuration</H1>
<center>
<form action="/get" method="get" style="width:90%%;">
  <fieldset>
    <TABLE style="table-layout: fixed; width: 100%%;">
    <TR>
    <TD style="width:40%%; text-align:right;">Serial PN</TD>
    <TD style="text-align:left;">
    <input type="text" id="pn0" name="pn0" value="%PN0%" minlength="5" maxlength="5" size="5" %PNSN_EDIT% /> -
    <input type="text" id="pn1" name="pn1" value="%PN1%" minlength="2" maxlength="2" size="2" %PNSN_EDIT% />
    </TD>
    </TR>    
    <TR>
    <TD style="text-align:right;">SN</TD>
    <TD style="text-align:left;">
    <input type="text" id="sn0" name="sn0" value="%SN0%" minlength="4" maxlength="4" size="4" %PNSN_EDIT% /> -
    <input type="text" id="sn1" name="sn1" value="%SN1%" minlength="5" maxlength="5" size="5" %PNSN_EDIT% /> -
    <input type="text" id="sn2" name="sn2" value="%SN2%" minlength="2" maxlength="2" size="2" %PNSN_EDIT% />
    </TD>
    </TR>    
    <TR>
    <TD style="text-align:right;">Defined Hostname</TD>
    <TD  style="text-align:left;">
    <input type="text" id="hostname" name="hostname" value="%HOSTNAME%" minlength="4" maxlength="16" size="20" /></TD>
    </TR>    
    <TR>
    <TD style="text-align:right;">Default Hostname</TD>
    <TD  style="text-align:left;"><em>%ALTHOSTNAME%</em></TD>
    </TR>   
    <TR>
    <TD style="text-align:right;">WiFi SSID</TD>
    <TD style="text-align:left;">
    <input type="text" id="ssid" name="ssid" value="%SSID%" minlength="4" maxlength="32" size="24" /></TD>
    </TR>   
    <TR>
    <TD style="text-align:right;">WiFi password</TD>
    <TD style="text-align:left;">
    <input type="text" id="wifipass" name="wifipass" value="%WIFIPASS%" minlength="4" maxlength="64" size="24" /></TD>
    </TR>     
    <TR><TD colspan=2>&nbsp;</TD></TR> 
    <TR><TD colspan=2><hr /></TD></TR> 
    <TR><TD colspan=2  style="text-align:left;"><em>Optional parameters<br> leave blank or disabled if not used</em></TD></TR> 
    <TR>
    <TD style="text-align:right;">Username</TD>
    <TD style="text-align:left;">
    <input type="text" id="user" name="user" value="%USER%" minlength="4" maxlength="32" size="24" /></TD>
    </TR>   
    <TR>
    <TD style="text-align:right;">Password</TD>
    <TD style="text-align:left;">
    <input type="text" id="userpass" name="userpass" value="%USERPASS%" minlength="4" maxlength="32" size="24" /></TD>
    </TR> 
    <TR><TD colspan=2>&nbsp;</TD></TR>   
    <TR>
    <TD colspan=2  style="text-align:left;">
    <input type="checkbox" id="fixedIP" name="fixedIP" value="1" %IPMODE% onclick="handleClick()">
    <label for="fixedIP">Set fixed network address</label></TD>
    </TR> 
    <TR>
    <TD style="text-align:right;">IP address</TD>
    <TD style="text-align:left;">
    <input type="text" class="fixedIP" id="IPaddress" name="IPaddress" value="%IPADDRESS%" minlength="11" maxlength="15" size="16" /></TD>
    </TR>  
    <TR>  
    <TD style="text-align:right;">Gateway address</TD>
    <TD style="text-align:left;">
    <input type="text" class="fixedIP" id="GWaddress" name="GWaddress" value="%GWADDRESS%" minlength="11" maxlength="15" size="16" /></TD>
    </TR>    
    <TR>  
    <TD style="text-align:right;">Subnet mask</TD>
    <TD style="text-align:left;">
    <input type="text" class="fixedIP" id="netmask" name="netmask" value="%NETMASK%" minlength="11" maxlength="15" size="16" /></TD>
    </TR>  
    <TR><TD>&nbsp;</TD></TR>   
    <TR><TD>&nbsp;</TD>
    <TD style="text-align:right;">
      <button type="submit" style="border:none; background-color: transparent; ">%BTN_OK%</button>
    </TD></TR>
    </TABLE>
  </fieldset>
</form>
</center>
</BODY>
</HTML>
)rawliteral";


//-------------------------------------------------------------------------------------------------
const char reboot_html[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<HTML style="font-family: Helvetica; display: inline-block; margin: 0px auto; text-align: center;">
<HEAD>
<META http-equiv="Content-Type" content="text/html; charset=iso-8859-1">
<meta http-equiv="refresh" content="5"/>
<meta name="viewport" content="width=device-width, initial-scale=1">
<script> 
    /* to clean persistent HTTP GET string in URL bar ==> repeating commands */   
    if(typeof window.history.pushState == 'function') {
        window.history.pushState({}, "Hide", "/");
    }
</script>
%FAVICON%
<TITLE>Nexxtlook Configuration</TITLE>
</HEAD>
<BODY style="max-width: 450px; text-align: center;">
<H1>Nexxtlook</H1>
%REBOOT_MSG%
%STATUS%
%BEGIN_COMMENT%
<br>
<p style="text-align: left;">Please check</p>
<ul style="text-align: left;">
<li>Is the gateway module within a few meters from the charging station?</li>
<li>Is the charging station powered on?</li>
<li>Are the parameters (Model Number, Serial Number) correct?</li>
</ul>
<br>
%END_COMMENT%
</BODY>
</HTML>
)rawliteral";

#endif

//-------------------------- end of file ----------------------------------------------------------
