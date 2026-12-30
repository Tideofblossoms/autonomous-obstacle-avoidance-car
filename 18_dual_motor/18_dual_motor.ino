#include <Arduino.h>
#include <initializer_list>
constexpr bool LAB19=false; const char *LAB="18";
void beginTrial(int c);
// Unloaded bench test. Remove motor power before uploading or changing wires.
// A = left, B = right. Swap B leads with all power off if needed.
constexpr int STBY=33, PA=27, A_IN1=25, A_IN2=26, PB=4, B_IN1=19, B_IN2=21;
constexpr unsigned long REST_MS=3000, ARM_MS=10000;
bool ready=false, armed=false, active=false;
unsigned long stopped, armedAt, started;
int outputs=0;
bool drive(int mask){
  if(mask==outputs) return true;
  digitalWrite(STBY,LOW);
  outputs=0;
  digitalWrite(A_IN1,(mask&1)?HIGH:LOW);
  digitalWrite(A_IN2,LOW);
  digitalWrite(B_IN1,(mask&2)?HIGH:LOW);
  digitalWrite(B_IN2,LOW);
  if(!ready) return false;
  bool okA=ledcWrite(PA,(mask&1)?102:0);
  bool okB=ledcWrite(PB,(mask&2)?102:0);
  if(!okA || !okB){ready=false;return false;}
  outputs=mask;
  if(mask) digitalWrite(STBY,HIGH);
  return true;
}
void haltTest(const char *reason){
  digitalWrite(STBY,LOW);
  active=armed=false;
  drive(0);
  stopped=millis();
  Serial.printf("%lu | OFF | %s\n",stopped,ready?reason:"PWM ERROR");
}
void initMotors(){
  pinMode(STBY,OUTPUT);
  digitalWrite(STBY,LOW);
  for(int pin : {A_IN1,A_IN2,B_IN1,B_IN2}){
    pinMode(pin,OUTPUT);
    digitalWrite(pin,LOW);
  }
  Serial.begin(115200);
  ready=ledcAttach(PA,1000,8) && ledcAttach(PB,1000,8) &&
        ledcWrite(PA,0) && ledcWrite(PB,0);
  stopped=millis();
}
void showState(){
  Serial.printf("%s | %s | outputs=%d\n",LAB,
    !ready?"PWM ERROR":active?"ACTIVE":armed?"ARMED":"DISARMED",outputs);
}
void commands(){
  if(armed && millis()-armedAt>=ARM_MS) haltTest("arm expired");
  if(!Serial.available()) return;
  int c=Serial.read();
  if(c=='\r'||c=='\n') return;
  if(c=='0'){haltTest("manual");return;}
  if(c=='?'){showState();return;}
  if(c=='X' && LAB19){haltTest("simulated sensor fault");return;}
  if(active || !ready) return;
  if(c=='A'){
    if(millis()-stopped<REST_MS){Serial.println("WAIT 3 s");return;}
    armed=true;armedAt=millis();showState();return;
  }
  if(!armed || millis()-armedAt>=ARM_MS){armed=false;showState();return;}
  armed=false;
  beginTrial(c);
}
void beginTrial(int c){
  if(c<'1'||c>'4'){showState();return;}
  int mask=c=='2'?2:c=='3'?3:1;
  if(!drive(mask)){haltTest("PWM failure");return;}
  started=millis(); active=true;
  Serial.printf("%lu | %s | 40%% | 1 s\n",started,
    c=='1'?"A only":c=='2'?"B only":c=='3'?"both":"right command: left on, right off");
}
void setup(){initMotors();showState();}
void loop(){
  if(active && millis()-started>=1000) haltTest("timer");
  commands();
}
