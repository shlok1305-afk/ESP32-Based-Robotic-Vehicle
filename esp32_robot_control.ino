/*
  ESP32 Wi-Fi Robotic Vehicle | Reconstructed portfolio firmware
  Original prototype: Shlok Shukla. This sketch is a later reconstruction,
  not the original firmware or Android app protocol.

  Target: classic ESP32 DevKit, Arduino-ESP32 core 3.x.
  Default: SIMULATION (serial logs and browser UI, no GPIO motor outputs).
  All pin assignments and motor polarities below are illustrative.

  Hardware mode has NOT been validated. Before enabling it, have the actual
  wiring, driver logic levels, supply ratings, current limits, physical
  emergency cutoff and boot-time hardware interlocks verified. Two motors
  per driver is an assumption; verify combined stall current. A software
  timeout is not a substitute for an independent hardware safety cutoff.
*/
#include <WiFi.h>
#include <WebServer.h>

constexpr bool ENABLE_MOTOR_OUTPUTS = false;
const char* AP_NAME = "ESP32-Robot-Demo";
const char* AP_PASSWORD = "RobotDemo24";  // Demo only; change before hardware use.
constexpr unsigned long COMMAND_TIMEOUT_MS = 600;
constexpr unsigned long REVERSAL_PAUSE_MS = 120;
constexpr int MAX_SPEED = 50;  // Conservative demonstration cap, not a safety limit.
constexpr int PWM_FREQ = 1000;
constexpr int PWM_BITS = 8;

struct Driver {
  uint8_t rpwm, lpwm, enable;
  bool reverse;
};
// Example GPIO map ONLY; not recovered from the original robot.
// Assumes each module's two enable inputs share a verified enable signal.
const Driver LEFT = {25, 26, 27, false};
const Driver RIGHT = {32, 33, 14, true};

WebServer server(80);
bool hardwareReady = false;
bool networkReady = false;
int leftNow = 0, rightNow = 0;
unsigned long lastCommand = 0;

const char PAGE[] PROGMEM = R"HTML(
<!doctype html><html lang="en"><head>
<meta charset="utf-8"><meta name="viewport" content="width=device-width, initial-scale=1">
<title>ESP32 Robot Control</title>
<style>
*{box-sizing:border-box}body{font-family:system-ui,sans-serif;background:#eef2f6;color:#172538;margin:0;padding:20px}
main{max-width:430px;margin:auto;background:white;border-radius:18px;padding:24px;box-shadow:0 8px 25px #16263a15}
h1{font-size:24px;margin:0 0 8px}p{line-height:1.5}#mode{font-weight:700;color:#146080}
label{display:block;margin:20px 0 8px}input{width:100%}.pad{display:grid;grid-template-columns:repeat(3,1fr);gap:10px;margin:18px 0}
button{border:0;border-radius:10px;background:#245d94;color:white;font-size:17px;min-height:62px;touch-action:none;user-select:none}
button:active{background:#17416b}.stop{background:#b52e39}.note{color:#53647a;font-size:14px}#status{min-height:48px}
</style></head><body><main>
<h1>ESP32 Robotic Vehicle</h1><p id="mode">Connecting...</p>
<label for="speed">Speed: <span id="value">30</span>%</label>
<input id="speed" type="range" min="10" max="50" value="30">
<div class="pad">
<span></span><button data-dir="forward">Forward</button><span></span>
<button data-dir="left">Left</button><button class="stop" id="stop">STOP</button><button data-dir="right">Right</button>
<span></span><button data-dir="backward">Back</button><span></span>
</div>
<p id="status" role="status">Ready</p>
<p class="note">Hold a direction to move. Release to stop. Communication loss triggers a software timeout. Keep a physical cutoff available for real hardware.</p>
</main><script>
const speed = document.querySelector('#speed'), status = document.querySelector('#status');
const mode = document.querySelector('#mode');
let held='stop', pending=false, lastSent='stop', pointer=null;
speed.oninput=()=>document.querySelector('#value').textContent=speed.value;
async function transmit(){
  if(pending || (held==='stop' && lastSent==='stop')) return;
  pending=true;
  const dir=held;
  try {
    const r=await fetch('/command', {method:'POST',cache:'no-store',
      headers:{'Content-Type':'application/x-www-form-urlencoded'},
      body:new URLSearchParams({dir, speed:speed.value})});
    if(!r.ok) throw Error('Rejected');
    lastSent=dir;
    status.textContent=await r.text();
  } catch(e){held='stop';lastSent='unknown';status.textContent='Connection lost — command timeout applies';}
  finally{pending=false;}
}
function stop(){held='stop';pointer=null;transmit();}
document.querySelectorAll('[data-dir]').forEach(b=>{
 b.addEventListener('pointerdown',e=>{if(pointer!==null)return;e.preventDefault();
  pointer=e.pointerId;b.setPointerCapture(pointer);held=b.dataset.dir;transmit();});
 b.addEventListener('pointerup',e=>{if(e.pointerId===pointer)stop();});
 b.addEventListener('pointercancel',stop);b.addEventListener('lostpointercapture',stop);
});
document.querySelector('#stop').addEventListener('click',stop);
window.addEventListener('blur',stop);
window.addEventListener('pagehide',()=>{held='stop';navigator.sendBeacon('/command',new URLSearchParams({dir:'stop',speed:'0'}));});
document.addEventListener('visibilitychange',()=>{if(document.hidden)stop();});
setInterval(transmit,150);
fetch('/mode',{cache:'no-store'}).then(r=>r.text()).then(t=>mode.textContent=t).catch(()=>mode.textContent='Disconnected');
</script></body></html>
)HTML";

int signOf(int n) { return (n > 0) - (n < 0); }

bool driverSetup(const Driver& d) {
  pinMode(d.enable, OUTPUT);
  digitalWrite(d.enable, LOW);
  pinMode(d.rpwm, OUTPUT); digitalWrite(d.rpwm, LOW);
  pinMode(d.lpwm, OUTPUT); digitalWrite(d.lpwm, LOW);
  bool r = ledcAttach(d.rpwm, PWM_FREQ, PWM_BITS);
  bool l = ledcAttach(d.lpwm, PWM_FREQ, PWM_BITS);
  if (r) ledcWrite(d.rpwm, 0);
  if (l) ledcWrite(d.lpwm, 0);
  return r && l;
}

void writeDriver(const Driver& d, int speed) {
  if (!hardwareReady) return;
  digitalWrite(d.enable, LOW);
  ledcWrite(d.rpwm, 0);
  ledcWrite(d.lpwm, 0);
  if (d.reverse) speed = -speed;
  int duty = abs(speed) * 255 / 100;
  if (speed != 0) {
    ledcWrite(speed > 0 ? d.rpwm : d.lpwm, duty);
    digitalWrite(d.enable, HIGH);
  }
}

void drive(int l, int r) {
  l = constrain(l, -MAX_SPEED, MAX_SPEED);
  r = constrain(r, -MAX_SPEED, MAX_SPEED);
  if (l == leftNow && r == rightNow) return;
  if ((l && leftNow && signOf(l) != signOf(leftNow)) ||
      (r && rightNow && signOf(r) != signOf(rightNow))) {
    writeDriver(LEFT, 0); writeDriver(RIGHT, 0);
    delay(REVERSAL_PAUSE_MS);
  }
  writeDriver(LEFT, l); writeDriver(RIGHT, r);
  leftNow = l; rightNow = r;
  Serial.printf("%s | left=%d right=%d\n",
                hardwareReady ? "HARDWARE" : "SIMULATION", l, r);
}

void failStop() { drive(0, 0); }

void command() {
  String dir = server.arg("dir");
  if (dir == "stop") {
    failStop(); server.send(200, "text/plain", "Stopped"); return;
  }
  if (!server.hasArg("speed") || !server.arg("speed").length()) {
    failStop(); server.send(400, "text/plain", "Speed required"); return;
  }
  String raw = server.arg("speed");
  for (unsigned int i=0; i<raw.length(); i++) {
    if (raw[i]<'0' || raw[i]>'9' || raw.length()>3) {
      failStop(); server.send(400, "text/plain", "Invalid speed"); return;
    }
  }
  long requested = raw.toInt();
  if (requested < 10 || requested > MAX_SPEED) {
    failStop(); server.send(400, "text/plain", "Speed outside demo range"); return;
  }
  int s = (int)requested, l=0, r=0;
  if (dir == "forward")       { l=s;  r=s;  }
  else if (dir == "backward") { l=-s; r=-s; }
  else if (dir == "left")     { l=-s; r=s;  }
  else if (dir == "right")    { l=s;  r=-s; }
  else { failStop(); server.send(400,"text/plain","Unknown direction"); return; }
  if (ENABLE_MOTOR_OUTPUTS && !hardwareReady) {
    failStop(); server.send(503,"text/plain","Hardware unavailable"); return;
  }
  lastCommand = millis();
  drive(l,r);
  server.send(200, "text/plain", String(hardwareReady ? "Hardware: " : "Simulation: ") + dir);
}

void setup() {
  Serial.begin(115200);
  if (ENABLE_MOTOR_OUTPUTS) {
    bool leftOk = driverSetup(LEFT);
    bool rightOk = driverSetup(RIGHT);
    hardwareReady = leftOk && rightOk;
    if (!hardwareReady) Serial.println("PWM setup failed. Outputs disabled.");
  }
  WiFi.mode(WIFI_AP);
  networkReady = WiFi.softAP(AP_NAME, AP_PASSWORD, 1, 0, 1);
  if (!networkReady) { failStop(); Serial.println("Wi-Fi start failed"); return; }
  server.on("/", HTTP_GET, [](){server.send(200,"text/html",PAGE);});
  server.on("/mode", HTTP_GET, [](){
    server.send(200,"text/plain",hardwareReady ? "HARDWARE MODE" : "SIMULATION — no motor outputs");
  });
  server.on("/command", HTTP_POST, command);
  server.begin();
  Serial.print("Control page: http://"); Serial.println(WiFi.softAPIP());
}

void loop() {
  if (!networkReady) { delay(50); return; }
  if ((leftNow || rightNow) &&
      (millis()-lastCommand >= COMMAND_TIMEOUT_MS || WiFi.softAPgetStationNum()==0)) failStop();
  server.handleClient();
  if ((leftNow || rightNow) && millis()-lastCommand >= COMMAND_TIMEOUT_MS) failStop();
  delay(2);
}
