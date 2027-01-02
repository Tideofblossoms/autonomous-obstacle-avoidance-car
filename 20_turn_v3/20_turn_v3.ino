// Experiment 20 - Group A, Adafruit Feather ESP32 V2. USB only during upload.
// Button NO between GPIO14 and GND. Motor battery to VM only, common ground.
// Serial 115200: A then 1 left / 2 right / 3 both / 4 right turn / G auto.
// 0 stops, ? reports, X simulates sample loss. Button starts auto or stops.
// A = left, B = right. Times are initial settings, not measured angles.
#include <Arduino.h>
#include <Wire.h>
#include <VL53L0X.h>

constexpr int STBY=33, PA=27, A_IN1=25, A_IN2=26, PB=4, B_IN1=19, B_IN2=21, START_SWITCH_PIN=14;
constexpr int DUTY=102; // 40% of 255
constexpr unsigned long TURN_MS=2400, PULSE_MS=1000, MAX_RUN_MS=15000;
constexpr unsigned long SETTLE_MS=300, REST_MS=3000, ARM_MS=10000;
constexpr float STOP_CM=20, GO_CM=22;
enum Phase {IDLE, WAIT_START, PULSE, STRAIGHT, PAUSE_BEFORE_TURN, TURNING, RECHECK};
Phase phase=IDLE;
const char* names[]={"OFF","WAIT","PULSE","FORWARD","STOP","RIGHT","RECHECK"};
VL53L0X sensor;
bool pwmOK=false, online=false, valid=false, armed=false, simulateLoss=false;
unsigned long lastGood=0, lastPoll=0, lastReport=0, stopped=0, armedAt=0, began=0, entered=0;
float cm=-1;
const char* quality="WAIT";
int outputs=0;
char mode='-';
bool released=false;
int rawButton=HIGH, stableButton=HIGH;
unsigned long changed=0;

int tripMm=-1;
unsigned long tripMs=0;
int latestMm=-1;
void report20(){
  if(phase==IDLE && !armed && tripMm>=0 && millis()-tripMs<12000){
    Serial.printf("V3 | OFF | TRIP RAW=%d mm | %s | at=%lu ms | now=%d mm\n",
      tripMm,tripMm<109?"BELOW 109":"ABOVE 540",tripMs,latestMm);
    return;
  }
  Serial.printf("V3 | %lu | %s | %c | %s | %.2f cm | outputs=%d\n",millis(),
    armed?"ARMED":names[phase],mode,quality,cm,outputs);
}
void logTurn(const char* reason){
  Serial.printf("TURN | mode=%c | target=%lu ms | elapsed=%lu ms | end=%s | V3 RAW=%d mm\n",
                mode,TURN_MS,millis()-entered,reason,latestMm);
}
void stop20(const char* why){
  digitalWrite(STBY,LOW);
  if(phase==TURNING) logTurn(why);
  if(pwmOK){
    bool a=ledcWrite(PA,0), b=ledcWrite(PB,0);
    pwmOK=a && b;
  }
  digitalWrite(A_IN1,LOW); digitalWrite(B_IN1,LOW);
  outputs=0; phase=IDLE; armed=false; simulateLoss=false;
  stopped=millis(); mode='-';
  Serial.printf("%lu | OFF | %s\n",stopped,pwmOK?why:"PWM ERROR");
}
void enter20(int next,int mask){
  digitalWrite(STBY,LOW);
  if(phase==TURNING) logTurn("turn ended");
  digitalWrite(A_IN1,(mask&1)?HIGH:LOW);
  digitalWrite(B_IN1,(mask&2)?HIGH:LOW);
  if(!pwmOK || !ledcWrite(PA,(mask&1)?DUTY:0) || !ledcWrite(PB,(mask&2)?DUTY:0)){
    pwmOK=false; stop20("PWM ERROR"); return;
  }
  phase=static_cast<Phase>(next); outputs=mask; entered=millis();
  if(mask) digitalWrite(STBY,HIGH);
  report20();
}
void fault20(const char* reason){
  valid=false; cm=-1; quality=reason;
  if(phase!=IDLE || armed) stop20(reason);
}
bool sample20(){
  if(!online) return false;
  if(millis()-lastGood>=350 && valid){fault20("STALE");return false;}
  if(simulateLoss || millis()-lastPoll<10) return false;
  lastPoll=millis();
  uint8_t f=sensor.readReg(VL53L0X::RESULT_INTERRUPT_STATUS);
  if(sensor.last_status || f==255){fault20("I2C ERROR");return false;}
  if(!(f&7)) return false;
  uint16_t mm=sensor.readRangeContinuousMillimeters();
  if(sensor.timeoutOccurred() || sensor.last_status){fault20("READ ERROR");return false;}
  latestMm=mm;
  if(mm<109 || mm>540){
    bool trace = phase!=IDLE || armed;
    if(trace){tripMm=mm;tripMs=millis();}
    fault20("OUT OF RANGE");
    if(trace) Serial.printf("RAW=%u mm | %s\n",(unsigned)mm,
                            mm<109?"BELOW 109":"ABOVE 540");
    return false;
  }
  if(valid && millis()-lastGood>=350){fault20("STALE");return false;}
  lastGood=millis(); cm=0.931059f*(mm/10.0f)-0.265535f;
  quality="OK"; valid=true; return true;
}
bool clear20(){
  return pwmOK && valid && millis()-lastGood<200 && cm>=GO_CM;
}
void start20(char c){
  armed=false;
  if(!clear20() || millis()-stopped<REST_MS){
    Serial.println("REFUSED: need PWM, 3 s rest and fresh >=22 cm"); return;
  }
  tripMm=-1;
  mode=c; began=millis();
  if(c=='G') enter20(WAIT_START,0);
  else if(c=='4') enter20(TURNING,1);
  else enter20(PULSE,c-'0');
}
void button20(){
  int r=digitalRead(START_SWITCH_PIN);
  if(r!=rawButton){rawButton=r; changed=millis();}
  if(millis()-changed<30) return;
  if(r==HIGH){released=true;stableButton=HIGH;return;}
  if(stableButton==LOW || !released) return;
  stableButton=LOW; released=false;
  if(phase!=IDLE || armed) stop20("button");
  else start20('G');
}
void input20(){
  if(armed && millis()-armedAt>=ARM_MS) stop20("arm expired");
  if(!Serial.available()) return;
  int c=Serial.read();
  if(c=='\r'||c=='\n') return;
  if(c=='0'){stop20("manual");return;}
  if(c=='?'){report20();return;}
  if(c=='X' && phase!=IDLE){simulateLoss=true;return;}
  if(phase!=IDLE) return;
  if(c=='A'){
    if(!pwmOK || millis()-stopped<REST_MS){Serial.println("Check PWM / wait 3 s");return;}
    armed=true;armedAt=millis();report20();return;
  }
  if(armed && ((c>='1' && c<='4') || c=='G')) start20(c);
  else {armed=false;Serial.println("Send A then 1/2/3/4/G");}
}
void update20(bool fresh){
  if(phase==IDLE) return;
  unsigned long now=millis(), age=now-entered;
  if(!valid || now-lastGood>=350){stop20("invalid");return;}
  if(now-began>=MAX_RUN_MS){stop20("time limit");return;}
  switch(phase){
    case WAIT_START:
      if(cm<GO_CM) stop20("blocked at start");
      else if(age>=1000 && fresh) enter20(STRAIGHT,3);
      break;
    case PULSE:
      if(cm<=STOP_CM || age>=PULSE_MS) stop20("pulse ended");
      break;
    case STRAIGHT:
      if(cm<=STOP_CM) enter20(PAUSE_BEFORE_TURN,0);
      break;
    case PAUSE_BEFORE_TURN:
      if(age>=SETTLE_MS && fresh) enter20(TURNING,1);
      break;
    case TURNING:
      if(mode=='4' && cm<=STOP_CM){stop20("blocked");return;}
      if(age>=TURN_MS){
        if(mode=='4') stop20("turn ended");
        else enter20(RECHECK,0);
      }
      break;
    case RECHECK:
      if(age>=SETTLE_MS && fresh){
        if(cm>=GO_CM) enter20(STRAIGHT,3);
        else stop20("still blocked");
      }
      break;
    case IDLE: break;
  }
}
void setup(){
  pinMode(STBY,OUTPUT);digitalWrite(STBY,LOW);
  pinMode(START_SWITCH_PIN,INPUT_PULLUP);
  const int pins[]={A_IN1,A_IN2,B_IN1,B_IN2};
  for(int pin:pins){pinMode(pin,OUTPUT);digitalWrite(pin,LOW);}
  Serial.begin(115200);
  Serial.printf("TURN CHECK | target=%lu ms\n",TURN_MS);
  pwmOK=ledcAttach(PA,1000,8) && ledcAttach(PB,1000,8)
        && ledcWrite(PA,0) && ledcWrite(PB,0);
  Wire.begin(SDA,SCL);Wire.setTimeOut(25);sensor.setTimeout(500);
  online=sensor.init();
  if(online){sensor.setTimeout(50);sensor.startContinuous(100);}
  else quality="INIT FAILED";
  stop20("20 ready | A then 1=L 2=R 3=both 4=turn G=auto | 0 stop");
}
void loop(){
  button20(); input20();
  bool fresh=sample20();
  update20(fresh);
  if(millis()-lastReport>=300){lastReport=millis();report20();}
}
