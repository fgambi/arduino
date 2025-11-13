/*
Gioco con tre led rossi, uno verde, buzzer e un pulsante
Faccio partire il gioco con il pulsante
si accendono i tre led rossi in sequenza e dopo un tempo random si accende quello verde
dopo l'accensione del led verde e il suono più acuto del buzzer bisogna premere il pulsante nel minor tempo possibile
Viene salvato il tempo minore (record)
*/

int puls=2;
int buzz=8;
int leds[4]={6,5,4,3};
bool gameincorso=0; //per far cominciare il gioco
uint32_t tempo; // per lampeggio led 
int x=0; // led che si accende
int differenza; // per contare il tempo di reazione
bool misurazioneTempo=0; // per aspettare che si prema il pulsante
int tempoAttuale; // variabile per salvare l'ultimo tempo di gioco
unsigned int record=10000; // TEMPO RECORD (IMPOSTATO ALL'INIZIO MOLTO ALTO, PER SALVARE IL PRIMO RECORD)

void setup(){
  for(int i=0;i<4;i++) // DICHIARO i/o
    pinMode(leds[i], OUTPUT);
  pinMode(buzz,OUTPUT);
  pinMode(puls,INPUT);

  Serial.begin(9600); // INIZIO SERIALE
  Serial.println("Inizio");
  tempo=millis(); // IMPOSTO TIMER PER LAMPEGGIO
}
void loop(){
  if(gameincorso==0&&digitalRead(puls)==0){ // SE IL GIOCO NON è IL CORSO E PREMO IL PULSANTE(PULLUP ESTERNO)
    delay(50); //DEBOUNCING
    gameincorso=1; // GIOCO IN CORSO
    inizio(); // FUNZIONE GIOCO
    
  }
}


void inizio(){
  
  while(gameincorso==1){ // MENTRE IL GIOCO è IN CORSO...
    if(millis()-tempo>=600){ // verifico se è passato il tempo corretto
      if(x<3){ // SE X (VARIABILE LED) è MINORE DI 3
        for(int i=0;i<4;i++) digitalWrite(leds[i],0); // spengo tutti i led 
        digitalWrite(leds[x],1); // ACCENDO LED 1 POI 2 POI 3 (LED ROSSI)
        tone(buzz,440,200); // FACCIO SUONARE IL BUZZER
        tempo=millis(); // RIAZZERO LA VARIABILE TEMPO
        x++; // INCREMENTO IL LED DA ACCENDERE
      }
      else if(x>=3){ // SE X è UGUALE A 3 (LED VERDE)
        tempo=millis(); 
        unsigned long timetowait = random(2000,4000); // IMPOSTO UN TEMPO CASUALE DA FAR ASPETTARE
        unsigned long time=millis(); 
        while(millis()-time<timetowait){ // CICLO PER VERIFICARE SE IL PULSANTE VIENE PREMUTO PRIMA DEL VIA
          if(digitalRead(puls)==0){
            Serial.println("Squalificato.");
            Serial.println("Premi il pulsante per rigiocare.");
            gameincorso=0;
            x=0;
            for(int i=0;i<4;i++) digitalWrite(leds[i],1); // spengo tutti i led 
            delay(500);
            for(int i=0;i<4;i++) digitalWrite(leds[i],0); // spengo tutti i led 
            delay(500);
            for(int i=0;i<4;i++) digitalWrite(leds[i],1); // spengo tutti i led 
            delay(500);
            for(int i=0;i<4;i++) digitalWrite(leds[i],0); // spengo tutti i led 
            delay(200);
            return; // FACCIO LAMPEGGIARE 2 VOLTE I LED E RITORNO AL LOOP 
          }
        }
        if(millis()-time>=timetowait){ // SE è TRASCORSO IL TEMPO RANDOM VADO A MISURARE IL TEMPO DI REAZIONE
          for(int i=0;i<4;i++) digitalWrite(leds[i],0); // spengo tutti i led 
          digitalWrite(leds[x],1);
          tone(buzz,880,800);
          measurTime(); // FUNZIONE PER CALCOLARE IL TEMPO DI REAZIONE
        }
        }
      }
  }
}



void measurTime(){
  misurazioneTempo=1;
  differenza=millis();
  while(misurazioneTempo==1){ // CICLO PER VERIFICARE QUANDO VIENE PREMUTO IL PULSANTE
    if(digitalRead(puls)==0){
      tempoAttuale=millis()-differenza; // CALCOLO IL TEMPO DI REAZIONE 
      Serial.print("Tempo di reazione: ");
      Serial.println(tempoAttuale);
      if(tempoAttuale<record){ // VERIFICO SE è UN RECORD
        record=tempoAttuale;
        Serial.println("Novo record!");
      }
      Serial.print("Tempo record: "); // STAMPO IL RECORD
      Serial.println(record);
      gameincorso=0; // FINE GIOCO
      x=0;
      for(int i=0;i<4;i++) digitalWrite(leds[i],0); // spengo tutti i led 
      misurazioneTempo=0; // FINE MISURAZIONE TEMPO
      delay(200);
    }
  }
}