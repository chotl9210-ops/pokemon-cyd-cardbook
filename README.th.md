# Pokemon CYD สมุดการ์ด

สมุดภาพสะสมการ์ดที่สะดวกสำหรับผู้เล่นโปเกมอน: ตรวจดูว่ามีการ์ดอะไรและยังขาดอะไรได้ทันทีบนจอตั้งโต๊ะขนาดเล็ก

เฟิร์มแวร์สำหรับ ESP32 CYD (Cheap Yellow Display) โดยเฉพาะ ใช้บันทึกคอลเลกชันการ์ดโปเกมอน แสดงเฉพาะหมายเลข ไม่มีฟังก์ชันถ่ายภาพ

[English](README.md) | [繁體中文](README.zh-TW.md) | [日本語](README.ja.md) | [한국어](README.ko.md) | ภาษาไทย

![หน้าจอ](docs/screen.png)
![การ์ดที่ยังไม่มี](docs/screen-miss.png)
![ร่าง](docs/screen-form.png)

## ฟีเจอร์
- โปเกมอน 1,025 ตัว + ร่าง 356 แบบ (ร่างภูมิภาคและอื่น ๆ ไม่รวมเมก้าอีโวลูชันและไดแมกซ์)
- หน้าละ 9 ตัว มีแคชภาพ โหลดใหม่เฉพาะเมื่อเปลี่ยนหน้า
- ปุ่ม MISS: แสดงเฉพาะการ์ดที่ยังไม่มี
- ปุ่ม FORM: แสดงเฉพาะร่าง 356 แบบ
- ปุ่ม GEN: ข้ามไปตัวแรกของรุ่นถัดไป
- หน้ารายละเอียด: เพิ่ม/ลดจำนวน NORMAL / SHINY และสลับร่าง
- บันทึกคอลเลกชันใน SD การ์ดที่ `/poke/collection.bin`

## ฮาร์ดแวร์
- ESP32 CYD, ST7789 240x320, ทัช XPT2046, SD การ์ด
- `platformio.ini` มีการตั้งค่าขาจอแสดงผล
- ขา SD: CS5 CLK18 MISO19 MOSI23 ขาทัช: CS33 CLK25 MISO39 MOSI32

## การสร้าง
เปิดโฟลเดอร์นี้ด้วย PlatformIO แล้ว Upload Serial monitor 115200

## ภาพใน SD การ์ด (ไม่ได้รวมใน repo นี้)
ภาพโปเกมอนเป็นลิขสิทธิ์ของ Nintendo / Creatures Inc. / GAME FREAK inc. จึงไม่แจกจ่ายที่นี่แม้ฟรี

ทำ SD การ์ดเอง:
1. ดาวน์โหลดภาพพิกเซลจาก PokeAPI sprites บน GitHub (`sprites/pokemon/{id}.png`, 96x96)
2. ย่อเป็น 48x48 แปลงเป็น RGB565 little-endian `.bin` พิกเซลโปร่งใสใช้สีม่วงแดง `0xF81F` ไฟล์ละ 4,608 bytes
3. วางใน SD การ์ด `/poke/0001.bin` … `/poke/1025.bin` ร่างใช้ `/poke/NNNNfK.bin` (ดู `src/forms.h`)
4. ไฟล์บันทึก `/poke/collection.bin` จะถูกสร้างอัตโนมัติ

โปรเจกต์นี้เป็นผลงานแฟนเมดไม่เป็นทางการ ไม่เกี่ยวข้องกับ Nintendo, Creatures Inc., GAME FREAK inc. หรือ The Pokemon Company
