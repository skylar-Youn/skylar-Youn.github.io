# 12-Cell Charger & 5S BMS Wiring + 18650 Thermal Runaway Safety Checklist
# 12셀 충전기 & 5S BMS 배선 + 18650 열폭주 안전 체크리스트

> **Interactive Web Calculator & Live SVG Schematic**:
> - English: https://skylar-youn.github.io/drill-lab/?lang=en
> - 한국어: https://skylar-youn.github.io/drill-lab/?lang=ko

---

## English Reference

### 1. Golden Rules Before Spot-Welding Any Pack
1. **Cell Matching**: All cells MUST be identical model/batch, within **±0.02 V** open-circuit voltage and **±2 mΩ** internal resistance (IR).
2. **Parallel First, Series Second**: Weld parallel groups (e.g. `2P`) first, then connect series busbars (`B- -> B1 -> B2 -> B3 -> B4 -> B+`).
3. **Balance Wiring Sequence**: Solder `B-`, `B1..Bn`, `B+` to the pack with the BMS connector **UNPLUGGED**. Verify voltages sequentially with a multimeter (`B- to B1 = 3.7V`, `B- to B2 = 7.4V`, ...) BEFORE plugging into the BMS.

### 2. Why Back-to-Back MOSFETs (`CHG-FET` + `DSG-FET`) Are Required
- Every N-channel MOSFET contains an intrinsic **body diode** that conducts in one direction even when the gate is OFF.
- Placing two N-MOSFETs in **back-to-back series** lets the BMS independently block **discharge** (low-voltage / short-circuit cutoff) OR **charge** (over-voltage / over-temp cutoff).

### 3. 18650 Thermal Runaway Prevention (Why 80°C Is the Point of No Return)
- **< 0°C Charging**: Never fast-charge below 0°C — lithium metal dendrites plate onto the graphite anode and puncture the 20 µm polymer separator.
- **> 80°C SEI Breakdown**: Always mount the BMS **NTC thermistor** directly on the center cell wall (never floating in air).
- **Never Bypass Weak Cells**: Never bypass a tripped thermal fuse or dead cell in a 5S/6S pack — 1 weak cell drops below 2.5V under load while healthy cells overcharge above 4.25V.

---

## 한국어 참고 가이드

### 1. 배터리팩 스폿 용접 전 3대 절대 규칙
1. **셀 매칭 필수**: 동일 제조사·동일 배치 셀만 사용하며, 무부하 전압 편차 **±0.02 V 이내**, 내부저항(IR) 편차 **±2 mΩ 이내**로 맞춥니다.
2. **병렬 먼저, 직렬 나중**: `2P/3P` 병렬 그룹을 먼저 묶은 뒤 직렬 버스바(`B- -> B1 -> B2 -> B3 -> B4 -> B+`)를 연결합니다.
3. **밸런스 탭 배선 순서**: BMS 커넥터를 **분리한 상태**에서 `B-`, `B1..Bn`, `B+` 배선을 납땜한 뒤, 멀티미터로 순차 전압(`3.7V -> 7.4V -> 11.1V...`)을 검증한 다음 커넥터를 체결합니다.

### 2. 왜 백투백(Back-to-Back) 듀얼 N-MOSFET(`CHG-FET` + `DSG-FET`)이 필수인가
- 모든 N-채널 MOSFET 내부에는 게이트가 꺼져 있어도 역방향으로 도통하는 **기생 바디 다이오드**가 존재합니다.
- 두 MOSFET을 서로 마주 보게 직렬 배치해야 **방전 차단(과방전·단락)** 과 **충전 차단(과충전·과온)** 을 각각 완벽히 독립 제어할 수 있습니다.

### 3. 18650 열폭주 예방 (왜 80°C가 임계점인가)
- **영하(0°C 이하) 충전 금지**: 흑연 음극 표면에 금속 리튬 덴드라이트가 석출되어 20µm 분리막을 뚫고 내부 단락을 일으킵니다.
- **NTC 온도센서 밀착**: BMS 온도센서(NTC)는 반드시 팩 중앙 셀 외벽에 밀착 부착해야 80°C SEI 피막 붕괴 전에 차단됩니다.
- **불량 셀 우회 금지**: 5S/6S 팩에서 1개 셀만 수명이 다해도 방전 시 과방전·충전 시 나머지 셀 과충전으로 이어지므로 전체 그룹 점검이 필수입니다.
