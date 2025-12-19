/*
  Doc_Arduino - german Arduino Forum
  IDE 1.8.5
  Arduino Mega2560

  29.06.2018
    
*/


const byte SCLK = 2;   // Takteingang vom AD
const byte DIN = 3;    // Datenausgang vom AD

 
struct t_data
{
  bool ready_flag = false;
  int32_t data_measurement = 0;
  uint8_t data_status = 0;
} AD;
 
                    
void setup() {
  
  Serial.begin(9600);
  
  pinMode(SCLK, OUTPUT);
  pinMode(DIN, INPUT_PULLUP);
  digitalWrite(SCLK, HIGH);
}


 void loop () {

  AD.ready_flag = detect_ready();          
 
  if (AD.ready_flag) {                    // Ready erkannt, lese Daten ein ...
    read_data();             
  }

  show_daten();                           // aller 500ms
}  // loop ENDE


void read_data()                          // 32 Bits einlesen
{
  AD.data_measurement = 0;
  AD.data_status = 0;
  
  for (uint8_t i=24;i>0;i--) {            // 24 Durchläufe, MSB first                                         
    digitalWrite(SCLK, LOW);              // Clocktakt erzeugen
    digitalWrite(SCLK, HIGH);             
    if ( digitalRead(DIN) ) {             // wenn Data HIGH ist, dann 
      AD.data_measurement |= (1UL << i);  // Bits ver_ODERN     
    }                                                                             
  } 
   
  for (uint8_t i=8;i>0;i--) {             // 8 Durchläufe                                         
    digitalWrite(SCLK, LOW);                                
    digitalWrite(SCLK, HIGH);                   
    if ( digitalRead(DIN) ) {           
      AD.data_status |= (1UL << i);        
    }                                                                                
  } 
}


bool detect_ready ()
{  
  bool valid = false;
    
  if ( !digitalRead(DIN) ) {              // DOUT/READY auf "LOW" ?
    valid = true;
  }  
    
  return valid;
}


void formatiere_daten (int32_t data)
{
  for (char i=23;i>=16;i--) {
    Serial.print(bitRead(data,i)); 
  }
  Serial.print('.');
  for (char i=15;i>=8;i--) {
    Serial.print(bitRead(data,i)); 
  }
  Serial.print('.');
  for (char i=7;i>=0;i--) {
    Serial.print(bitRead(data,i)); 
  }
  Serial.print('\t');
} 


void show_daten ()
{  
  static uint32_t last_ms = 0;
  
  if (millis() - last_ms < 500)  return;                        // Abbruch
  last_ms = millis();
  formatiere_daten(AD.data_measurement); Serial.print('\t');    // Debug
  formatiere_daten(AD.data_status); Serial.print('\t');         // Debug
  Serial.print(AD.data_measurement); Serial.print('\t');
  Serial.println(AD.data_status);
}
