void setup() {
  // #include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "PMS.h"

// ตั้งค่าขนาดหน้าจอ OLED (128x64 พิกเซล)
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

// ตั้งค่าการสื่อสารกับเซ็นเซอร์ PMS ผ่าน Serial2 (ขา RX=16, TX=17)
PMS pms(Serial2);
PMS::DATA data;

void setup() {
  Serial.begin(115200);
  
  // เริ่มต้น Serial2 ที่ความเร็ว 9600 (ค่ามาตรฐานของเซ็นเซอร์ PMS)
  Serial2.begin(9600, SERIAL_8N1, 16, 17);

  // เริ่มต้นการทำงานของหน้าจอ OLED (Address ปกติคือ 0x3C)
  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println(F("ไม่พบหน้าจอ OLED กรุณาตรวจสอบการต่อสาย"));
    for(;;); // หยุดทำงานหากหาจอไม่เจอ
  }

  // แสดงข้อความตอนเปิดเครื่อง
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(15, 25);
  display.println("PM2.5 Air Monitor");
  display.setCursor(25, 40);
  display.println("Starting up...");
  display.display();
  delay(2000);
}

void loop() {
  // อ่านข้อมูลจากเซ็นเซอร์
  if (pms.read(data)) {
    int pm1_0 = data.PM_AE_UG_1_0;
    int pm2_5 = data.PM_AE_UG_2_5;
    int pm10  = data.PM_AE_UG_10_0;

    // 1. แสดงผลทาง Serial Monitor (ในคอมพิวเตอร์)
    Serial.print("PM 1.0: "); Serial.print(pm1_0); Serial.print(" ug/m3 | ");
    Serial.print("PM 2.5: "); Serial.print(pm2_5); Serial.print(" ug/m3 | ");
    Serial.print("PM 10: ");  Serial.print(pm10);  Serial.println(" ug/m3");

    // 2. แสดงผลบนหน้าจอ OLED
    display.clearDisplay();
    
    // ส่วนหัวข้อ
    display.setTextSize(1);
    display.setCursor(0, 0);
    display.print("PM 2.5 (ug/m3)");
    
    // แสดงตัวเลขค่า PM 2.5 ขนาดใหญ่
    display.setTextSize(3);
    display.setCursor(0, 16);
    display.print(pm2_5);

    // แสดงสถานะคุณภาพอากาศตามเกณฑ์มาตรฐาน
    display.setTextSize(1);
    display.setCursor(70, 22);
    if (pm2_5 <= 15) {
      display.print("Very Good");
    } else if (pm2_5 <= 25) {
      display.print("Good");
    } else if (pm2_5 <= 37.5) {
      display.print("Moderate");
    } else if (pm2_5 <= 75) {
      display.print("Unhealthy");
    } else {
      display.print("Hazardous");
    }

    // เส้นคั่นและค่า PM1.0 / PM10 ด้านล่าง
    display.drawLine(0, 48, 128, 48, SSD1306_WHITE);
    display.setCursor(0, 53);
    display.print("PM1.0: "); display.print(pm1_0);
    display.setCursor(68, 53);
    display.print("PM10: ");  display.print(pm10);

    display.display();
  }
}put your setup code here, to run once:

}

void loop() {
  // put your main code here, to run repeatedly:

}
