#include <Wire.h>
#include <WiFi.h>
#include <MQTT.h>
#include <LiquidCrystal_I2C.h>
#define SIGNAL_PIN 35  // ESP32 pin GPIO35 connected to analog input of voltage sensor


WiFiClient net;
MQTTClient client;

String ssid="SSID";
String pass="PASSWORD";
unsigned long lastMillis = 0;


LiquidCrystal_I2C lcd (0x24, 16,2);  // Initialize the LCD library with I2C address and LCD size




// Floats for ADC voltage & Input voltage
float adc_voltage, in_voltage, adc_value, iavg, power;
 
// Floats for resistor values in divider (in ohms)
float R1 = 30000.0;
float R2 = 7500.0;
 
// Float for Reference Voltage
float ref_voltage = 5.0;




void connect() {
  Serial.print("checking wifi...");
  while (WiFi.status() != WL_CONNECTED) {
    Serial.print(".");
    delay(1000);
  }

  Serial.print("\nconnecting...");
  while (!client.connect("nodemcu_client")) {
    Serial.print(".");
    delay(1000);
  }
  Serial.println("\nconnected!");
}


void setup()
{
  Serial.begin(115200);   // Setup Serial Monitor
  lcd.init ();           // initialize the lcd
  lcd.backlight ();      // Turn on the backlight on LCD. 
  lcd.setCursor (0, 0);
  lcd.print ("DC MICROGRID");
  lcd.setCursor (0, 1);
  lcd.print ("MONITORING");
  lcd.clear(); 
  WiFi.begin(ssid, pass);
  client.begin("IP Address of the MQTT Server",net);
  client.onMessage(messageReceived);
  connect();
  delay(10); 
}


void messageReceived(String &topic, String &payload) {
  Serial.println("incoming: " + topic + " - " + payload);

  // Note: Do not use the client in the callback to publish, subscribe or
  // unsubscribe as it may cause deadlocks when other things arrive while
  // sending and receiving acknowledgments. Instead, change a global variable,
  // or push to a queue and handle it in the loop after calling `client.loop()`.
}


 
void loop() {
  // Read the Analog Input
  adc_value = analogRead(SIGNAL_PIN);
 
  // Determine voltage at ADC input
  adc_voltage  = (adc_value * ref_voltage) / (5.6 * 1024.0);
 
  // Calculate voltage at divider input
  in_voltage = adc_voltage / (R2 / (R1 + R2)) ;

  // Float for Current
  float average = 0;
  for(int i = 0; i < 1000; i++) 
  {
    average = average + (2.7 - 0.001*(analogRead(34))) / 1000;
    iavg = average * 13.75;
    if(iavg < 0.09){
      iavg = 0;
    }
  }

  power = in_voltage * iavg;

  // Print results to Serial Monitor to 2 decimal places
  Serial.print("Input Current : " + (String) iavg);
  Serial.print("\n");
  Serial.print("Input Voltage : " + (String) in_voltage);
  Serial.print("\n");
  Serial.print("Input Power : " + (String) power);
  Serial.print("\n");
  lcd.clear();
  if (isnan(in_voltage) || isnan(iavg)) {
    lcd.setCursor(0, 0);
    lcd.print("Failed");
  } else {
    lcd.setCursor (0, 0);
    lcd.print ("VOLTAGE: ");
    lcd.print (in_voltage, 2);
    lcd.print (" V");
    //Here cursor is placed on second line 
    lcd.setCursor(0, 1);
    lcd.print("CURRENT: ");
    lcd.print(iavg, 2);
    lcd.print(" A");
  }


  client.loop();
  if (!client.connected()) {
    connect();
  }

  // publish a message roughly every 5 second.
  if (millis() - lastMillis > 5000) {
    lastMillis = millis();
    if (isnan(in_voltage) || isnan(iavg) || isnan(power)) {
      Serial.println("Failed to read from sensors!");
      return;
    }
    client.publish("nodemcu/solar1","{\"voltage\":"+String(in_voltage)+", \"current\":"+String(iavg)+", \"power\":"+String(power)+"}");
  } 


  delay(1000);
}
