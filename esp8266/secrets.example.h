// secrets.example.h
// -----------------------------------------------------------------
// วิธีใช้: copy ไฟล์นี้เป็น "secrets.h" (อยู่โฟลเดอร์เดียวกัน) แล้วแก้ค่าจริง
// secrets.h อยู่ใน .gitignore จะไม่ถูก commit ขึ้น GitHub
// -----------------------------------------------------------------
#ifndef SECRETS_H
#define SECRETS_H

#define WIFI_SSID "YOUR_WIFI_SSID"
#define WIFI_PASSWORD "YOUR_WIFI_PASSWORD"

// ต้องตรงกับ MQTT_USERNAME / MQTT_PASSWORD ในไฟล์ .env ของฝั่ง server
#define MQTT_USER "smartbin"
#define MQTT_PASS "CHANGE_ME"

#endif
