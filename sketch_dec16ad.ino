#include <WiFi.h>
#include <WebServer.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>


const char* ssid = "Esp";
const char* password = "12345678";

WebServer server(80);



#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

Adafruit_SSD1306 display(
  SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1
);




#define TRIG1 5
#define ECHO1 18


#define TRIG2 19
#define ECHO2 23


#define RAIN_PIN 27
#define BUZZER 26
#define TDS_PIN 34



const float DRAIN_DEPTH1 = 50.0;
const float DRAIN_DEPTH2 = 50.0;

const float TDS_LIMIT = 1000.0;



float distance1 = -1;
float distance2 = -1;

float level1 = -1;
float level2 = -1;

float tdsVoltage = 0;
float tdsValue = 0;

bool raining = false;
bool alarmState = false;

String condition = "STARTING";



float readDistance(int trig, int echo) {

  digitalWrite(trig, LOW);
  delayMicroseconds(3);

  digitalWrite(trig, HIGH);
  delayMicroseconds(10);

  digitalWrite(trig, LOW);

  unsigned long duration =
    pulseIn(echo, HIGH, 30000);

  if (duration == 0) return -1;

  float cm = duration * 0.0343 / 2.0;

  if (cm < 2 || cm > 400) return -1;

  return cm;
}



float waterLevel(float distance, float depth) {

  if (distance < 0) return -1;

  float percentage =
    ((depth - distance) / depth) * 100.0;

  return constrain(percentage, 0.0, 100.0);
}



void readRain() {


  raining = (digitalRead(RAIN_PIN) == LOW);
}



void readTDS() {

  // ESP32 calibrated ADC voltage in millivolts

  int millivolts = analogReadMilliVolts(TDS_PIN);

  tdsVoltage = millivolts / 1000.0;

  float v = tdsVoltage;

 

  tdsValue =
    (133.42 * v * v * v
    - 255.86 * v * v
    + 857.39 * v) * 0.5;

  if (tdsValue < 0) {
    tdsValue = 0;
  }
}



void classifyDrain() {

  alarmState = false;

  if (level1 < 0 || level2 < 0) {

    condition = "SENSOR ERROR";
  }

  else if (level1 >= 85 || level2 >= 85) {

    condition = "CRITICAL FLOOD";
    alarmState = true;
  }

  else if (
    abs(level1 - level2) >= 25 &&
    max(level1, level2) >= 35
  ) {

    condition = "POSSIBLE BLOCKAGE";
    alarmState = true;
  }

  else if (
    level1 >= 60 ||
    level2 >= 60 ||
    (raining && max(level1, level2) >= 45)
  ) {

    condition = "WARNING";
  }

  else if (tdsValue >= TDS_LIMIT) {

    condition = "WATER QUALITY ALERT";
    alarmState = true;
  }

  else {

    condition = "NORMAL";
  }
}

-

void updateOLED() {

  display.clearDisplay();

  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);

  display.setCursor(0, 0);
  display.println("DRAIN-TWIN AI");

  display.setCursor(0, 12);
  display.print("Drain 1: ");

  if (level1 < 0) {
    display.println("ERROR");
  } else {
    display.print(level1, 1);
    display.println("%");
  }

  display.setCursor(0, 23);
  display.print("Drain 2: ");

  if (level2 < 0) {
    display.println("ERROR");
  } else {
    display.print(level2, 1);
    display.println("%");
  }

  display.setCursor(0, 34);
  display.print("Rain: ");
  display.println(raining ? "YES" : "NO");

  display.setCursor(0, 45);
  display.print("TDS: ");
  display.print(tdsValue, 0);
  display.println(" ppm");

  display.setCursor(0, 56);
  display.println(condition);

  display.display();
}

-

void handleRoot() {

  String page = R"rawliteral(
<!DOCTYPE html>
<html>
<head>

<meta name="viewport"
content="width=device-width, initial-scale=1">

<title>DRAIN-TWIN AI</title>

<style>

body {
  background:#101827;
  color:white;
  font-family:Arial;
  text-align:center;
  margin:15px;
}

h2 {
  color:#38bdf8;
}

.card {
  background:#1e293b;
  padding:18px;
  margin:12px auto;
  border-radius:12px;
  max-width:400px;
}

.value {
  color:#38bdf8;
  font-size:27px;
  font-weight:bold;
}

</style>
</head>

<body>

<h2>DRAIN-TWIN AI</h2>

<p>Smart Urban Drainage Monitoring</p>

<div class="card">
<h3>Drainage Point 1</h3>
<div class="value" id="l1">--</div>
</div>

<div class="card">
<h3>Drainage Point 2</h3>
<div class="value" id="l2">--</div>
</div>

<div class="card">
<h3>Rain Monitoring</h3>
<div class="value" id="rain">--</div>
</div>

<div class="card">
<h3>Water Quality</h3>
<div class="value" id="tds">--</div>
<p>TDS (ppm)</p>
</div>

<div class="card">
<h3>Drainage Status</h3>
<div class="value" id="status">
Connecting...
</div>
</div>

<script>

async function updateData() {

  try {

    let response = await fetch('/data');

    let d = await response.json();

    document.getElementById('l1').innerText =
      d.level1 < 0 ? 'ERROR' : d.level1 + '%';

    document.getElementById('l2').innerText =
      d.level2 < 0 ? 'ERROR' : d.level2 + '%';

    document.getElementById('rain').innerText =
      d.rain ? 'RAIN DETECTED' : 'NO RAIN';

    document.getElementById('tds').innerText =
      d.tds + ' ppm';

    document.getElementById('status').innerText =
      d.condition;

  }

  catch(error) {

    document.getElementById('status').innerText =
      'Connection Error';

  }

}

setInterval(updateData, 1500);

updateData();

</script>

</body>
</html>
)rawliteral";

  server.send(200, "text/html", page);
}

// ------------ JSON SENSOR DATA ------------

void handleData() {

  String json = "{";

  json += "\"level1\":" + String(level1, 1) + ",";

  json += "\"level2\":" + String(level2, 1) + ",";

  json += "\"rain\":" +
    String(raining ? "true" : "false") + ",";

  json += "\"tds\":" + String(tdsValue, 1) + ",";

  json += "\"condition\":\"" + condition + "\"";

  json += "}";

  server.send(200, "application/json", json);
}

// ------------ SETUP ------------

void setup() {

  Serial.begin(115200);

  // Ultrasonic pins
  pinMode(TRIG1, OUTPUT);
  pinMode(ECHO1, INPUT);

  pinMode(TRIG2, OUTPUT);
  pinMode(ECHO2, INPUT);


  pinMode(RAIN_PIN, INPUT);


  pinMode(BUZZER, OUTPUT);
  digitalWrite(BUZZER, LOW);

  
  analogReadResolution(12);
  analogSetPinAttenuation(
    TDS_PIN, ADC_11db
  );

  Wire.begin(21, 22);

  if (!display.begin(
    SSD1306_SWITCHCAPVCC, 0x3C
  )) {

    Serial.println("OLED ERROR");

  }

  else {

    display.clearDisplay();

    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);

    display.setCursor(0, 10);

    display.println("DRAIN-TWIN AI");
    display.println("Starting...");

    display.display();
  }

  WiFi.mode(WIFI_AP);

  WiFi.softAP(ssid, password);

  Serial.println();
  Serial.println("DRAIN-TWIN AI STARTED");

  Serial.print("Dashboard IP: ");

  Serial.println(WiFi.softAPIP());

  
  server.on("/", handleRoot);

  server.on("/data", handleData);

  server.begin();

  Serial.println("Web server started");
}



void loop() {

  server.handleClient();

  static unsigned long lastRead = 0;

  if (millis() - lastRead >= 1500) {

    lastRead = millis();

    
    distance1 = readDistance(TRIG1, ECHO1);

    delay(70);

    // Drain 2
    distance2 = readDistance(TRIG2, ECHO2);

    
    level1 = waterLevel(
      distance1, DRAIN_DEPTH1
    );

    level2 = waterLevel(
      distance2, DRAIN_DEPTH2
    );

    
    readRain();

    readTDS();

    
    classifyDrain();

   
    digitalWrite(
      BUZZER,
      alarmState ? HIGH : LOW
    );

    
    updateOLED();

    
    Serial.println("--------------------");

    Serial.print("Drain 1: ");
    Serial.println(level1);

    Serial.print("Drain 2: ");
    Serial.println(level2);

    Serial.print("Rain: ");
    Serial.println(raining);

    Serial.print("TDS: ");
    Serial.println(tdsValue);

    Serial.print("Status: ");
    Serial.println(condition);
  }
}