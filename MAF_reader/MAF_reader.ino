/*
 * Author: Joshua Reese
 * Date:25/08/02
 * IDE V2.3.6
 */

#include <math.h>
#include <LiquidCrystal.h>
// initialize the library with the numbers of the interface pins
const int rs = 12, en = 11, d4 = 5, d5 = 4, d6 = 3, d7 = 2;
LiquidCrystal lcd(rs, en, d4, d5, d6, d7);

#include <dht11.h>
dht11 DHT; //Note:DHT on behalf of the temperature and humidity sensor
const int dht11_data = 6;
int temp=0;
int hum=0;

int MAF_raw_voltage_Pin = A0;    // select the input pin for the potentiometer
int ledPin = 13;      // select the pin for the LED
float reference_voltage = 5;
float adc_range = 1023;
float MAF_raw_voltage = 0;
float MAF_mgpersec = 0;
float MAF_CFM = 0;  // variable to store the value coming from the sensor
int decimalPlaces = 4;

float air_dencity = 0.075; // lb/ft³ 0.0012; // g/cm³
float conv_mg_to_lb = 453592.37; 
float conv_mg_to_kg = 1000000; //convert mg to kg and m³ to ft³ if needed

void setup() {
  // declare the ledPin as an OUTPUT:
  pinMode(ledPin, OUTPUT);
  Serial.begin(9600);

  // set up the LCD's number of columns and rows:
  lcd.begin(16,2);
}

void loop() {

  MAF_data();
  
  delay(500);
}

void MAF_data()
{
 MAF_raw_voltage = analogRead(MAF_raw_voltage_Pin) * reference_voltage / adc_range;

 //MAF_mgpersec = 20237-29936 * MAF_raw_voltage + 15850 * MAF_raw_voltage * MAF_raw_voltage;
 //MAF_mgpersec = 8491-21020 * MAF_raw_voltage + 14435 * MAF_raw_voltage * MAF_raw_voltage;
 MAF_mgpersec = -679 + 8119 * MAF_raw_voltage - 848 * MAF_raw_voltage * MAF_raw_voltage + 2038 * MAF_raw_voltage * MAF_raw_voltage * MAF_raw_voltage; //r^2 = .999

 //MAF_mgpersec = 6519 * exp(0.763*MAF_raw_voltage);;

 MAF_CFM = (MAF_mgpersec * 60) / (air_dencity * conv_mg_to_lb);
 lcd.setCursor(0, 0);
 Serial.print(MAF_CFM , decimalPlaces);
 lcd.print(MAF_CFM , decimalPlaces);
 Serial.print(" CFM ");
 lcd.print(" CFM, ");
 Serial.print(MAF_raw_voltage , decimalPlaces);
 Serial.print(" MAF_raw_voltage, ");
 Serial.print(MAF_mgpersec , decimalPlaces);
 Serial.println(" MAF_mgpersec");
}

void LCD_Display()
{
 lcd.setCursor(0, 0);
 lcd.print("0");
}