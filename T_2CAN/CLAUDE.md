# LILYGO T_2CAN 프로젝트 - Claude 참조 문서

## 프로젝트 개요

이 프로젝트는 LILYGO T_2CAN (ESP32-S3 기반 CAN 통신 개발 보드)을 사용한 개발 프로젝트입니다.

## 공식 참조 자료

### LILYGO T-2Can 공식 GitHub 저장소
- **URL**: https://github.com/Xinyuan-LilyGO/T-2Can
- **설명**: LILYGO T-2CAN 보드의 공식 하드웨어 스키마틱, 예제 코드, 기술 문서 제공
- **주요 내용**:
  - 하드웨어 회로도 및 PCB 설계
  - ESP32-S3 기반 CAN 통신 예제
  - 핀맵 및 하드웨어 사양
  - TWAI (Two-Wire Automotive Interface) 드라이버 정보

## 하드웨어 사양 (T-2Can)

### MCU
- **칩셋**: ESP32-S3-WROOM-1
- **코어**: Xtensa dual-core 32-bit LX7
- **클럭**: 최대 240 MHz
- **SRAM**: 512 KB
- **Flash**: 8 MB (기본)
- **PSRAM**: 8 MB (옵션)

### CAN 인터페이스
- **컨트롤러**: ESP32-S3 내장 TWAI (CAN 2.0)
- **트랜시버**: SN65HVD230 (3.3V)
- **CAN TX Pin**: GPIO 0
- **CAN RX Pin**: GPIO 1
- **지원 속도**: 최대 1 Mbps
- **표준**: ISO 11898-1 (CAN 2.0A/2.0B)

### 기타 인터페이스
- **USB**: USB-C (USB-JTAG-SERIAL)
- **디스플레이**: IPS LCD 1.8" (128x160) - ST7735S
- **SD 카드**: microSD 슬롯
- **배터리**: JST 커넥터 (리튬 배터리 충전 회로 내장)
- **버튼**: BOOT, RESET

## 개발 환경

### PlatformIO 설정
- **Platform**: espressif32
- **Board**: esp32-s3-devkitc-1 (커스텀 설정)
- **Framework**: Arduino
- **Upload Speed**: 921600 baud
- **Monitor Speed**: 115200 baud

### 주요 라이브러리
- **CAN**: sandeepmistry/CAN@^0.3.1
- **Display**: TFT_eSPI (ST7735S 드라이버)
- **JSON**: ArduinoJson@^6.21.3

## CAN 통신 구성

### 기본 CAN 설정
```cpp
#define CAN_TX_PIN 0
#define CAN_RX_PIN 1
#define CAN_SPEED 500E3  // 500 kbps (일반적)
```

### 지원 CAN 속도
- 25 kbps
- 50 kbps
- 100 kbps
- 125 kbps
- 250 kbps
- 500 kbps (기본)
- 800 kbps
- 1000 kbps (1 Mbps)

## 프로젝트 구조

```
T_2CAN/
├── .vscode/              # VSCode 설정
│   ├── extensions.json   # 추천 extension
│   └── settings.json     # 편집기 설정
├── src/                  # 소스 코드
│   └── main.cpp         # 메인 애플리케이션
├── include/             # 공용 헤더 파일
├── lib/                 # 로컬 라이브러리
├── test/                # 유닛 테스트
├── platformio.ini       # PlatformIO 프로젝트 설정
├── CLAUDE.md           # 이 파일 (AI 참조 문서)
├── README.md           # 프로젝트 설명서
└── .gitignore          # Git 제외 파일
```

## 참고 문서

1. **공식 GitHub**: https://github.com/Xinyuan-LilyGO/T-2Can
2. **ESP32-S3 데이터시트**: https://www.espressif.com/sites/default/files/documentation/esp32-s3_datasheet_en.pdf
3. **TWAI 드라이버 API**: https://docs.espressif.com/projects/esp-idf/en/latest/esp32s3/api-reference/peripherals/twai.html
4. **Arduino CAN 라이브러리**: https://github.com/sandeepmistry/arduino-CAN
5. **PlatformIO ESP32 문서**: https://docs.platformio.org/en/latest/platforms/espressif32.html

## 개발 가이드라인

### 코딩 스타일
- **들여쓰기**: 2 spaces
- **네이밍**: camelCase (변수/함수), UPPER_CASE (상수)
- **주석**: 한글 또는 영어, 명확하고 간결하게

### CAN 메시지 처리
- CAN ID는 16진수(0x)로 표기
- DLC (Data Length Code)는 0-8 바이트
- 표준 프레임(11-bit ID) 또는 확장 프레임(29-bit ID) 지원

### 디버깅
- 시리얼 모니터 활용 (115200 baud)
- ESP32 Exception Decoder 사용
- LOG 레벨: CORE_DEBUG_LEVEL=4 (상세)

## 유용한 PlatformIO 명령어

```bash
# 프로젝트 빌드
pio run

# 업로드 (플래시)
pio run --target upload

# 시리얼 모니터
pio device monitor

# 빌드 정리
pio run --target clean

# 라이브러리 업데이트
pio lib update

# 의존성 설치
pio lib install
```

## 문제 해결

### CAN 통신 문제
1. **종단 저항 확인**: CAN 버스 양 끝에 120Ω 저항 필요
2. **GND 연결**: CAN 장치들의 GND 공통 연결
3. **속도 일치**: 모든 CAN 노드가 같은 속도 사용
4. **케이블 길이**: 고속(500kbps 이상)에서는 짧게 유지

### 업로드 문제
1. **BOOT 버튼**: 업로드 시작 시 BOOT 버튼 누르고 있기
2. **드라이버**: CH340 또는 CP2102 USB 드라이버 설치
3. **포트 권한**: Windows에서 장치 관리자 확인

## 추가 기능 예제

### LCD 디스플레이 사용
공식 GitHub 저장소의 예제 참조:
https://github.com/Xinyuan-LilyGO/T-2Can/tree/main/examples

### SD 카드 로깅
CAN 메시지를 SD 카드에 로그로 저장하는 기능 구현 가능

### 배터리 관리
내장 배터리 충전 회로를 활용한 모바일 CAN 스니퍼 구현 가능

---

**마지막 업데이트**: 2026-02-12
