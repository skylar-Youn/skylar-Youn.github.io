# ⚡ Drill & Motor Engineering Lab (전동드릴 & 전동기 공학 랩)

Free, open-source, zero-backend interactive calculators and firmware references built alongside our 3D hardware teardown videos.

- **🌐 Launch Interactive Web Lab (English)**: https://skylar-youn.github.io/drill-lab/?lang=en
- **🌐 무료 공학 계산기 웹 앱 (한국어)**: https://skylar-youn.github.io/drill-lab/?lang=ko

---

## ▶ Watch the 3D Hardware Teardown Videos

### English Channel — [@dreamtspace210](https://www.youtube.com/@dreamtspace210)
- **12-Cell Drill Charger 3D Circuit Breakdown**: https://youtu.be/JK9ivfYfvro
- **Why an EMP Kills a Monitor With Zero Wires (3D Breakdown)**: https://youtu.be/pMLVpNE7Glo

### 한국어 채널 — [@espace.channel2666](https://www.youtube.com/@espace.channel2666)
- **12셀 전동드릴 충전기 3D 회로 완전 해부**: https://youtu.be/_ycwrhidsVc
- **EMP가 선 없이 모니터를 파괴하는 3D 원리**: https://youtu.be/YZRvtV5CkrA

---

## 📦 Included Free Open-Source Tools & Files

| File | Description |
|---|---|
| [`index.html`](./index.html) | Standalone bilingual web app: **18650 Battery Pack & BMS Designer** (dynamic SVG balance-tap schematic), **Brushed vs BLDC Motor Torque & Planetary Gear Calculator**, and **MOSFET Switching/Conduction Thermal Loss Calculator**. |
| [`drill_pwm_trigger.ino`](./drill_pwm_trigger.ino) | Clean 20 kHz Timer1 MOSFET PWM drill speed controller for Arduino/ESP32 with ADC trigger deadzone, soft-start ramp, and shunt over-current cutoff (OCP). |
| [`12cell_charger_and_5s_bms_notes.md`](./12cell_charger_and_5s_bms_notes.md) | Bilingual (EN + KO) 12-Cell Charger & 5S BMS wiring sequence + 18650 thermal runaway prevention checklist. |

## License
MIT License — 100% free & open access for everyone (no login, no paywall). Always verify cell ratings and wear eye protection when working with high-drain Li-ion packs.
