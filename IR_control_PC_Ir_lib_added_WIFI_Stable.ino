#include "USB.h"
#include "USBHIDKeyboard.h"
#include "USBHIDMouse.h"
#include "FS.h"
#include <LittleFS.h>
#include <WiFi.h>
#include <NetworkClient.h>
#include <WiFiAP.h>
#include <IRremote.hpp>
#include <stdlib.h>

TaskHandle_t ControlM;

bool allow_exec = false;
unsigned long task_id = 0;

//unsigned long irCodeList[] = { 16728765, 16734375,  16714485, 0};
//unsigned long irCodeListAlt[] = { 16773645, 16761405, 16745085, 0};

unsigned long irCodeList[] = {16728765,16761405,16734375,16773645,16757325,16747125,16745085,16714485,16722135,16734885, 16738966, 0};
unsigned long irCodeListAlt[] = {0,0,0,0,0,0,0,0,0,0,0, 0};

const char *action_names[] = {"Arrow up", "Arrow down", "Arrow left", "Arrow right", "Page up", "Page down", "F5", "Ctrl+f5","TAB", "Enter", "Escape"};

unsigned long lastRecivedCode = 0;

int settId = 0;

const char *ssid = "ESP32-AP";
const char *password = "123456789";

bool startLoop = false;
bool skipFunk = false;
bool isSetupMode = false;
bool isPPMode = false;
String stringBuffer = "";
bool stringBufferInUse = false;


char targetSsid[40] = "Pingvin_wifi";
char targetPassword[100] = "Lemming_9";

unsigned int operationMode = 1;
unsigned int newOperationMode = 1;
//0 - Ir, 1 - Wifi STA, 2 - Wifi AP, 3 - reserved (mb esp-NOW)


unsigned long timeout_timer = 0;
unsigned long timer = 0;
unsigned long microsecs = 0;
unsigned long timer_out = 0;

unsigned int settingMode = 1;

bool dataToProc = false;

const char fail[] = "ABC";


File file;
NetworkServer server(80);


void controlMain(void * parameters){
  USBHIDKeyboard Keyboard;
  USBHIDMouse Mouse;
  Keyboard.begin();
  Mouse.begin();
  USB.begin();
  delay(10);

  while (!startLoop) {
    delay(1);
  }

  if (operationMode == 1 or operationMode == 2) {
    for (;;){
      if (allow_exec) {
        switch (task_id) {

          case 1:
            Keyboard.press(KEY_LEFT_GUI);
            Keyboard.press('r');
            delay(10);
            Keyboard.releaseAll();
            break;

          case 2:
            Mouse.move(0, -20);
            delay(10);
            break;

          case 3:
            Keyboard.press(KEY_LEFT_GUI);
            Keyboard.press('r');
            delay(10);
            Keyboard.releaseAll();
            delay(10);
            Keyboard.println("https://www.google.com/");
            delay(400);
            Keyboard.press(KEY_RETURN);
            delay(10);
            Keyboard.releaseAll();
            break;

          case 4:
            Mouse.move(-20, 0);
            delay(10);
            break;

          case 5:
            Mouse.click(MOUSE_LEFT);
            delay(10);
            break;

          case 6:
            Mouse.move(20, 0);
            delay(10);
            break;
            
          case 7:
            Keyboard.press(KEY_ESC);
            delay(10);
            Keyboard.releaseAll();
            break;

          case 8:
            Mouse.move(0, 20);
            delay(10);
            break;

          case 9:
            Keyboard.press(KEY_RETURN);
            delay(10);
            Keyboard.releaseAll();
            break;

          case 10:
            Keyboard.press(KEY_LEFT_ARROW);
            delay(10);
            Keyboard.releaseAll();
            break;

          case 11:
            Keyboard.press(KEY_F5);
            delay(10);
            Keyboard.releaseAll();
            break;

          case 12:
            Keyboard.press(KEY_RIGHT_ARROW);
            delay(10);
            Keyboard.releaseAll();
            break;

          case 13:
            Keyboard.print("placeholder");
            delay(300);
            break;

          case 15:
            Keyboard.press(KEY_TAB);
            delay(10);
            Keyboard.releaseAll();
            break;

          case 16:

            Keyboard.press(KEY_LEFT_GUI);
            Keyboard.press('m');
            delay(10);
            Keyboard.releaseAll();
            break;
          
          case 17:

            Keyboard.press(KEY_BACKSPACE);
            delay(10);
            Keyboard.releaseAll();
            break;

          default:
            break;
        }

        allow_exec = false;
      }
      
      delay(1);
    }
  }

  else {

    for (;;){
      if (allow_exec) {
        switch (task_id) {
          case 1:
            Keyboard.write(KEY_UP_ARROW);
            break;

          case 2:
            Keyboard.write(KEY_DOWN_ARROW);
            break;

          case 3:
            Keyboard.write(KEY_LEFT_ARROW);
            break;

          case 4:
            Keyboard.write(KEY_RIGHT_ARROW);
            break;

          case 5:
            Keyboard.write(KEY_PAGE_UP);
            break;

          case 6:
            Keyboard.write(KEY_PAGE_DOWN);
            break;

          case 7:
            Keyboard.write(KEY_F5);
            break;

          case 8:
            Keyboard.press(KEY_LEFT_CTRL);
            Keyboard.press(KEY_F5);
            delay(10);
            Keyboard.releaseAll();
            break;

          case 9:
            Keyboard.write(KEY_TAB);
            break;

          case 10:
            Keyboard.write(KEY_RETURN);
            break;
          
          case 11:
            Keyboard.write(KEY_ESC);
            break;

          default:
            break;
        }
        allow_exec = false;
      }
      delay(1);
    }
  }
}


void setupMainIr() {


  rgbLedWrite(RGB_BUILTIN, 2, 0, 2);
  isSetupMode = false;
  //unsigned long irCodeList[] = {16728765,16761405,16734375,16773645,16757325,16747125,16745085,16714485,16722135,16734885, 0};
  //unsigned long irCodeListAlt[] = {0,0,0,0,0,0,0,0,0,0, 0};
  file = LittleFS.open("/remotes/current_setting_m.txt", "r");

  if (file) {
    Serial.println("Success");
    String fileLine = "";
    int fileIndex = 0;
    while (file.available() and fileIndex < 11) {
      char fileChar = file.read();
      if (fileChar != '\n' and fileChar != '\r') {
        if (isdigit(fileChar)){
          fileLine += fileChar;
        }
      }
      else {
        if (fileChar == '\r'){
          //Serial.println(fileLine.c_str());
          //Serial.println(strtoul(fileLine.c_str(),NULL,10));
          irCodeList[fileIndex] = strtoul(fileLine.c_str(),NULL,10);
          fileIndex += 1;
          fileLine = "";
        }
      }
    }
    file.close();
  }

  file = LittleFS.open("/remotes/current_setting_a.txt", "r");

  if (file) {
    Serial.println("Success");
    String fileLine = "";
    int fileIndex = 0;
    while (file.available() and fileIndex < 11) {
      char fileChar = file.read();
      if (fileChar != '\n' and fileChar != '\r') {
        if (isdigit(fileChar)){
          fileLine += fileChar;
        }
      }
      else {
        if (fileChar == '\n'){
          irCodeListAlt[fileIndex] = strtoul(fileLine.c_str(),NULL,10);
          fileIndex += 1;
          fileLine = "";
        }
      }
    }
    file.close();

    for (int i = 0; i < 11; i++){
      Serial.print(irCodeList[i]);
      Serial.print(" ");
    }
    for (int i = 0; i < 11; i++){
      Serial.print(irCodeListAlt[i]);
      Serial.print(" ");
    }
  }

  Serial.println();
}


void setupWiFi() {

  if (operationMode == 1) {

    WiFi.begin(targetSsid, targetPassword);
    WiFi.setTxPower(WIFI_POWER_13dBm);
    rgbLedWrite(RGB_BUILTIN,0,0,0);

    while (WiFi.status() != WL_CONNECTED) {
      rgbLedWrite(RGB_BUILTIN,2,0,0);
      delay(500);
      rgbLedWrite(RGB_BUILTIN,0,0,0);
      delay(500);
    }
    IPAddress staticIP = WiFi.gatewayIP();// ESP32 static IP
    staticIP[3] = 98;
    IPAddress gateway = WiFi.gatewayIP();   // IP Address of your network gateway (router)
    IPAddress subnet(255, 255, 255, 0);   // Subnet mask

    delay(100);

    WiFi.config(staticIP, gateway, subnet);
    rgbLedWrite(RGB_BUILTIN,0,0,2);
    //Serial.begin(115200);
    server.begin();


  }



}


void setupSettings() {
  
  WiFi.mode(WIFI_AP);
  WiFi.disconnect();
  isSetupMode = true;
  rgbLedWrite(RGB_BUILTIN, 0, 0, 0);
  delay(10);
  WiFi.setTxPower(WIFI_POWER_13dBm);
  if (!WiFi.softAP(ssid, password)){
    for (;;){
      delay(300);
      rgbLedWrite(RGB_BUILTIN, 0, 0, 0);
      delay(300);
      rgbLedWrite(RGB_BUILTIN, 1, 0, 0);
    }
  }
  IPAddress myIP = WiFi.softAPIP();
  rgbLedWrite(RGB_BUILTIN, 0, 1, 0);
  delay(10);

  server.begin();
}


void processRequestSettings(String(*Line)) {
  if (*Line == "GET /link_st HTTP/1.1") {
    settingMode = 10;
    settId = 0;
  }
  else if (*Line == "GET /red HTTP/1.1") {
    rgbLedWrite(RGB_BUILTIN, 1, 0, 0);
  }
  else if (*Line == "GET /green HTTP/1.1") {
    rgbLedWrite(RGB_BUILTIN, 0, 1, 0);
  }
  else if (*Line == "GET /blue HTTP/1.1") {
    rgbLedWrite(RGB_BUILTIN, 0, 0, 1);
  }

  else if (*Line == "GET /dev_sett HTTP/1.1") {
    settingMode = 3;
  }

  else if (*Line == "GET /ir_mode HTTP/1.1") {
    newOperationMode = 0;
  }

  else if (*Line == "GET /sta_mode HTTP/1.1") {
    newOperationMode = 1;
  }

  else if (*Line == "GET /ap_mode HTTP/1.1") {
    newOperationMode = 2;
  }




  else if (*Line == "GET /next_bnt HTTP/1.1") {
    if (settId < 10) {
      settId += 1;
    }
    else {
      file = LittleFS.open("/remotes/current_setting_m.txt", "w");
      if (file){
        for (int i = 0; i < 11; i++){
          file.println(irCodeList[i]);
          Serial.print(irCodeList[i]);
          Serial.print(" ");
        }
      }
      file.close();
      Serial.println();

      file = LittleFS.open("/remotes/current_setting_a.txt", "w");
      if (file){
        for (int i = 0; i < 11; i++){
          file.println(irCodeListAlt[i]);
          Serial.print(irCodeListAlt[i]);
          Serial.print(" ");
        }
      }
      file.close();
      
      Serial.println();
      settingMode = 11;
    }
  }

  else if (*Line == "GET /prev_bnt HTTP/1.1") {
    if (settId > 0) {
      settId -= 1;
    }
    else {
      settingMode = 1;
    }
  }

  else if (*Line == "GET /main_set HTTP/1.1") {
    bool gotTheCode = false;
    timeout_timer = millis();
    IrReceiver.decode();
    IrReceiver.resume();
    while (millis() - timeout_timer < 5000 and (!gotTheCode)) {
      if(IrReceiver.decode()) {
        IrReceiver.resume();
        irCodeList[settId] = (unsigned long)IrReceiver.decodedIRData.decodedRawData;
        Serial.println(IrReceiver.decodedIRData.decodedRawData);
        gotTheCode = true;
      }
    }
    if (gotTheCode) {
      settingMode = 101;
    }
    else {
      settingMode = 102;
    }
  }

  else if (*Line == "GET /alt_set HTTP/1.1") {
    bool gotTheCode = false;
    timeout_timer = millis();
    IrReceiver.decode();
    IrReceiver.resume();
    while (millis() - timeout_timer < 5000 and (!gotTheCode)) {
      if(IrReceiver.decode()) {
        IrReceiver.resume();
        irCodeListAlt[settId] = (unsigned long)IrReceiver.decodedIRData.decodedRawData;
        Serial.println(IrReceiver.decodedIRData.decodedRawData);
        gotTheCode = true;
      }
    }
    if (gotTheCode) {
      settingMode = 101;
    }
    else {
      settingMode = 102;
    }
  }

  else if ((*Line).substring(0,15) == "GET /save_data/") {

    int LineLen = (*Line).length();

    //Serial.println("GOT IT!!");
    char toPrint[(LineLen-20)];
    for (int i = 0; i <= (LineLen-24); i++) {
      toPrint[i] = ' ';
    }
    int toPrintPos = 0;
    for (int i = 0; i < (LineLen-24); i++) {
      //Serial.println((*currentLine)[15+i]);

      if ((*Line)[15+i] == '%' and (*Line)[15+i+1] == '2' and (*Line)[15+i+2] == '0'){
        toPrint[toPrintPos] = ' ';
        i = i + 2;
        toPrintPos += 1;
      }
      else{
        toPrint[toPrintPos] = (*Line)[15+i];
        toPrintPos += 1;
      }
    }
    
    
    for (int i = 0; i <= toPrintPos; i++){
      stringBuffer += toPrint[i];
    }
    
    String newSsid = "";
    String newPass = "";
    bool gotDivider = false;

    if (stringBuffer.length() >= 9){
      for (int i = 0; i < stringBuffer.length()-1; i++){
        if (!gotDivider){
          if (stringBuffer[i] != '&'){
            newSsid += stringBuffer[i];
          }
          else {
            gotDivider = true;
          }
        }
        else{
          newPass += stringBuffer[i];
        }
      }

      if (newSsid.length() <= 31 and newPass.length() >= 4){

        File dir = LittleFS.open("/settings");
        if (!dir){
          LittleFS.mkdir("/settings");
        }

        file = LittleFS.open("/settings/device_settings.txt", "w");

        if (file){
          Serial.println(newSsid);
          Serial.println(newPass);
          Serial.println(newOperationMode);
          file.println(newSsid);
          file.println(newPass);
          file.println(newOperationMode);
          file.close();

        }
      }
    }
  }

}



void proccessRequestWifiMain(String(*currentLine), unsigned int(*LineLen)){


  if (*currentLine == "GET /5 HTTP/1.1"){
    task_id = 5;
    allow_exec = true;

  }
  else if (*currentLine == "GET /6 HTTP/1.1"){
    task_id = 6;
    allow_exec = true;

  }
  else if (*currentLine == "GET /4 HTTP/1.1"){
    task_id = 4;
    allow_exec = true;

  }
  else if (*currentLine == "GET /2 HTTP/1.1"){
    task_id = 2;
    allow_exec = true;

  }
  else if (*currentLine == "GET /8 HTTP/1.1"){
    task_id = 8;
    allow_exec = true;

  }
  else if (*currentLine == "GET /1 HTTP/1.1"){
    task_id = 1;
    allow_exec = true;

  }
  else if (*currentLine == "GET /3 HTTP/1.1"){
    task_id = 3;
    allow_exec = true;

  }
  else if (*currentLine == "GET /7 HTTP/1.1"){
    task_id = 7;
    allow_exec = true;

  }
  else if (*currentLine == "GET /9 HTTP/1.1"){
    task_id = 9;
    allow_exec = true;

  }
  else if (*currentLine == "GET /15 HTTP/1.1"){
    task_id = 15;
    allow_exec = true;

  }
  else if (*currentLine == "GET /16 HTTP/1.1"){
    task_id = 16;
    allow_exec = true;

  }
  else if (*currentLine == "GET /17 HTTP/1.1"){
    task_id = 17;
    allow_exec = true;

  }

  else if (*currentLine == "GET /10 HTTP/1.1"){
    task_id = 10;
    allow_exec = true;

  }
  else if (*currentLine == "GET /use_f5 HTTP/1.1"){
    task_id = 11;
    allow_exec = true;

  }
  else if (*currentLine == "GET /12 HTTP/1.1"){
    task_id = 12;
    allow_exec = true;

  }

  else if ((*currentLine).substring(0,15) == "GET /sendenter/") {
    //Serial.println("GOT IT!!");
    char toPrint[(*LineLen-20)];
    for (int i = 0; i <= (*LineLen-24); i++) {
      toPrint[i] = ' ';
    }
    int toPrintPos = 0;
    for (int i = 0; i < (*LineLen-24); i++) {
      //Serial.println((*currentLine)[15+i]);

      if ((*currentLine)[15+i] == '%' and (*currentLine)[15+i+1] == '2' and (*currentLine)[15+i+2] == '0'){
        toPrint[toPrintPos] = ' ';
        i = i + 2;
        toPrintPos += 1;
      }
      else{
        toPrint[toPrintPos] = (*currentLine)[15+i];
        toPrintPos += 1;
      }
    }
    if (!stringBufferInUse){
      stringBufferInUse = true;
      stringBuffer = "";
      for (int i = 0; i <= toPrintPos; i++){
        stringBuffer += toPrint[i];
      }
      task_id = 13;
      stringBufferInUse = false;
      allow_exec = true;
    }
    

  }

  else if (*currentLine == "GET /switch HTTP/1.1"){
    isPPMode = true;
    rgbLedWrite(48,2,1,0);
  }
    else if (*currentLine == "GET /switchback HTTP/1.1"){
    isPPMode = false;
    rgbLedWrite(48,0,0,2);
  }



}



void sendHTMLSettings(NetworkClient(*client),unsigned int * settMode){
  bool hasEnded = false;
  if (*settMode > 100) {
    skipFunk = true;
  }
  else {
    skipFunk = false;
  }
  (*client).println("HTTP/1.1 200 OK");
  (*client).println("Content-type:text/html");
  (*client).println();
  if (!skipFunk) {
    (*client).print("<html><style>h1 {color: blue; text-align: center;font-size: 900%}.main { margin-left: auto;margin-right: auto;width: 100%;table-layout: fixed; height:25%}.text_normal { color: black; text-align: left;font-size: 350%}.hr120 {height:120pt; visibility:hidden;}.hr30 {height:30pt; visibility:hidden;}");
    (*client).print("button {background-color: green; color: white;border: none;padding: 10px 10px 10px 10px;width: 100%;font-size: 450%;}.button_table {background-color: green; color: white;border: none;padding: 10px 10px 10px 10px;width: 100%;font-size: 450%;}.enter_str {background-color: green; color: white;border: none;padding: 10px 10px 10px 10px;height: 100%;width: 100%;font-size: 500%;}");
    (*client).print("td {height: inherit}table { position: relative;} * {touch-action: manipulation;}</style><body>");
  }

  if (*settMode == 0) {
    (*client).print("<h1>Settings</h1><table class=\"main\"><tr><td><button id=\"red\" class=\"js_btn\">RED</button></td><td><button id=\"green\" class=\"js_btn\">GREEN</button></td><td><button id=\"blue\" class=\"js_btn\">BLUE</button></td></tr></table><script>");
  }

  else if (*settMode == 1) {
    (*client).print("<h1>Settings</h1><p class = \"text_normal\"> A set of instructions <br> 1. Instruction 1 <br> 2. Instruction 2 <br> 3. Instruction 3 <br> 4. Instruction 4 <br> 5. Instruction 5 </p><hr class = \"hr120\"><hr class = \"hr120\"><a href=\"/link_st\"><button>Link a new remote</button></a><hr class = \"hr30\"><a href=\"/manage\"><button>Manage remotes</button></a><hr class = \"hr30\"><a href=\"/dev_sett\"><button>Device settings</button></a><script>");
  }

  else if (*settMode == 2) {

  }
  else if (*settMode == 3) {
    (*client).print("<h1>Device <br> settings</h1><hr class = \"hr120\"><table class=\"main\" style=""><tr><td><button id =\"ir_mode\" style=\"font-size: 400%\">Ir remote</button></td><td><button id =\"sta_mode\" style=\"font-size: 400%\">WiFi STA</button></td><td><button id=\"ap_mode\" style=\"font-size: 400%\">WiFi AP</button></td></tr></table>");
    (*client).print("<table><tr><td><input class = \"enter_str\" id=\"enter_str1\"></input></td></tr><tr><td><hr class = \"hr30\"></td></tr><tr><td><input class = \"enter_str\" id=\"enter_str2\"></input></td></tr></table><hr class = \"hr120\"><hr class = \"hr120\"><button1 class =\"enter_str\" id=\"enter_bnt\" style=\"display:flex;width:100%;height: min-content;justify-content: center\">Save settings</button1>");
    (*client).print("<script>function sendEnter(element1, element2) { request = new XMLHttpRequest(); const reqUrl = \"/save_data/\" + element1.value + \"&\" + element2.value; request.open(\"GET\", reqUrl); request.send(null); } const enter_bnt = document.getElementById(\"enter_bnt\"); enter_bnt.addEventListener(\"click\",function() {sendEnter(document.getElementById(\"enter_str1\"),document.getElementById(\"enter_str2\"))});");
  }
  else if (*settMode == 10) {
    (*client).print("<table><td><a href=\"/prev_bnt\" ><button style=\"font-size: 800%;font-weight: bold;\"> &#8592 </button></a></td><td><h1 style=\"position: relative; top: 45px; left:90px;text-align: center;\">Settings</h1></td></table><p style=\"font-size: 650%; color: green; text-align: center; font-weight: bold; margin-bottom: 2px;\"> Set the buttons for</p><p style=\"font-size: 650%; color: green; text-align: center; font-weight: bold; margin-top: 2px;\"> [");
    (*client).print(action_names[settId]);
    (*client).print("] action </p><hr class = \"hr30\"><table class=\"main\"><td><table style= \"padding: 3px;\"><tr><p style=\"font-size: 575%; color: green; text-align: center;font-weight: bold; \" > Main button <br>(on remote)</p></tr><tr><p style=\"font-size: 575%; color: green; text-align: center;font-weight: bold; border-style: solid;\" id=\"main_label\"> Not set </p></tr><tr><button style=\"font-size: 650%;font-weight: bold; \" id=\"main_set\"> ");
    (*client).print("Set </button></tr></table></td><td><table style= \"padding: 3px;\"><tr><p style=\"font-size: 575%; color: green; text-align: center; font-weight: bold; \"> Altenative button <br>(on remote)</p></tr><tr><p style=\"font-size: 575%; color: green; text-align: center; font-weight: bold; border-style: solid;\" id=\"alt_label\"> Not set </p></tr><tr><button style=\"font-size: 650%;font-weight: bold;\" id=\"alt_set\"> Set </button></tr></table></td></table><hr class = ");
    (*client).print("\"hr120\"><a href=\"/next_bnt\" ><button style=\"font-size: 650%;font-weight: bold;\">Save and continue</button></a><script>function sendAndUpdate (element_btn_id,element_label_id) {var xhttp = new XMLHttpRequest();document.getElementById(element_label_id).innerText = \"Waiting\";xhttp.onreadystatechange = function() {if (this.readyState == 4 && this.status == 200) {document.getElementById(element_label_id).innerText = xhttp.responseText;}};");
    (*client).print("xhttp.open(\"GET\", \"/\" + element_btn_id, true);xhttp.send();};var button1 = document.getElementById(\"main_set\");button1.addEventListener(\"click\", function(){sendAndUpdate(\"main_set\",\"main_label\")});var button2 = document.getElementById(\"alt_set\");button2.addEventListener(\"click\", function(){sendAndUpdate(\"alt_set\",\"alt_label\")});");
  }
  
  else if (*settMode == 11){
    (*client).print("<h1>Settings</h1><p style=\"font-size: 650%; color: green; text-align: center; font-weight: bold; margin-bottom: 2px;\">Setup complete, data saved to memory. Please reload your device for changes to take place</p> </body> </html>");
    skipFunk = true;
  }
  else if (*settMode == 101){
    (*client).print("Set");
    *settMode = (unsigned int)10;
  }
  else if (*settMode == 102){
    (*client).print("Failled");
    *settMode = (unsigned int)10;
  }

  if (!skipFunk) {
    (*client).print(" function buttonFunc(element) { request = new XMLHttpRequest(); const reqUrl = \"/\" + element.id; request.open(\"GET\", reqUrl); request.send(null); } const buttons = Array.from(document.getElementsByClassName(\"js_btn\")); buttons.forEach(function(currentBtn){currentBtn.addEventListener(\"click\", function() {buttonFunc(currentBtn)})}); </script> </body> </html>");
  }

  (*client).println();
}


void sendHTMLWiFiMain(NetworkClient(*client),bool * isPPMode) {

  (*client).println("HTTP/1.1 200 OK");
  (*client).println("Content-type:text/html");
  (*client).println();

            // the content of the HTTP response follows the header:
  if (!*isPPMode){
    (*client).print("<html> <style> h1 {color: blue; text-align: center;font-size: 900%} .main { margin-left: auto;margin-right: auto;width: 100%;table-layout: fixed; height:25%} .to_pp {background-color: orange; color: white;border: none;padding: 10px 10px 10px 10px;height: 200px;width: 100%;font-size: 500%; margin-left: auto;margin-right: auto;} .hr120 {height:120pt; visibility:hidden;} .hr30 {height:30pt; visibility:hidden;} button {background-color: green; color: ");

    (*client).print("white;border: none;padding: 10px 10px 10px 10px;height: 100%;width: 100%;font-size: 450%;} .enter_str {background-color: green; color: white;border: none;padding: 10px 10px 10px 10px;height: 100%;width: 100%;font-size: 500%;} td {height: inherit}table { position: relative;}  * {touch-action: manipulation;} </style> <body> <h1>   Controls</h1> <table class = \"main\"> <tr> <td><button id=\"1\">Win + r</button></td> <td><button id=\"2\">Up</button></td> ");


    (*client).print("<td><button id=\"3\">Google</button></td> </tr> <tr> <td><button id=\"4\">Left</button></td> <td><button id=\"5\" >  Click  </button></td> <td><button id=\"6\" >Right</button></td> </tr> <tr> <td><button id=\"7\">Escape</button></td> <td><button id=\"8\">Down</button></td> <td><button id=\"9\">Enter</button></td> </tr><tr><td><hr class = \"hr30\"></td></tr><tr><td><button id=\"15\">Tab</button></td>");

    (*client).print("<td><button id=\"16\">Minimise</button></td><td><button id=\"17\">B-space</button></td></tr> </table> <hr class = \"hr30\"> <table> <tr> <td><input class = \"enter_str\" id=\"enter_str\"></input></td> <td></td> <td><button1 class =\"enter_str\" id=\"enter_bnt\">Enter</button1></td> </tr> </table>");

    (*client).print("<hr class = \"hr120\"> <hr class = \"hr120\"> <hr class = \"hr120\"> <hr class = \"hr120\"> <a href=\"/switch\"><button class=\"to_pp\">Switch to Presentation mode</button></a><script> function buttonFunc(element) { request = new XMLHttpRequest(); const reqUrl = \"/\" + element.id; request.open(\"GET\", reqUrl); request.send(null); window.navigator.vibrate(200);} ");

    (*client).print("function sendEnter(element) { request = new XMLHttpRequest(); const reqUrl = \"/sendenter/\" + element.value; request.open(\"GET\", reqUrl); request.send(null); } const buttons = document.querySelectorAll(\"button\");  buttons.forEach(function(currentBtn){currentBtn.addEventListener(\"click\", function() {buttonFunc(currentBtn)})}); const enter_bnt = document.getElementById(\"enter_bnt\"); enter_bnt.addEventListener(\"click\",function() ");

    (*client).print("{sendEnter(document.getElementById(\"enter_str\"))}); </script> </body> </html>");


  }
  else if (*isPPMode) {
    (*client).print("<html><style>h1 {color: blue; text-align: center;font-size: 900%}.main { margin-left: auto;margin-right: auto;}.to_pp {background-color: orange; color: white;border: none;padding: 10px 10px 10px 10px;height: 200px;width: 100%;font-size: 500%; margin-left: auto;margin-right: auto;}hr {height:120pt; visibility:hidden;}");
    (*client).print("button {background-color: green; color: white;border: none;padding: 10px 10px 10px 10px;height: 450px;width: 450px;font-size: 500%;}td {height: inherit}table { position: relative;}.startpp{background-color: green; color: white;border: none;padding: 10px 10px 10px 10px;height: 200px;width: 100%;font-size: 500%;} * {touch-action: manipulation;}</style>");
    (*client).print("<body><h1>Presentation</h1><button class=\"startpp\" id=\"use_f5\">Start</button><hr><hr><table class = \"main\"><tr><td><button id=\"10\">Back</button></td><td><button id=\"12\">Forward</button></tr>");
    (*client).print("</table><hr><hr><a href=\"/switchback\"><button class=\"to_pp\">Switch to Normal mode</button></a><script>function buttonFunc(element) {request = new XMLHttpRequest();const reqUrl = \"/\" + element.id;request.open(\"GET\", reqUrl,false);request.send(null);window.navigator.vibrate(200);} const buttons = document.querySelectorAll(\'button\'); buttons.forEach(function(currentBtn){currentBtn.addEventListener(\'click\', function() {buttonFunc(currentBtn)})})");
    (*client).print("</script></body></html>");
  }

  (*client).println();


}


void loopSettings() {
  NetworkClient client = server.accept();
  if (client) {
    String recivedLine = "";
    while (client.connected()) {    // loop while the client's connected
      if (client.available()) {     // if there's bytes to read from the client,
        char c = client.read();
        if (c == '\n') {
          if (recivedLine.length() == 0) {

            sendHTMLSettings(&client,&settingMode);

            break;
          }
          else {
            //Serial.println(recivedLine);
            processRequestSettings(&recivedLine);
            recivedLine = "";
          }
        }
        else {
          if (c != '\r'){
            recivedLine += c;
          }
        }
      }
    }
    client.stop();
  }
}

void setup() {
  Serial.begin(115200);
  delay(10);
  IrReceiver.begin(4,false);
  if (!LittleFS.begin()) {
    Serial.println("LittleFS failled");
  }
  pinMode(4,INPUT_PULLUP);
  pinMode(1,INPUT_PULLUP);
  pinMode(8,INPUT_PULLUP);
  pinMode(6,OUTPUT);
  pinMode(7,OUTPUT);
  digitalWrite(6, HIGH);
  digitalWrite(7, LOW);
  Serial.println("Working");

  //pinMode(13,INPUT_PULLUP);
  delay(10);

  rgbLedWrite(RGB_BUILTIN, 0, 0, 0);
  
  xTaskCreatePinnedToCore(
    controlMain,
    "MainControl",
    10000,
    NULL,
    1,
    &ControlM,
    0);       
  delay(100);

  // if (!digitalRead(13)){
  //   setupSettings();
  // }
  // else {
  //   setupMain();
  // }

  file = LittleFS.open("/settings/device_settings.txt", "r");
  if (file){
    Serial.println("Lol");
    int currChar;
    targetSsid[0] = '\0';
    int ssidCount = 0;
    targetPassword[0] = '\0';
    int passCount = 0;
    String buffer = "";
    while (file.available()){

      currChar = file.read();

      if (not (currChar == '\n') and not (currChar == '\r')){
        targetSsid[ssidCount] = (char)currChar;
        targetSsid[ssidCount+1] = '\0';
        ssidCount += 1;
      }
      if (currChar == '\n'){
        break;
      }

    }
    while (file.available()){

      currChar = file.read();
      if (not (currChar == '\n') and not (currChar == '\r')){
        targetPassword[passCount] = (char)currChar;
        targetPassword[passCount+1] = '\0';
        passCount += 1;
      }
      if (currChar == '\n'){
        break;
      }

    }
    while (file.available()){

      currChar = file.read();
      if (not (currChar == '\n') and not (currChar == '\r')){
        buffer += (char)currChar;
      }
      if (currChar == '\n'){
        break;
      }

    }
    operationMode = strtoul(buffer.c_str(),NULL,10);
    Serial.println(targetSsid);
    Serial.println(targetPassword);
    Serial.println(operationMode);
    file.close();

  }
  file.readStringUntil('\n');
  Serial.println(touchRead(8));
  if (touchRead(8) > 50000 ){
    setupSettings();
    startLoop = true;
  }
  else {
    if (operationMode == 0) {
      setupMainIr();
    }
    else {
      setupWiFi();
    }

    startLoop = true;
  }
}


void loopMainIr() {
  if(IrReceiver.decode()) {
      IrReceiver.resume();
      task_id = 0;
      Serial.println(IrReceiver.decodedIRData.decodedRawData);

      unsigned long * ir_index;
      ir_index = std::find(irCodeList,irCodeList+12,(unsigned long)IrReceiver.decodedIRData.decodedRawData);

      if (*ir_index == 1 or *ir_index == 0) {
        ir_index = std::find(irCodeListAlt,irCodeListAlt+12,(unsigned long)IrReceiver.decodedIRData.decodedRawData);

        if (*ir_index != 1 and *ir_index != 0) {
          task_id = std::distance(irCodeListAlt,ir_index)+1;

        }
      }
      else {
        task_id = std::distance(irCodeList,ir_index)+1;

      }

      if (task_id >= 1 and task_id <= 11){

        //Serial.println(action_names[task_id-1]);

      }
      //Serial.println(*ir_index);
      Serial.println(task_id);

      allow_exec = true;
    }
}
void loopMainWiFi() {

  NetworkClient client = server.accept();  // listen for incoming clients

  if (client) {                     // if you get a client,
    String currentLine = "";        // make a String to hold incoming data from the client
    unsigned int LineLen = 0;
    while (client.connected()) {    // loop while the client's connected
      if (client.available()) {     // if there's bytes to read from the client,
        char c = client.read();     // read a byte, then
        if (c == '\n') {            // if the byte is a newline character

          // if the current line is blank, you got two newline characters in a row.
          // that's the end of the client HTTP request, so send a response:
          if (currentLine.length() == 0) {
            
            sendHTMLWiFiMain(&client,&isPPMode);

            break;
          } else {  // if you got a newline, then clear currentLine:
            proccessRequestWifiMain(&currentLine, &LineLen);
            currentLine = "";
            LineLen = 0;
          }
        } else if (c != '\r') {  // if you got anything else but a carriage return character,
          currentLine += c;      // add it to the end of the currentLine
          LineLen += 1;
        }

      }
    }
    // close the connection:
    client.stop();
  }



}


void loop() {

  if (startLoop){

    if (!isSetupMode) {

      if (operationMode == 0) {
        loopMainIr();
      }

      if (operationMode == 1 or operationMode == 2){
        loopMainWiFi();
      }

    }
    else {
      loopSettings();
    }

  }
}


