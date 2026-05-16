#define Z_DIR 7 
#define Z_STP 4
#define X_DIR 5 
#define Y_LIM 10
#define X_LIM 9
#define X_STP 2
#define Y_DIR 6 
#define Y_STP 3
#define Z_LIM 11

const int time = 3;
float x = 0, y = 0;
float x1 = 0, y1 = 0;

void setup() {
  Serial.begin(9600);
  pinMode(Z_DIR, OUTPUT);
  pinMode(Z_STP, OUTPUT);
  pinMode(Z_LIM, INPUT);
  pinMode(Y_LIM, INPUT);
  pinMode(X_LIM, INPUT);
  pinMode(X_DIR, OUTPUT);
  pinMode(X_STP, OUTPUT);
  pinMode(Y_DIR, OUTPUT);
  pinMode(Y_STP, OUTPUT);

  home();
  tev();
}

// —————————————————————— Մոտորների աշխատանք ——————————————————————

void stepZ() {
  digitalWrite(Z_STP, HIGH);
  delay(time);
  digitalWrite(Z_STP, LOW);
  delay(time);
}

void stepX() {
  digitalWrite(X_STP, HIGH);
  delay(time);
  digitalWrite(X_STP, LOW);
  delay(time);
}

void loop(){
//stepX();
}
void stepY() {
  digitalWrite(Y_STP, HIGH);
  delay(time);
  digitalWrite(Y_STP, LOW);
  delay(time);
}

void Zmove(int steps, bool dir) {
  digitalWrite(Z_DIR, dir);
  for (int i = 0; i < steps; i++) {
    stepZ();
  }
}

void XYmove(int steps, bool dir) {
  digitalWrite(X_DIR, dir);
  digitalWrite(Y_DIR, dir);
  for (int i = 0; i < steps; i++) {
    stepX();
    stepY();
  }
}

// —————————————————————— Գլխավոր ֆունկցիաներ ——————————————————————

void korder(int Zposs, int XYposs,int Zto, int XYto) {
  int Zstepcount = round(Zto - Zposs);
  int XYstepcount = round(XYto - XYposs);

  if (Zstepcount > 0) {
    Zmove(Zstepcount, HIGH);
  } else if (Zstepcount < 0) {
    Zmove(abs(Zstepcount), LOW);
  }

  if (XYstepcount > 0) {
    XYmove(XYstepcount, HIGH);
  } else if (XYstepcount < 0) {
    XYmove(abs(XYstepcount), LOW);
  }

  Serial.print("Moved to Z: ");
  Serial.print(Zto);
  Serial.print(" | X and Y: ");
  Serial.println(XYto);
}

void tev() {
  x = 0;
  y = 0;

  for (int i = 0; i <= 2000; i++) {
    x1 = i*0.0005;
    y1 =  round ( (  sqrt(x1) -   x1   *   sqrt(x1)  )  *  1000)  * 0.00025 ;
    x1*=2000;
    y1*=2000;

    Serial.println(int(x1));
    Serial.print(" "); 
        Serial.print(int(y1)); 
        Serial.print(" "); 
        korder(x, y, x1, y1);
  }
}

void home()
{
  while(digitalRead(Z_LIM)==LOW)
{
  digitalWrite(Z_STP,HIGH);
  delay(time);
  digitalWrite(Z_STP,LOW);
  delay(time);
  if(digitalRead(Z_LIM)==HIGH) break;
}
while(digitalRead(Y_LIM)==HIGH || digitalRead(X_LIM)==HIGH)
{
if(digitalRead(Y_LIM)==HIGH)
  {
    digitalWrite(Y_DIR,LOW);
    digitalWrite(Y_STP,HIGH);
    delay(time);
    digitalWrite(Y_STP,LOW);
    delay(time);
  }
  if(digitalRead(X_LIM)==HIGH)
  {
    {
    digitalWrite(X_DIR,LOW);
    digitalWrite(X_STP,HIGH);
    delay(time);
    digitalWrite(X_STP,LOW);
    delay(time);
  }
  }
}
}