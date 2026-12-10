# BMS-FW

배터리 온도를 재고, 너무 뜨겁거나 차가워지면 LED와 부저로 바로 알려 주는 ESP32 펌웨어입니다.
배터리 과열을 미리 확인하고 예방하는 것을 목표로 만들었습니다.

- 기간: 2025.12 ~ 2026.02
- 인원: 팀 3명
- 담당(손서원): 하드웨어 회로 설계(KiCad)와 펌웨어

## 동작

1. NTC 서미스터 전압을 ADC1 채널 3에서 20번 읽어 평균을 냅니다.
2. 분압 저항(10kΩ)으로 NTC 저항값을 구하고, Beta 공식(B = 3950)으로 섭씨 온도를 계산합니다.
3. 시프트 레지스터로 3자리 7세그먼트에 온도를 표시합니다.
4. 60°C 이상이거나 -5°C 이하이면 LED와 부저를 켭니다. 측정은 1초마다 반복합니다.

## 구조

| 폴더 | 하는 일 |
| --- | --- |
| `main` | Wi-Fi 연결 후 측정 루프 시작 |
| `components/NTC_client` | ADC 평균, 저항·온도 계산, 경고 판단 |
| `components/display_client` | 7세그먼트 표시 (시프트 레지스터 출력) |
| `components/LED_client` | 경고 LED (GPIO 5) |
| `components/BUZZER_client` | 경고 부저 (GPIO 2) |
| `components/wifi_client` | Wi-Fi 연결 |
| `components/websocket_client` | 서버로 상태를 보내기 위한 웹소켓 클라이언트 (서버 주소를 정하지 않아 아직 `main`에서 호출하지 않음) |

## 빌드

ESP-IDF 환경에서 빌드합니다.

```bash
idf.py set-target esp32
idf.py build flash monitor
```

Wi-Fi 이름과 비밀번호는 `components/wifi_client/wifi_client.c`의 `WIFI_SSID`, `WIFI_PASSWORD`에 직접 넣어 주세요.
