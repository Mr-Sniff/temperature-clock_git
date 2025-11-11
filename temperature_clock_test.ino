/*
* Name: övningsprojekt
* Author: Victor Huke
* Date: 2025-10-8
* Description: This project uses a ds3231 to measure time and displays the time to an 1306 oled display, 
* Further, it measures temprature and displays a mapped value to a 9g-servo-motor
*/

// Include Libraries
#include <RTClib.h>
#include <Wire.h>
#include <U8glib.h>

U8GLIB_SSD1306_128X64 u8g(U8G_I2C_OPT_NO_ACK);  // Display which does not send AC



// Init constants

// Init global variables

// Construct objects
RTC_DS3231 rtc;

void setup() {
  // init communication
  Serial.begin(9600);
  Wire.begin();

  // Init Hardware
  rtc.begin();

  // Settings
  rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
  u8g.setFont(u8g_font_6x10);
}

void loop() {
  
  oledWrite(getTime(), getDate(), getTemp());
  //servoWrite( getTemp() ); //remove comment when the function is written

  //Serial.println(getTime());
  //Serial.println(getTemp());
  

  delay(200);
}


/*
*This function reads time from an ds3231 module and package the time as a String
*Parameters: Void
*Returns: time in hh:mm:ss as String
*/
String getTime() {
  DateTime now = rtc.now();
  return String(now.hour()) + ":" + String(now.minute()) + ":" + String(now.second());
}

String getDate() {
  DateTime now = rtc.now();
  return String(now.day()) + "-" + String(now.month()) + "-" + String(now.year());
}


/*
* This function takes temprature from ds3231 and returns as a float
*Parameters: Void
*Returns: temprature as string
*/
String getTemp() {
  
  return String(rtc.getTemperature());
}

/*
* This function takes a string and draws it to an oled display
*Parameters: - text: String to write to display
*Returns: void
*/
void oledWrite(String text, String date, String temp) {
  // picture loop
  u8g.firstPage();
  do {
    
    u8g.drawStr(0, 8, ("Time: " + text).c_str());
    /*
    u8g.drawStr(0, 28, ("Date: " + date).c_str());
    u8g.drawStr(0, 40, ("Temp: " + temp).c_str());
    */


    //Draw hands
    DateTime now = rtc.now();
    int hour = now.hour();
    int minute = now.minute();
    int second = now.second();
    int radius = 20;
    u8g.drawCircle(64, 32, radius);

    //Angle 
    float hourAng = (hour % 12) * 30 * DEG_TO_RAD + (minute * 0.5) * DEG_TO_RAD;
    float minAng = minute * 6 * DEG_TO_RAD;
    float secAng = second * 6 * DEG_TO_RAD;
    //Sec
    int sx = 64 - 20 * sin(secAng);
    int sy = 32 - 20 * cos(secAng);
    u8g.drawLine(64, 32, 128-sx, sy);    
    //min
    int mx = 64 - 15 * sin(minAng);
    int my = 32 - 15 * cos(minAng);
    u8g.drawLine(64, 32, 128-mx, my);
    //hour
    int hx = 64 - 10 * sin(hourAng);
    int hy = 32 - 10 * cos(hourAng);
    u8g.drawLine(64, 32, 128-hx, hy);


  } while (u8g.nextPage());
}




/*
* takes a temprature value and maps it to corresppnding degree on a servo
*Parameters: - value: temprature
*Returns: void
*/
void servoWrite(float value) {
}