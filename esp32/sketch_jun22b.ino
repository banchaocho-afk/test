#include <WiFi.h>
#include <WebServer.h>

const char* ssid = "Meomaybe";
const char* password = "123456789";

WebServer server(80);

int waterLevel = 0;
String warningText = "AN TOAN";
String inputString = "";

/* ================= HTML ================= */

const char htmlPage[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html>

<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1.0">

<title>GIAM SAT MUC NUOC</title>

<style>

body{
font-family:Arial, sans-serif;
background:#f2f2f2;
text-align:center;
margin-top:40px;
}

.container{
background:white;
padding:30px;
border-radius:15px;
box-shadow:0 0 15px rgba(0,0,0,0.2);
display:inline-block;
min-width:350px;
}

h1{
color:#333;
}

.value{
font-size:80px;
font-weight:bold;
color:#007bff;
}

.warning{
font-size:40px;
font-weight:bold;
margin-top:20px;
}

</style>

</head>

<body>

<div class="container">

<h1>GIAM SAT MUC NUOC</h1>

<h3>Muc nuoc hien tai</h3>

<div class="value">
<span id="water">0</span> cm
</div>

<h3>Trang thai</h3>

<div class="warning" id="warning">
AN TOAN
</div>

</div>

<script>

setInterval(function(){

fetch('/status')
.then(response => response.json())
.then(data => {

document.getElementById("water").innerText =
data.water;

document.getElementById("warning").innerText =
data.warning;

if(data.warning=="NGUY HIEM")
{
document.getElementById("warning").style.color="red";
}
else if(data.warning=="CANH BAO")
{
document.getElementById("warning").style.color="orange";
}
else
{
document.getElementById("warning").style.color="green";
}

});

},500);

</script>

</body>
</html>
)rawliteral";

/* ================= WEB ================= */

void handleRoot()
{
  server.send(200,"text/html",htmlPage);
}

void handleStatus()
{
  String json = "{";

  json += "\"water\":";
  json += waterLevel;
  json += ",";

  json += "\"warning\":\"";
  json += warningText;
  json += "\"";

  json += "}";

  server.send(200,"application/json",json);
}

/* ================= SETUP ================= */

void setup()
{
  Serial.begin(115200);

  // UART2 nhận dữ liệu từ STM32
  Serial2.begin(
      115200,
      SERIAL_8N1,
      16,   // RX2
      17    // TX2
  );

  Serial.println();
  Serial.println("Dang ket noi WiFi...");

  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid,password);

  while(WiFi.status()!=WL_CONNECTED)
  {
    delay(500);
    Serial.print(".");
  }

  Serial.println();
  Serial.println("Da ket noi WiFi");

  Serial.print("IP: ");
  Serial.println(WiFi.localIP());

  server.on("/",handleRoot);
  server.on("/status",handleStatus);

  server.begin();

  Serial.println("Web Server Ready");
}

/* ================= LOOP ================= */

void loop()
{
  server.handleClient();

  while(Serial2.available())
  {
    char inChar = (char)Serial2.read();

    inputString += inChar;

    if(inChar == '\n')
    {
      inputString.trim();

      if(inputString.startsWith("DIST:"))
      {
        String valStr =
          inputString.substring(5);

        waterLevel =
          valStr.toInt();

        if(waterLevel >= 15)
        {
          warningText = "NGUY HIEM";
        }
        else if(waterLevel >= 10)
        {
          warningText = "CANH BAO";
        }
        else
        {
          warningText = "AN TOAN";
        }

        Serial.print("Muc nuoc: ");
        Serial.print(waterLevel);
        Serial.print(" cm | ");
        Serial.println(warningText);
      }

      inputString = "";
    }
  }
}