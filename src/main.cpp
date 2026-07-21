#include <Arduino.h>
#include <ESP32Servo.h>
#include <WiFi.h>
#include <AsyncTCP.h>
#include <ESPAsyncWebServer.h>
#include "secrets.h"

// declaring servos
Servo shoulder;
Servo elbow;

// motors' initial poisitions
int theta1 = 90;
int theta2 = 90;

// set up websocket
AsyncWebServer server(80);
AsyncWebSocket ws("/ws");
void onMessage(AsyncWebSocket *server, AsyncWebSocketClient *client,
AwsEventType type, void *arg, uint8_t *data, size_t len) {
    if (type == WS_EVT_DATA) {
        String msg = String((char *)data).substring(0, len);
        Serial.println(msg);
        if (msg.startsWith("shoulder:")) {
            theta1 = msg.substring(9).toInt();
            shoulder.write(theta1);
          } else if (msg.startsWith("elbow:")) {
            theta2 = msg.substring(6).toInt();
            elbow.write(theta2);
          }
        }
}

// declare the HTML page
const char *page = R"rawhtml(
<!DOCTYPE html>
<html>
<head>
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <link rel="icon" href="data:,">
  <style>
    body {
      text-align: center;
      font-family: "Trebuchet MS", Arial;
      margin-left:auto;
      margin-right:auto;
    }
    .slider {
      width: 325px;
    }
  </style>
  <script src="https://ajax.googleapis.com/ajax/libs/jquery/3.3.1/jquery.min.js"></script>
</head>
<body>
  <h1>Robotic arm control</h1>

  <p>Shoulder position: <span id="shoulderPos"></span></p>
  <input type="range" min="0" max="180" class="slider" id="shoulderSlider" onchange="sendShoulder(this.value)"/>

  <p>Elbow position: <span id="elbowPos"></span></p>
  <input type="range" min="0" max="180" class="slider" id="elbowSlider" onchange="sendElbow(this.value)"/>

  <script>
    var currentShoulder = 90;
    var currentElbow = 90;

    var shoulderSlider = document.getElementById("shoulderSlider");
    var elbowSlider = document.getElementById("elbowSlider");
    var shoulderP = document.getElementById("shoulderPos");
    var elbowP = document.getElementById("elbowPos");

    var ws = new WebSocket("ws://" + location.host + "/ws");

    shoulderP.innerHTML = shoulderSlider.value;
    elbowP.innerHTML = elbowSlider.value;

    shoulderSlider.oninput = function() { shoulderP.innerHTML = this.value; }
    elbowSlider.oninput = function() { elbowP.innerHTML = this.value; }

    $.ajaxSetup({timeout:1000});

    function sendShoulder(pos) {
      currentShoulder = pos;
      ws.send("shoulder:" + pos);
    }
    function sendElbow(pos) {
      currentElbow = pos;
      ws.send("elbow:" + pos);
    }
  </script>
</body>
</html>
)rawhtml";

void setup() {
    delay(3000);

    // starting serial monitor
    Serial.begin(115200);

    // setting up wifi
    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
    while(WiFi.status() != WL_CONNECTED) {
        delay(500);
        Serial.print(".");
    }
    Serial.println();
    Serial.println(WiFi.localIP());

    // setting up websocket server
    ws.onEvent(onMessage);
    server.addHandler(&ws);
    server.on("/", HTTP_GET, [](AsyncWebServerRequest *request){
      request->send(200, "text/html", page);
    });
    server.begin();

    // initializing servos
    shoulder.attach(15);
    elbow.attach(16);
}

void loop() {
  ws.cleanupClients(); // remove disconnected clients

  // limit motors range
  theta1 = constrain(theta1, 0, 180);
  theta2 = constrain(theta2, 0, 180);
}