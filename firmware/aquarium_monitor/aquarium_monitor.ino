  
  #define BLYNK_PRINT Serial
  
  
  #include <ESP8266_Lib.h>
  #include <BlynkSimpleShieldEsp8266.h>
  // Include the libraries we need
  #include <OneWire.h>
  #include <DallasTemperature.h>
  
  // Data wire is plugged into port 2 on the Arduino
  #define ONE_WIRE_BUS 7
  
  // Setup a oneWire instance to communicate with any OneWire devices (not just Maxim/Dallas temperature ICs)
  OneWire oneWire(ONE_WIRE_BUS);
  
  // Pass our oneWire reference to Dallas Temperature.
  DallasTemperature sensors(&oneWire);
  
  // You should get Auth Token in the Blynk App.
  // Go to the Project Settings (nut icon).
  char auth[] = "YOUR_BLYNK_AUTH_TOKEN";
  
  // Your WiFi credentials.
  // Set password to "" for open networks.
  char ssid[] = "YOUR_WIFI_NAME";
  char pass[] = "YOUR_WIFI_PASSWORD";
  
  // Hardware Serial on Mega, Leonardo, Micro...
  //#define EspSerial Serial1
  
  // or Software Serial on Uno, Nano...
  #include <SoftwareSerial.h>
  SoftwareSerial EspSerial(9, 8); // RX, TX
  
  // Your ESP8266 baud rate:
  #define ESP8266_BAUD 9600
  
  ESP8266 wifi(&EspSerial);
  
  float calibration = 10.20;
  unsigned int counter = 0;
  
  void setup()
  {
    // Debug console
    Serial.begin(9600);
    sensors.begin();
  
    delay(10);
  
    // Set ESP8266 baud rate
    EspSerial.begin(ESP8266_BAUD);
    delay(10);
  
    Blynk.begin(auth, wifi, ssid, pass);
  }
  float sum = 0;
  float ph_val;
  void loop()
  {
    if (counter < 10)
    {
      sum = sum + analogRead(A0);
      counter++;
    }
    else
    {
      sum = sum / 10;
      counter = 0;
      float volt = (float)sum * 5;
      volt = volt / 1024/6;
       ph_val= (-5.70 * volt + calibration);
     
      //Serial.println(ph_val);
    }
    int moist = analogRead(A1)*100;
    moist = moist/1024;
    sensors.requestTemperatures();
    float temp =  sensors.getTempCByIndex(0);
  
    Blynk.run();
      Blynk.virtualWrite(V1, temp);
     Blynk.virtualWrite(V2, ph_val);
  }
