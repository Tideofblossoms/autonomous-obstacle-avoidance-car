// Experiment 17. Motor A only, same connections as 16B.
// Use New Line, 115200 baud. Each valid command after A gives one pulse.
constexpr int PWMA=27, AIN1=25, AIN2=26, STBY=33;
constexpr unsigned long PULSE_MS=350, REST_MS=5000, ARM_MS=10000;
bool ready=false, armed=false, running=false;
unsigned long started, stopped, armedAt;
char buf[3];
int len=0;
bool invalid=false;

void disableMotor() {
  digitalWrite(STBY, LOW);
  digitalWrite(AIN1, LOW);
  digitalWrite(AIN2, LOW);
  if (ready && !ledcWrite(PWMA, 0)) ready=false;
  armed=running=false;
  stopped=millis();
  len=0;
  invalid=false;
}

void status17() {
  if (!ready) Serial.println("PWM ERROR | DISABLED");
  else if (running) Serial.println("RUNNING");
  else if (armed) Serial.println("ARMED | send 40,35,30,25,20,15,10 or 5");
  else Serial.println("17 | DISARMED | STBY LOW | A to arm");
}

void setup(){
  pinMode(STBY, OUTPUT);
  digitalWrite(STBY, LOW);
  pinMode(AIN1, OUTPUT);
  pinMode(AIN2, OUTPUT);
  Serial.begin(115200);
  ready=ledcAttach(PWMA,1000,8);
  disableMotor();
  status17();
}

void command17(){
  buf[len]=0;
  if (!invalid && !strcmp(buf,"0")){
    disableMotor();
    Serial.println("STOP | manual");
  } else if (invalid || !ready){
    armed=false;
  } else if (!strcmp(buf,"?")){
    status17();
    return;
  } else if (!strcmp(buf,"A") || !strcmp(buf,"a")){
    if (millis()-stopped < REST_MS){
      Serial.println("WAIT | allow 5 s after STOP");
      return;
    }
    armed=true;
    armedAt=millis();
  } else {
    bool allowed=armed && millis()-armedAt < ARM_MS;
    armed=false;
    int pct=0;
    if (len==1 && buf[0]=='5') pct=5;
    if (len==2 && buf[0]>='1' && buf[0]<='4' && (buf[1]=='0'||buf[1]=='5'))
      pct=10*(buf[0]-'0')+buf[1]-'0';
    if (allowed && pct>=5 && pct<=40){
      digitalWrite(AIN1,HIGH);
      digitalWrite(AIN2,LOW);
      if (!ledcWrite(PWMA,(255*pct+50)/100)){
        ready=false;
        disableMotor();
      } else {
        running=true;
        started=millis();
        digitalWrite(STBY,HIGH);
        Serial.printf("RUN A | %d%% | 350 ms\n",pct);
        return;
      }
    }
  }
  status17();
}

void loop(){
  unsigned long now=millis();
  if (running && now-started>=PULSE_MS){
    disableMotor();
    Serial.println("STOP | timer | observe shaft | rest 5 s");
    status17();
  }
  if (armed && now-armedAt>=ARM_MS){
    armed=false;
    len=0;
    invalid=false;
    status17();
  }
  if (!Serial.available()) return;
  char ch=Serial.read();
  if (running){
    if (ch=='0'){
      disableMotor();
      Serial.println("STOP | manual");
      status17();
    }
    return;
  }
  if (ch=='\r'||ch=='\n'){
    if (len || invalid) command17();
    len=0;
    invalid=false;
  } else if (len<2 && ch>=32 && ch<=126) buf[len++]=ch;
  else invalid=true;
}
