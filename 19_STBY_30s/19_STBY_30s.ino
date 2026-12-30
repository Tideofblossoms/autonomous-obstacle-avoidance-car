#include <Arduino.h>
#include <initializer_list>
#include <Wire.h>
#include <VL53L0X.h>
constexpr bool LAB19=true; const char *LAB="19 STBY ONLY"; constexpr unsigned long TEST_MS=30000UL;
void beginTrial(int c);
// Unloaded bench test. Remove motor power before uploading or changing wires.
// USB only. Test STBY with both motor PWM and direction inputs held at zero.
constexpr int STBY=33, PA=27, A_IN1=25, A_IN2=26, PB=4, B_IN1=19, B_IN2=21;
constexpr unsigned long REST_MS=3000, ARM_MS=10000;
bool ready=false, armed=false, active=false;
unsigned long stopped, armedAt, started;
int outputs=0;
bool drive(int mask){
  if(mask==outputs) return true;
  digitalWrite(STBY,LOW);
  outputs=0;
  digitalWrite(A_IN1,LOW);
  digitalWrite(A_IN2,LOW);
  digitalWrite(B_IN1,LOW);
  digitalWrite(B_IN2,LOW);
  if(!ready) return false;
  bool okA=ledcWrite(PA,0);
  bool okB=ledcWrite(PB,0);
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
bool simulateLoss=false; void commands(){
  if(armed && millis()-armedAt>=ARM_MS) haltTest("arm expired");
  if(!Serial.available()) return;
  int c=Serial.read();
  if(c=='\r'||c=='\n') return;
  if(c=='0'){haltTest("manual");return;}
  if(c=='?'){showState();return;}
  if(c=='X' && active){simulateLoss=true;Serial.println("SIMULATED SAMPLE LOSS");return;}
  if(active || !ready) return;
  if(c=='A'){
    if(millis()-stopped<REST_MS){Serial.println("WAIT 3 s");return;}
    armed=true;armedAt=millis();showState();return;
  }
  if(!armed || millis()-armedAt>=ARM_MS){armed=false;showState();return;}
  armed=false;
  beginTrial(c);
}
VL53L0X sensor;
bool online=false, valid=false;
unsigned long sampleAt, pollAt, reportAt;
float cm=-1;
const char *quality="INIT FAILED";
void fault(const char *why){
  valid=false; cm=-1; quality=why;
  if(active||armed) haltTest(why);
}
void readDistance(){
  if(!online) return;
  if(simulateLoss && active){
    if(millis()-sampleAt>=350) fault("STALE");
    return;
  }
  simulateLoss=false;
  if(millis()-sampleAt>=350) fault("STALE");
  if(millis()-pollAt<10) return;
  pollAt=millis();
  uint8_t f=sensor.readReg(VL53L0X::RESULT_INTERRUPT_STATUS);
  if(sensor.last_status || f==255){fault("I2C ERROR");return;}
  if(!(f&7))return;
  uint16_t mm=sensor.readRangeContinuousMillimeters();
  if(sensor.timeoutOccurred()||sensor.last_status){fault("READ ERROR");return;}
  if(mm<109||mm>540){fault("OUT OF RANGE");return;}
  if(millis()-sampleAt>=350 && active) haltTest("STALE");
  sampleAt=millis();
  cm=0.931059f*(mm/10.0f)-0.265535f;
  valid=true; quality="OK";
}
void beginTrial(int c){
  if(c!='1'||!valid||millis()-sampleAt>=200||cm<22){
    haltTest("need 1 and fresh clear reading >=22 cm");return;
  }
  active=true;started=millis();
  Serial.println("STBY ONLY 30 s (motor battery disconnected) | automatic restart at 22 cm");
}
void setup(){
  initMotors();
  Wire.begin(SDA,SCL);
  Wire.setTimeOut(25);
  sensor.setTimeout(500);
  if(sensor.init()){
    sensor.setTimeout(50);
    sensor.startContinuous(100);
    online=true;sampleAt=millis();quality="WAIT";
  }
  stopped=millis();showState();
}
void loop(){
  if(active && millis()-started>=TEST_MS) haltTest("timer");
  commands();
  readDistance();
  if(active){
    if(!valid || millis()-sampleAt>=350) haltTest("invalid");
    else if(millis()-started>=TEST_MS) haltTest("timer");
    else {
      int target=(outputs?cm>20:cm>=22)?3:0;
      if(target!=outputs){
        if(!drive(target)) haltTest("PWM failure");
        else Serial.printf("%lu | %s | %.2f cm\n",millis(),target?"STBY HIGH":"STOP",cm);
      }
    }
  }
  if(millis()-reportAt>=300){
    reportAt=millis();
    Serial.printf("%lu | %s | %s | corrected %.2f cm\n",reportAt,
      active?(outputs?"STBY HIGH":"STOP"):armed?"ARMED":"OFF",quality,cm);
  }
}


