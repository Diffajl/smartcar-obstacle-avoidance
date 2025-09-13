#include <WiFi.h>
#include <WebServer.h>
#include <ArduinoJson.h>
#include <modules/motorDriver.cpp>

const uint8_t enaLeft = 25;
const uint8_t in1Left = 26;
const uint8_t in2Left = 27;
const uint8_t in3Left = 12;
const uint8_t in4Left = 13;
const uint8_t enbLeft = 14;

const uint8_t enaRight = 23;
const uint8_t in1Right = 22;
const uint8_t in2Right = 21;
const uint8_t in3Right = 19;
const uint8_t in4Right = 18;
const uint8_t enbRight = 5;

const int motorsPin[] = {enaLeft, enbLeft, in1Left, in2Left, in3Left, in4Left, enaRight, enbRight, in1Right, in2Right, in3Right, in4Right};

const char index_html[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="en">

<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>SMART CONTROLLER</title>
    <style>
        body {
            margin: 0;
            font-family: sans-serif;
            background: linear-gradient(to bottom right, #f3f4f6, #ffffff, #e5e7eb);
            min-height: 100vh;
            display: flex;
            flex-direction: column;
            align-items: center;
        }

        /* Navbar */
        nav {
            width: 100%;
            background: #fff;
            box-shadow: 0 2px 6px rgba(0, 0, 0, 0.1);
            position: fixed;
            top: 0;
            left: 0;
            padding: 12px 20px;
            display: flex;
            justify-content: space-between;
            align-items: center;
            z-index: 50;
        }

        nav h1 {
            font-size: 1.5rem;
            font-weight: bold;
            color: #ef4444;
        }

        #statusConnected {
            font-size: 0.9rem;
            color: #ef4444;
        }

        /* Spacer */
        .spacer {
            height: 70px;
        }

        /* Card Controller */
        .card {
            background: #fff;
            border-radius: 16px;
            box-shadow: 0 6px 20px rgba(0, 0, 0, 0.1);
            padding: 24px;
            max-width: 400px;
            width: 100%;
            margin: 16px;
        }

        /* Button General */
        button {
            border: none;
            cursor: pointer;
            border-radius: 12px;
            padding: 12px 20px;
            font-size: 1rem;
            font-weight: 500;
            display: flex;
            align-items: center;
            justify-content: center;
            color: white;
            box-shadow: 0 4px 10px rgba(0, 0, 0, 0.1);
            transition: transform 0.2s ease, background 0.2s ease;
        }

        button:hover {
            transform: scale(1.05);
        }

        /* Colors */
        .btn-red {
            background: #ef4444;
        }

        .btn-red:hover {
            background: #dc2626;
        }

        .btn-gray {
            background: #6b7280;
        }

        .btn-gray:hover {
            background: #4b5563;
        }

        /* Layout control */
        .control-container {
            display: flex;
            justify-content: space-between;
            align-items: center;
            margin-bottom: 24px;
        }

        .control-col {
            display: flex;
            flex-direction: column;
            gap: 12px;
        }

        .control-row {
            display: flex;
            flex-direction: row;
            gap: 12px;
        }

        /* Speed Control */
        .speed-section {
            border-top: 1px solid #e5e7eb;
            padding-top: 16px;
            margin-bottom: 20px;
        }

        .speed-title {
            font-size: 1.1rem;
            font-weight: 600;
            color: #374151;
            text-align: center;
            margin-bottom: 12px;
        }

        .speed-options {
            display: flex;
            flex-wrap: wrap;
            justify-content: center;
            gap: 10px;
        }

        .speed-label {
            display: flex;
            align-items: center;
            gap: 6px;
            background: #f3f4f6;
            padding: 6px 12px;
            border-radius: 8px;
            font-size: 0.95rem;
            cursor: pointer;
            transition: background 0.2s;
        }

        .speed-label:hover {
            background: #e5e7eb;
        }

        /* Mode */
        .mode-section {
            display: flex;
            flex-direction: column;
            align-items: center;
        }

        .mode-title {
            font-size: 1.1rem;
            font-weight: 600;
            color: #374151;
            margin-bottom: 12px;
        }

        .btn-gradient {
            background: linear-gradient(to right, #ef4444, #dc2626);
        }

        .btn-gradient:hover {
            background: linear-gradient(to right, #dc2626, #b91c1c);
        }
    </style>
</head>

<body>
    <!-- Navbar -->
    <nav>
        <h1>SMARTCAR CONTROLLER</h1>
    </nav>

    <!-- Spacer -->
    <div class="spacer"></div>

    <!-- Card Controller -->
    <div class="card">
        <!-- Controller -->
        <div class="control-container">
            <!-- Forward & Reverse -->
            <div class="control-col">
                <button id="forward" class="btn-red">⬆️ Forward</button>
                <button id="reverse" class="btn-red">⬇️ Reverse</button>
            </div>

            <!-- Left & Right -->
            <div class="control-row">
                <button id="left" class="btn-red">⬅️ Left</button>
                <button id="right" class="btn-red">➡️ Right</button>
            </div>
        </div>

        <!-- Speed Control -->
        <div class="speed-section">
            <h2 class="speed-title">⚡ Speed Control</h2>
            <div class="speed-options">
                <label class="speed-label"><input type="radio" name="speed" value="180" checked> 180</label>
                <label class="speed-label"><input type="radio" name="speed" value="200"> 200</label>
                <label class="speed-label"><input type="radio" name="speed" value="220"> 220</label>
                <label class="speed-label"><input type="radio" name="speed" value="240"> 240</label>
                <label class="speed-label"><input type="radio" name="speed" value="255"> 255</label>
            </div>
        </div>

        <!-- Mode -->
        <div class="mode-section">
            <h2 class="mode-title">🎮 Mode</h2>
            <button id="obstacle" class="btn-gradient" onClick="setObstacleMode()">Obstacle Avoidance</button>
        </div>
    </div>

    <script>
        const buttons = [
            document.getElementById("forward"),
            document.getElementById("reverse"),
            document.getElementById("left"),
            document.getElementById("right")
        ];
        var obstacleMode = false;
        var humanFollowingMode = false;
        const apiEndpoint = "http://192.168.4.1";
        // const apiEndpoint = "http://192.168.1.21";
        // const apiEndpoint = "http://192.168.1.15";
        function getSelectedSpeed() {
            const speed = document.querySelector('input[name="speed"]:checked').value;
            return parseInt(speed);
        }
        function setObstacleMode() {
            obstacleMode = !obstacleMode;
            // fetch(apiEndpoint + "/handleObstacle", {
            fetch("/handleObstacle", {
                method: "POST",
                headers: { "Content-Type": "application/json" },
                body: JSON.stringify({ state: obstacleMode })
            })
                .then(res => res.text())   // ⬅️ HARUS pake () biar fungsi `text()` kepanggil
                .then(console.log);
            if (obstacleMode === true) {
                document.getElementById("obstacle").style.backgroundColor = "blue";
            } else {
                document.getElementById("obstacle").style.backgroundColor = "red";
            }
            console.log(`Mode: ${obstacleMode}`);
        }
        // desktop
        // forward
        buttons[0].addEventListener("mousedown", () => {
            const speed = getSelectedSpeed();
            // fetch(apiEndpoint + "/handleForward", {
            fetch("/handleForward", {
                method: "POST",
                headers: { "Content-Type": "application/json" },
                body: JSON.stringify({ state: true, speed: speed })
            })
                .then(res => res.text())
                .then(console.log);
            console.log("FORWARD", speed);
        });
        buttons[0].addEventListener("mouseup", () => {
            // fetch(apiEndpoint + "/handleForward", {
            fetch("/handleForward", {
                method: "POST",
                headers: { "Content-Type": "application/json" },
                body: JSON.stringify({ state: false })
            })
                .then(res => res.text())
                .then(console.log);
            console.log("STOP FORWARD");
        });
        // reverse
        buttons[1].addEventListener("mousedown", () => {
            const speed = getSelectedSpeed();
            // fetch(apiEndpoint + "/handleReverse", {
            fetch("/handleReverse", {
                method: "POST",
                headers: { "Content-Type": "application/json" },
                body: JSON.stringify({ state: true, speed: speed })
            })
                .then(res => res.text())
                .then(console.log);
            console.log("reverse", speed);
            console.log("reverse");
        });
        buttons[1].addEventListener("mouseup", () => {
            console.log("not reverse");
            // fetch(apiEndpoint + "/handleReverse", {
            fetch("/handleReverse", {
                method: "POST",
                headers: { "Content-Type": "application/json" },
                body: JSON.stringify({ state: false })
            })
                .then(res => res.text())
                .then(console.log);
            console.log("STOP reverse");
        });
        // left
        buttons[2].addEventListener("mousedown", () => {
            const speed = getSelectedSpeed();
            // fetch(apiEndpoint + "/handleTurnLeft", {
            fetch("/handleTurnLeft", {
                method: "POST",
                headers: { "Content-Type": "application/json" },
                body: JSON.stringify({ state: true, speed: speed })
            })
                .then(res => res.text())
                .then(console.log);
            console.log("LEFT", speed);
            console.log("left");
        });
        buttons[2].addEventListener("mouseup", () => {
            // fetch(apiEndpoint + "/handleTurnLeft", {
            fetch("/handleTurnLeft", {
                method: "POST",
                headers: { "Content-Type": "application/json" },
                body: JSON.stringify({ state: false })
            })
                .then(res => res.text())
                .then(console.log);
            console.log("STOP left");
            console.log("not left");
        });
        // right
        buttons[3].addEventListener("mousedown", () => {
            const speed = getSelectedSpeed();
            // fetch(apiEndpoint + "/handleTurnRight", {
            fetch("/handleTurnRight", {
                method: "POST",
                headers: { "Content-Type": "application/json" },
                body: JSON.stringify({ state: true, speed: speed })
            })
                .then(res => res.text())
                .then(console.log);
            console.log("RIGHT", speed);
            console.log("right");
        });
        buttons[3].addEventListener("mouseup", () => {
            // fetch(apiEndpoint + "/handleTurnRight", {
            fetch("/handleTurnRight", {
                method: "POST",
                headers: { "Content-Type": "application/json" },
                body: JSON.stringify({ state: false })
            })
                .then(res => res.text())
                .then(console.log);
            console.log("STOP right");
            console.log("not right");
        });
        // mobile
        buttons[0].addEventListener("touchstart", () => {
            const speed = getSelectedSpeed();
            fetch("/handleForward", {
            // fetch(apiEndpoint + "/handleForward", {
                method: "POST",
                headers: { "Content-Type": "application/json" },
                body: JSON.stringify({ state: true, speed: speed })
            })
                .then(res => res.text())
                .then(console.log);
            console.log("FORWARD", speed);
        });
        buttons[0].addEventListener("touchend", () => {
            fetch("/handleForward", {
            // fetch(apiEndpoint + "/handleForward", {
                method: "POST",
                headers: { "Content-Type": "application/json" },
                body: JSON.stringify({ state: false })
            })
                .then(res => res.text())
                .then(console.log);
            console.log("STOP FORWARD");
        });
        buttons[1].addEventListener("touchstart", () => {
            const speed = getSelectedSpeed();
            // fetch(apiEndpoint + "/handleReverse", {
            fetch("/handleReverse", {
                method: "POST",
                headers: { "Content-Type": "application/json" },
                body: JSON.stringify({ state: true, speed: speed })
            })
                .then(res => res.text())
                .then(console.log);
            console.log("reverse", speed);
            console.log("reverse");
        });
        buttons[1].addEventListener("touchend", () => {
            console.log("not reverse");
            fetch("/handleReverse", {
            // fetch(apiEndpoint + "/handleReverse", {
                method: "POST",
                headers: { "Content-Type": "application/json" },
                body: JSON.stringify({ state: false })
            })
                .then(res => res.text())
                .then(console.log);
            console.log("STOP reverse");
        });
        buttons[2].addEventListener("touchstart", () => {
            const speed = getSelectedSpeed();
            // fetch(apiEndpoint + "/handleTurnLeft", {
            fetch("/handleTurnLeft", {
                method: "POST",
                headers: { "Content-Type": "application/json" },
                body: JSON.stringify({ state: true, speed: speed })
            })
                .then(res => res.text())
                .then(console.log);
            console.log("LEFT", speed);
            console.log("left");
        });
        buttons[2].addEventListener("touchend", () => {
            // fetch(apiEndpoint + "/handleTurnLeft", {
            fetch("/handleTurnLeft", {
                method: "POST",
                headers: { "Content-Type": "application/json" },
                body: JSON.stringify({ state: false })
            })
                .then(res => res.text())
                .then(console.log);
            console.log("STOP left");
            console.log("not left");
        });
        buttons[3].addEventListener("touchstart", () => {
            const speed = getSelectedSpeed();
            // fetch(apiEndpoint + "/handleTurnRight", {
            fetch("/handleTurnRight", {
                method: "POST",
                headers: { "Content-Type": "application/json" },
                body: JSON.stringify({ state: true, speed: speed })
            })
                .then(res => res.text())
                .then(console.log);
            console.log("RIGHT", speed);
            console.log("right");

        });
        buttons[3].addEventListener("touchend", () => {
            fetch("/handleTurnRight", {
            // fetch(apiEndpoint + "/handleTurnRight", {
                method: "POST",
                headers: { "Content-Type": "application/json" },
                body: JSON.stringify({ state: false })
            })
                .then(res => res.text())
                .then(console.log);
            console.log("STOP right");
            console.log("not right");
        });
    </script>
</body>

</html>

)rawliteral";

class Controller {
    private:
        const char* _ssid;
        const char* _pass;
        bool _forwardState, _reverseState, _turnRightState, _turnLeftState, _obstacleMode, _humanFollowingMode; 
        int _speed;
        WebServer _server;
        MotorDriver _motors;

    public:
        bool obstacleState = false, humanFollowingState = false;
        Controller(
            const char* ssid, const char* pass, bool forwardState, bool reverseState, bool turnRightState, bool turnLeftState, bool obstacleMode,
            bool humanFollowingMode, int speed
        ) : _ssid(ssid), _pass(pass), _forwardState(forwardState), _reverseState(reverseState), _turnRightState(turnRightState),
        _turnLeftState(turnLeftState), _obstacleMode(obstacleMode), _humanFollowingMode(humanFollowingMode), _speed(speed), _server(80), _motors(motorsPin[0], motorsPin[1],
        motorsPin[2], motorsPin[3], motorsPin[4], motorsPin[5], motorsPin[6], motorsPin[7], motorsPin[8], motorsPin[9], motorsPin[10], motorsPin[11]) {}

        void setupWiFi() {
            Serial.println("\n========================");
            Serial.println("    WIFI INITIALIZING   ");
            Serial.println("========================");

            if (WiFi.softAP(_ssid, _pass)) {
                Serial.println("WIFI CONNECTED");
                Serial.print("IP: ");
                Serial.println(WiFi.softAPIP());
            } else {
                Serial.println("Failed to connected");
            }
            Serial.println("=================");
            Serial.println("    WIFI READY   ");
            Serial.println("=================");
        }

        void begin()
        {
            Serial.println("=========================");
            Serial.println("     CONTROLLER READY    ");
            Serial.println("=========================");
            
            _motors.begin();

            setupWiFi();

            Serial.println("============================");
            Serial.println("     SERVER INITIALIZING    ");
            Serial.println("============================");


            _server.on("/", HTTP_OPTIONS, [this] () {
                handleCors();
            });

            _server.on("/", HTTP_GET, [this] () {
                // handleCors();
                _server.send(200, "text/html", index_html);
            });
            _server.on("/handleForward", HTTP_OPTIONS, [this] () {
                handleCors();
            });

            _server.on("/handleForward", HTTP_POST, [this] () {
                handleForward();
            });

            _server.on("/handleReverse", HTTP_OPTIONS, [this] () {
                handleCors();
            });

            _server.on("/handleReverse", HTTP_POST, [this] () {
                handleReverse();
            });

            _server.on("/handleTurnRight", HTTP_OPTIONS, [this] () {
                handleCors();
            });

            _server.on("/handleTurnRight", HTTP_POST, [this] () {
                handleTurnRight();
            });

            _server.on("/handleTurnLeft", HTTP_OPTIONS, [this] () {
                handleCors();
            });
            
            _server.on("/handleTurnLeft", HTTP_POST, [this] () {
                handleTurnLeft();
            });

            _server.on("/handleObstacle", HTTP_OPTIONS, [this] () {
                handleCors();
            });

            _server.on("/handleObstacle", HTTP_POST, [this] () {
                handleObstacleMode();
            });

            // _server.on("/handleHumanFollowing", HTTP_OPTIONS, [this] () {
            //     handleCors();
            // });

            // _server.on("/handleHumanFollowing", HTTP_POST, [this] () {
            //     handleHumanFollowing();
            // });

            _server.begin();

            Serial.println("=====================");
            Serial.println("     SERVER READY    ");
            Serial.println("=====================");
        }

        void loop() {
            _server.handleClient();

            if (_obstacleMode) {
                _motors.obstacleAvoidanceMode(_speed);
            }

            // if (_humanFollowingMode) {
            //     _motors.humanFollowing(_speed);
            // }
        }

        void handleCors() {
            _server.sendHeader("Access-Control-Allow-Origin", "*");
            _server.sendHeader("Access-Control-Max-Age", "10000");
            _server.sendHeader("Access-Control-Allow-Methods", "POST, GET, OPTIONS");
            _server.sendHeader("Access-Control-Allow-Headers", "Content-Type");
            _server.send(204);
        }

        // }
        void handleForward() {
            _server.sendHeader("Access-Control-Allow-Origin", "*");
            _server.sendHeader("Access-Control-Allow-Methods", "POST, GET, OPTIONS");
            _server.sendHeader("Access-Control-Allow-Headers", "Content-Type");

            if (_server.hasArg("plain")) {
                String body = _server.arg("plain");
                StaticJsonDocument<512> doc;
                if (deserializeJson(doc, body) == DeserializationError::Ok) {
                    _forwardState = doc["state"] | false;
                    _speed = doc["speed"] | 0;
                }
            }

            _forwardState ? _motors.forward(_speed) : _motors.stop();

            Serial.print("STATUS: ");
            Serial.print(_forwardState ? "FORWARD" : "Not Forward");
            Serial.print(" | SPEED: ");
            Serial.println(_speed);

            _server.send(200, "text/plain", _forwardState ? "FORWARD" : "Not Forward");
        }


        void handleReverse() {
            if (_server.hasArg("plain")) {
                String body = _server.arg("plain");
                StaticJsonDocument<200> doc;
                if (deserializeJson(doc, body) == DeserializationError::Ok) {
                    _reverseState = doc["state"] | false;
                    _speed = doc["speed"] | 0;
                }
            }

            _reverseState ? _motors.backward(_speed) : _motors.stop();

            Serial.print("STATUS: ");
            Serial.print(_reverseState ? "REVERSE" : "Not REVERSE");
            Serial.print(" | SPEED: ");
            Serial.println(_speed);

            _server.sendHeader("Access-Control-Allow-Origin", "*");
            _server.send(200, "text/plain", _reverseState ? "reverse" : "Not reverse");
        }

        void handleTurnRight() {
            if (_server.hasArg("plain")) {
                String body = _server.arg("plain");
                StaticJsonDocument<200> doc;
                if (deserializeJson(doc, body) == DeserializationError::Ok) {
                    _turnRightState = doc["state"] | false;
                    _speed = doc["speed"] | 0;
                }
            }

            _turnRightState ? _motors.turnRight(_speed) : _motors.stop();

            Serial.print("STATUS: ");
            Serial.print(_turnRightState ? "right" : "Not right");
            Serial.print(" | SPEED: ");
            Serial.println(_speed);

            _server.sendHeader("Access-Control-Allow-Origin", "*");
            _server.send(200, "text/plain", _turnRightState ? "right" : "Not right");
        }

        void handleTurnLeft() {
            if (_server.hasArg("plain")) {
            String body = _server.arg("plain");
            StaticJsonDocument<200> doc;
            if (deserializeJson(doc, body) == DeserializationError::Ok) {
                _turnLeftState = doc["state"] | false;
                _speed = doc["speed"] | 0;
                }
            }

            _turnLeftState ? _motors.turnLeft(_speed) : _motors.stop();

            Serial.print("STATUS: ");
            Serial.print(_turnLeftState ? "LEFT" : "Not LEFT");
            Serial.print(" | SPEED: ");
            Serial.println(_speed);

            _server.sendHeader("Access-Control-Allow-Origin", "*");
            _server.send(200, "text/plain", _turnLeftState ? "left" : "Not left");
        }

        void handleObstacleMode() {
            if (_server.hasArg("plain")) {
                String body = _server.arg("plain");
                StaticJsonDocument<200> doc;
                DeserializationError error = deserializeJson(doc, body);

                if (!error) {
                    _obstacleMode = doc["state"] | false;
                    // forwardSpeed = doc["speed"] | 0;
                }
            }

            Serial.print("STATUS MODE: ");
            Serial.println(_obstacleMode);

            _server.sendHeader("Access-Control-Allow-Origin", "*");
            _server.send(200, "text/plain", _obstacleMode ? "ON" : "OFF");
        }

        // void handleHumanFollowing() {
        //     if (_server.hasArg("plain")) {
        //         String body = _server.arg("plain");
        //         StaticJsonDocument<200> doc;
        //         DeserializationError error = deserializeJson(doc, body);

        //         if (!error) {
        //             _humanFollowingMode = doc["state"] | false;
        //             // forwardSpeed = doc["speed"] | 0;
        //         }
        //     }

        //     Serial.print("STATUS MODE: ");
        //     Serial.println(_humanFollowingMode);

        //     _server.sendHeader("Access-Control-Allow-Origin", "*");
        //     _server.send(200, "text/plain", _humanFollowingMode ? "ON" : "OFF");
        // }
};