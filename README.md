<div align="center">

# 🗑️ Smart Trash Bin IoT System

**ระบบถังขยะอัจฉริยะ แจ้งเตือนเมื่อขยะเต็มและมีกลิ่น แบบเรียลไทม์**

![ESP8266](https://img.shields.io/badge/ESP8266-NodeMCU-E7352C?logo=espressif&logoColor=white)
![MQTT](https://img.shields.io/badge/MQTT-Mosquitto-660066?logo=eclipsemosquitto&logoColor=white)
![FastAPI](https://img.shields.io/badge/FastAPI-Python-009688?logo=fastapi&logoColor=white)
![MongoDB](https://img.shields.io/badge/MongoDB-7-47A248?logo=mongodb&logoColor=white)
![Docker](https://img.shields.io/badge/Docker-Compose-2496ED?logo=docker&logoColor=white)
![Tests](https://img.shields.io/badge/tests-10%2F10%20passed-brightgreen)

[ภาพรวม](#-ภาพรวม) •
[เริ่มใช้งานเร็ว](#-เริ่มใช้งานเร็ว-quick-start) •
[คู่มือผู้ใช้](#-คู่มือการใช้งาน-user-manual) •
[คู่มือนักพัฒนา](#️-คู่มือนักพัฒนา-developer-manual) •
[ผลการทดสอบ](#-ผลการทดสอบ)

<br>

<img src="docs/images/dashboard.png" alt="Web Dashboard" width="900">

</div>

---

## ✨ ภาพรวม

ถังขยะที่ **วัดระดับขยะด้วย Ultrasonic (HC-SR04)** และ **ดมกลิ่นด้วย MQ-136** แล้วเตือนทั้งที่ตัวถัง (LED · OLED · Buzzer) และบนเว็บ ผู้ใช้ดูสถานะทุกถังในบ้านผ่านผังบ้าน ปรับเกณฑ์แจ้งเตือน และสั่งปิดเสียงได้จากระยะไกล

| ไอคอน | ฟีเจอร์ | รายละเอียด |
| :---: | :--- | :--- |
| 📏 | **วัดระดับขยะ** | คำนวณ % ความจุจากระยะ และเตือนเมื่อถังใกล้เต็ม |
| 👃 | **ตรวจจับกลิ่น** | อ่านค่าก๊าซจาก MQ-136 และเตือนเมื่อเกินเกณฑ์ |
| 🚦 | **เตือนที่ตัวถัง** | ไฟ 3 สี · จอ OLED · เสียง Buzzer |
| 🏠 | **Dashboard ผังบ้าน** | ดูทุกถังบนผังบ้าน คลิกดูรายละเอียดแต่ละถัง |
| 🔇 | **Snooze / Away Mode** | ปิดเสียง 5 นาที หรือปิดถาวรตอนไม่อยู่บ้าน |
| ⚙️ | **ตั้งค่าจากระยะไกล** | ปรับเกณฑ์กลิ่นและระยะเต็มผ่านเว็บ ไม่ต้อง flash บอร์ดใหม่ |
| ⏱️ | **คาดการณ์เวลาเต็ม (ETA)** | ประมาณว่าถังจะเต็มเมื่อไรจากข้อมูลย้อนหลัง |
| 📈 | **ประวัติย้อนหลัง** | กราฟระยะ / ระดับขยะ / ค่ากลิ่น และ log การแจ้งเตือน |

### 📸 ใช้งานจริง

<table>
  <tr>
    <td align="center" width="33%"><img src="docs/images/demo-bin.jpg" alt="ถังขยะต้นแบบ" height="260"><br><sub><b>ถังขยะต้นแบบ</b><br>เซนเซอร์ติดที่ฝาถัง</sub></td>
    <td align="center" width="33%"><img src="docs/images/demo-alert.jpg" alt="แจ้งเตือนบน Dashboard" height="260"><br><sub><b>แจ้งเตือนบน Dashboard</b><br>ขยะเต็ม → เว็บเด้งเตือนทันที</sub></td>
    <td align="center" width="33%"><img src="docs/images/demo-board.jpg" alt="บอร์ดตอบสนอง" width="260"><br><sub><b>บอร์ดตอบสนอง</b><br>ไฟแดงติด · OLED ขึ้น <code>CHANGE</code></sub></td>
  </tr>
</table>

### 🧭 สถาปัตยกรรมระบบ

<p align="center"><img src="docs/architecture.png" alt="System Architecture" width="850"></p>

```mermaid
flowchart LR
    subgraph Hardware["อุปกรณ์ (ESP8266)"]
        HC["HC-SR04<br/>(วัดระยะ)"] --> ESP["ESP8266 NodeMCU"]
        MQ["MQ-136<br/>(วัดกลิ่น)"] --> ESP
        ESP --> LED["LED 3 สี"]
        ESP --> BUZ["Buzzer"]
        ESP --> OLED["OLED 0.96 inch"]
    end
    subgraph Server["Docker Compose (Server)"]
        MOSQ["Mosquitto<br/>:1883"]
        COL["Python Collector"]
        MDB[("MongoDB 7")]
        WEB["FastAPI + Dashboard<br/>:8081"]
    end
    UI["🌐 Web Browser<br/>(PC / มือถือ)"]

    ESP -- "publish data" --> MOSQ
    MOSQ -- "subscribe" --> COL
    COL --> MDB
    MDB --> WEB
    WEB -- "REST API" --> UI
    WEB -- "config / command" --> MOSQ
    MOSQ -- "ส่งกลับบอร์ด" --> ESP
```

---

## 🚀 เริ่มใช้งานเร็ว (Quick Start)

> ต้องมี [Docker Desktop](https://www.docker.com/products/docker-desktop/) และ Arduino IDE · พอร์ต `1883` กับ `8081` ต้องว่าง

**1. รันฝั่ง Server**

```bash
cp .env.example .env          # แล้วแก้ MQTT_PASSWORD เป็นรหัสของตัวเอง
docker compose up -d --build
docker compose ps             # mqtt, mongodb, collector, backend ต้องเป็น Up
```

**2. ตั้งค่าบอร์ด ESP8266**

```bash
cp esp8266/secrets.example.h esp8266/secrets.h
```

- ใส่ WiFi และ MQTT login (ให้ตรงกับ `.env`) ใน `esp8266/secrets.h`
- ใส่ IP เครื่องที่รัน Docker ใน `MQTT_BROKER` ของ `esp8266/config.h`
- Upload `esp8266/esp8266.ino` ลงบอร์ด ([ดูขั้นตอนละเอียด](#24-คอมไพล์และอัปโหลดโค้ดลงบอร์ด-esp8266))

**3. เปิด Dashboard** → `http://localhost:8081` (หรือ `http://<IP-Server>:8081` จากมือถือ)

---

## 📖 คู่มือการใช้งาน (User Manual)

### 1.1 หน้า Dashboard

เปิดเบราว์เซอร์ไปที่ `http://<IP_เครื่อง_Server>:8081` หน้าจอหลักมี 4 ส่วน:

1. **KPI Summary** — จำนวนถังทั้งหมด / ออนไลน์ / เขียว / เหลือง / แดง
2. **Interactive Floorplan** — ผังบ้าน (Kitchen, Living Room, Bedroom, Bathroom, Porch) พร้อมมาร์กเกอร์สีสถานะของแต่ละถัง **คลิกมาร์กเกอร์** เพื่อดูการ์ดของถังนั้น
3. **Bin List** — ระยะ, ค่ากลิ่น, % ความจุ, ป้ายสถานะ และปุ่มจัดการเสียง
4. **Forecast & Timeline** — เวลาคาดว่าถังจะเต็ม และเหตุการณ์ล่าสุด

### 1.2 สีสถานะ

| สถานะ | สี | ความหมาย | ที่ตัวถัง | บนเว็บ |
| :---: | :---: | :--- | :--- | :--- |
| **ปกติ** | 🟢 | ขยะยังน้อย กลิ่นปกติ | ไฟเขียว · OLED `NORMAL` | แถบเขียว |
| **ใกล้เต็ม** | 🟡 | ขยะเกินครึ่งถัง (ระยะ ≤ 10 cm) | ไฟเหลือง · OLED `NORMAL` | แถบเหลือง |
| **วิกฤต** | 🔴 | **ถังเต็ม** หรือ **กลิ่นแรง** | ไฟแดง · Buzzer ดัง · OLED `CHANGE` | กรอบแดง กระพริบบนผังบ้าน |
| **ออฟไลน์** | ⚪ | ไม่ส่งข้อมูลเกิน 30 วินาที | — | ป้าย "ออฟไลน์" |

### 1.3 ควบคุมเสียงเตือน

เมื่อถังเป็น 🔴 Buzzer จะดังต่อเนื่อง กดจากหน้าเว็บได้ 3 แบบ:

| ปุ่ม | โหมด | พฤติกรรม |
| :--- | :--- | :--- |
| `🔇 ปิด 5 นาที` | **Snooze** | เงียบ 5 นาที ไฟแดงยังเตือนอยู่ · ถ้าเทขยะแล้วจะเปิดเสียงคืนเองทันที · ครบ 5 นาทีแล้วยังเต็มจะดังใหม่ |
| `🏠 ปิดถาวร (ไม่อยู่บ้าน)` | **Away** | เงียบไม่มีกำหนด จนกว่าจะกดเปิดเอง · กดล่วงหน้าตอนถังยังเขียวก็ได้ |
| `🔊 เปิดเสียงคืนทันที` | **Unmute** | ยกเลิก Snooze / Away ทันที (ปุ่มจะโผล่เมื่ออยู่ในโหมดปิดเสียง) |

### 1.4 ตั้งค่าเกณฑ์แจ้งเตือน

1. กด **`⚙ ตั้งค่าเกณฑ์แจ้งเตือน`** มุมขวาบน
2. ปรับแถบเลื่อน
   - **เกณฑ์กลิ่น (MQ-136):** 0 – 1023 (ค่าเริ่มต้น `600`)
   - **ระยะเต็มถัง:** 2.0 – 400.0 cm (ค่าเริ่มต้น `4.0` = เหลือระยะถึงฝา ≤ 4 cm ถือว่าเต็ม)
3. ดู Preview สีสถานะ แล้วกด **บันทึกเกณฑ์** → ระบบส่งค่าไปบอร์ดผ่าน MQTT (retained) ทันที

### 1.5 ประวัติและสถิติ

- **🔔 กระดิ่ง** — ประวัติการเตือนสีแดง, Snooze, Away และการเปิดเสียงคืน
- **📋 ตารางเหตุการณ์** — log ละเอียด กรองตามสีได้
- **ETA** — คำนวณจากอัตราการสะสมขยะ ว่าจะเต็มในอีกกี่ชั่วโมง / วัน

---

## 🛠️ คู่มือนักพัฒนา (Developer Manual)

### 2.1 โครงสร้างโปรเจกต์

<details>
<summary><b>ดูโครงสร้างไฟล์ทั้งหมด</b></summary>

```text
smart_bin/
├── README.md
├── docker-compose.yml          # รวมทุก Service
├── .env.example                # ตัวอย่าง config (copy เป็น .env — ไม่ถูก commit)
│
├── docs/
│   ├── images/                 # รูปประกอบ README
│   ├── requirement.pdf         # Requirement Spec
│   ├── architecture.png        # System Architecture
│   ├── circuit.png             # Circuit Diagram
│   ├── mqtt-design.md          # MQTT Topics & Payloads
│   └── api-design.md           # REST API Design
│
├── esp8266/                    # Firmware (Arduino IDE)
│   ├── esp8266.ino
│   ├── config.h                # MQTT IP, Topics, ค่าคงที่
│   └── secrets.example.h       # ตัวอย่าง WiFi / MQTT login (copy เป็น secrets.h)
│
├── mqtt/mosquitto.conf         # Mosquitto Broker (บังคับ login)
├── collector/collector.py      # MQTT → validate → MongoDB
├── backend/
│   ├── app.py                  # FastAPI: REST API + MQTT Publisher
│   └── static/                 # หน้า Dashboard (HTML/CSS/JS)
├── web/                        # Dashboard แบบ Nginx standalone
├── database/init-mongo.js      # สร้าง DB, Collections & Indexes
└── test/test_report.md         # รายงานผลการทดสอบ
```

</details>

### 2.2 ฮาร์ดแวร์

<table>
  <tr>
    <td align="center"><img src="docs/images/hardware-block.jpg" alt="Hardware Block Diagram" width="420"><br><sub>Hardware Block Diagram</sub></td>
    <td align="center"><img src="docs/circuit.png" alt="Circuit Diagram" width="420"><br><sub>Circuit / Wiring Diagram</sub></td>
  </tr>
</table>

**Pin Assignment — ESP8266 NodeMCU v1.0**

| อุปกรณ์ | ขาอุปกรณ์ | ขา ESP8266 | หมายเหตุ |
| :--- | :--- | :---: | :--- |
| **HC-SR04** (วัดระยะ) | TRIG / ECHO | `D6` / `D7` | ไฟเลี้ยง 5V (`VIN`) |
| **MQ-136** (วัดก๊าซ) | AOUT | `A0` | ไฟเลี้ยง 5V · อ่านค่า 0–1023 |
| **OLED 0.96"** (SSD1306 I2C) | SCL / SDA | `D3` / `D4` | ไฟเลี้ยง 3V3 |
| **LED แดง / เหลือง / เขียว** | Anode (+) | `D1` / `D2` / `D5` | ผ่าน R 220 Ω ลงกราวด์ |
| **Buzzer** | + | `D0` | `tone()` 2,500 Hz |

> ทุกอุปกรณ์ใช้ GND ร่วมกัน

### 2.3 รันฝั่ง Server (Docker Compose)

```bash
cp .env.example .env     # แก้ MQTT_PASSWORD ก่อน
docker compose up -d --build
docker compose ps
```

<details>
<summary><b>ค่าใน <code>.env</code></b></summary>

```ini
MQTT_BROKER=mqtt
MQTT_PORT=1883
MQTT_USERNAME=smartbin
MQTT_PASSWORD=CHANGE_ME          # ← เปลี่ยน
MQTT_TOPIC=smartbin/+/data
MQTT_CONFIG_TOPIC_PREFIX=smartbin
MONGO_URL=mongodb://mongodb:27017
MONGO_DB_NAME=smartbin_db
MONGO_COLLECTION_NAME=smartbin_readings
MONGO_THRESHOLD_COLLECTION_NAME=smartbin_thresholds
KNOWN_BINS=smartbin01
BIN_OFFLINE_THRESHOLD_SECONDS=30
MQ_DANGER_DEFAULT=600
FULL_DISTANCE_DEFAULT=4.0
```

</details>

<p align="center"><img src="docs/images/network.jpg" alt="Network Diagram" width="700"><br><sub>Network Diagram</sub></p>

### 2.4 คอมไพล์และอัปโหลดโค้ดลงบอร์ด ESP8266

1. **ติดตั้ง Library** ใน Arduino IDE (*Sketch → Include Library → Manage Libraries*)
   `Adafruit SSD1306` · `Adafruit GFX Library` · `PubSubClient`
   และ ESP8266 Board Package ผ่าน Board Manager URL:
   `http://arduino.esp8266.com/stable/package_esp8266com_index.json`
2. **ตั้งค่าข้อมูลลับ** — copy `esp8266/secrets.example.h` เป็น `secrets.h` (อยู่ใน `.gitignore`)
   ```cpp
   #define WIFI_SSID     "Your_WiFi_SSID"
   #define WIFI_PASSWORD "Your_WiFi_Password"
   #define MQTT_USER     "smartbin"     // = MQTT_USERNAME ใน .env
   #define MQTT_PASS     "CHANGE_ME"    // = MQTT_PASSWORD ใน .env
   ```
3. **ตั้ง IP Server** ใน `esp8266/config.h`
   ```cpp
   #define MQTT_BROKER "192.168.1.100"   // IP เครื่องที่รัน Docker (ดูจาก ipconfig)
   #define BIN_ID      "smartbin01"
   ```
4. **Upload** — Board: *NodeMCU 1.0 (ESP-12E Module)* · Port: *COM…* (CP210x / CH340) → กด Upload รอ `Done uploading`

### 2.5 MQTT Topics & Payloads

| Topic | ทิศทาง | Retain | หน้าที่ |
| :--- | :---: | :---: | :--- |
| `smartbin/<BIN_ID>/data` | บอร์ด → Server | – | ข้อมูลเซนเซอร์ทุก ~300 ms |
| `smartbin/<BIN_ID>/config` | Server → บอร์ด | ✅ | เกณฑ์แจ้งเตือนใหม่ |
| `smartbin/<BIN_ID>/command` | Server → บอร์ด | ❌ | คำสั่งครั้งเดียว เช่น Snooze |

<details>
<summary><b>ตัวอย่าง Payload</b></summary>

**data**
```json
{ "bin_id": "smartbin01", "distance": 3.8, "mq_value": 265,
  "hc_full": true, "mq_danger": false, "snoozed": false, "permanent_mute": false }
```

**config**
```json
{ "mq_danger": 650, "full_distance": 5.0 }
```

**command** — `{"action": "snooze"}` · `{"action": "permanent_mute"}` · `{"action": "unsnooze"}`

</details>

### 2.6 REST API

Base URL: `http://<IP>:8081`

| Method | Endpoint | คำอธิบาย |
| :---: | :--- | :--- |
| `GET` | `/api/config` | ค่า config ของระบบ (รายชื่อถัง, เวลา offline) |
| `GET` | `/api/bins` | รายชื่อถังทั้งหมด |
| `GET` | `/api/bins/{bin_id}/latest` | ข้อมูลเซนเซอร์ล่าสุด |
| `GET` | `/api/bins/{bin_id}/history?limit=120` | ข้อมูลย้อนหลัง (ใหม่ → เก่า) |
| `GET` | `/api/bins/{bin_id}/threshold` | เกณฑ์ปัจจุบัน |
| `POST` | `/api/bins/{bin_id}/threshold` | ตั้งเกณฑ์ใหม่ `{"mq_danger": 650, "full_distance": 5.0}` |
| `POST` | `/api/bins/{bin_id}/snooze` | ปิดเสียง 5 นาที |
| `POST` | `/api/bins/{bin_id}/mute_permanent` | ปิดเสียงถาวร (Away) |
| `POST` | `/api/bins/{bin_id}/unsnooze` | เปิดเสียงคืน |

<details>
<summary><b>ตัวอย่าง Response</b></summary>

```jsonc
// GET /api/bins/smartbin01/latest
{ "bin_id": "smartbin01", "distance": 4.1, "mq_value": 310, "hc_full": false,
  "snoozed": false, "permanent_mute": false, "received_at": "..." }

// POST /api/bins/smartbin01/threshold
{ "saved": true, "published_to_device": true, ... }

// POST /api/bins/smartbin01/snooze
{ "sent": true, "bin_id": "smartbin01", "action": "snooze" }
```

รายละเอียดเต็มอยู่ใน [docs/api-design.md](docs/api-design.md)

</details>

### 2.7 MongoDB Schema

Database: `smartbin_db`

<table>
<tr><th><code>smartbin_readings</code> — ข้อมูลเซนเซอร์ทุกรอบ</th><th><code>smartbin_thresholds</code> — เกณฑ์ล่าสุดของแต่ละถัง</th></tr>
<tr valign="top"><td>

| Field | Type |
| :--- | :--- |
| `_id` | ObjectId |
| `bin_id` | String |
| `distance` | Double (cm) |
| `mq_value` | Int (0–1023) |
| `hc_full` | Boolean |
| `mq_danger` | Boolean |
| `snoozed` | Boolean |
| `permanent_mute` | Boolean |
| `received_at` | Date |

Index: `{bin_id: 1, received_at: -1}`

</td><td>

| Field | Type |
| :--- | :--- |
| `_id` | ObjectId |
| `bin_id` | String |
| `mq_danger` | Number |
| `full_distance` | Number |
| `updated_at` | Date |

Index: `bin_id` (unique)

</td></tr>
</table>

### 2.8 แก้ปัญหาที่พบบ่อย (Troubleshooting)

<details>
<summary><b>บอร์ดต่อ WiFi ไม่ได้</b></summary>

- ESP8266 รองรับเฉพาะ **2.4 GHz** (ไม่รองรับ 5 GHz)
- เช็ก `WIFI_SSID` / `WIFI_PASSWORD` ใน `esp8266/secrets.h`

</details>

<details>
<summary><b>ต่อ WiFi ได้ แต่ขึ้น <code>MQTT Connect Failed, rc=-2</code></b></summary>

- `rc=-2` = ต่อไปที่ IP ของ broker ไม่ได้
- `MQTT_BROKER` ใน `config.h` ต้องเป็น IP จริงของเครื่อง (เช่น `192.168.x.x`) ห้ามใช้ `localhost` หรือ `mqtt`
- เช็กว่า Windows Firewall ไม่ได้บล็อกพอร์ต `1883`

</details>

<details>
<summary><b>ขึ้น <code>rc=4</code> หรือ <code>rc=5</code> (login ไม่ผ่าน)</b></summary>

- `MQTT_USER` / `MQTT_PASS` ใน `secrets.h` ต้องตรงกับ `MQTT_USERNAME` / `MQTT_PASSWORD` ใน `.env`
- ถ้าแก้ `.env` แล้ว ให้สั่ง `docker compose up -d` ใหม่ เพื่อสร้างไฟล์ password ใหม่

</details>

<details>
<summary><b>Dashboard ขึ้น "ออฟไลน์" ตลอด</b></summary>

```bash
docker logs -f smart_bin-collector-1
```
ถ้าเจอ `[VALIDATION] ข้อมูลไม่ผ่านการตรวจสอบ` ให้ดูว่าฟิลด์ไหนอยู่นอกช่วงที่กำหนด

</details>

<details>
<summary><b>กดปิดเสียงบนเว็บแล้ว บอร์ดไม่เงียบ</b></summary>

- เช็กว่า upload [esp8266.ino](esp8266/esp8266.ino) เวอร์ชันล่าสุดลงบอร์ดแล้ว
- เปิด Serial Monitor (115200 baud) ดูว่าบอร์ดได้รับข้อความจาก `smartbin/smartbin01/command` หรือไม่

</details>

---

## 🧪 ผลการทดสอบ

| Test | Requirement | ทดสอบอะไร | ผล |
| :---: | :---: | :--- | :---: |
| T01 | FR-01 | HC-SR04 อ่านระยะได้ถูกต้อง | ✅ |
| T02 | FR-02 | MQ-136 เปลี่ยนค่าตามความเข้มข้นก๊าซ | ✅ |
| T03 | FR-05 | LED เปลี่ยนสีตามเกณฑ์ | ✅ |
| T04 | FR-07 | Buzzer ดังเมื่อเต็มหรือมีกลิ่น | ✅ |
| T05 | FR-08 | MQTT Broker ได้รับ JSON ครบทุกรอบ | ✅ |
| T06 | FR-09 | บันทึกลง MongoDB สำเร็จ | ✅ |
| T07 | FR-10 | Dashboard แสดงข้อมูลล่าสุดแบบ Real-time | ✅ |
| T08 | FR-12 | บอร์ดรับเกณฑ์ใหม่และอัปเดตทันที | ✅ |
| T09 | FR-15 | Snooze แล้วเสียงหยุด 5 นาที ไฟแดงยังเตือน | ✅ |
| T10 | FR-17 | คำนวณและแสดง ETA ได้ถูกต้อง | ✅ |

รายงานฉบับเต็ม → [test/test_report.md](test/test_report.md)

<details>
<summary><b>Use Case Diagram</b></summary>
<p align="center"><img src="docs/images/use-case.jpg" alt="Use Case Diagram" width="600"></p>
</details>
