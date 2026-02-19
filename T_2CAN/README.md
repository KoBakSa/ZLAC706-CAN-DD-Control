# LILYGO T_2CAN 프로젝트

LILYGO T_2CAN (ESP32-S3) 개발 프로젝트

## 하드웨어 사양

- **MCU**: ESP32-S3
- **CAN Controller**: TWAI (Two-Wire Automotive Interface)
- **CAN TX Pin**: GPIO 0
- **CAN RX Pin**: GPIO 1
- **기본 CAN Speed**: 500 kbps

## 개발 환경 설정

### 1. 필수 소프트웨어 설치

1. **Visual Studio Code** 설치
   - [https://code.visualstudio.com/](https://code.visualstudio.com/)

2. **PlatformIO IDE Extension** 설치
   - VSCode에서 Extensions (Ctrl+Shift+X) 열기
   - "PlatformIO IDE" 검색 및 설치
   - VSCode 재시작

### 2. 프로젝트 빌드 및 업로드

```bash
# PlatformIO CLI 사용 (터미널에서)
# 빌드
pio run

# 업로드
pio run --target upload

# 시리얼 모니터
pio device monitor

# 빌드 + 업로드 + 모니터 (한번에)
pio run --target upload && pio device monitor
```

또는 VSCode에서:
- **빌드**: Ctrl+Alt+B (또는 하단 체크 아이콘)
- **업로드**: Ctrl+Alt+U (또는 하단 화살표 아이콘)
- **시리얼 모니터**: 하단 플러그 아이콘

### 3. 시리얼 모니터 사용

- **속도**: 115200 baud
- **포트**: 자동 감지 (Windows: COM*)

## CAN 통신 테스트

### CAN 메시지 수신

보드는 자동으로 CAN 버스에서 메시지를 수신하여 시리얼 모니터에 출력합니다.

### CAN 메시지 송신

[main.cpp](src/main.cpp)의 주석 처리된 부분을 활성화하세요:

```cpp
// CAN 메시지 전송 예제
CAN.beginPacket(0x123);  // CAN ID: 0x123
CAN.write(0x01);
CAN.write(0x02);
CAN.write(0x03);
CAN.endPacket();
```

## 프로젝트 구조

```
T_2CAN/
├── .vscode/              # VSCode 설정
│   ├── extensions.json   # 추천 extension
│   └── settings.json     # 편집기 설정
├── src/                  # 소스 코드
│   └── main.cpp         # 메인 프로그램
├── include/             # 헤더 파일
├── lib/                 # 로컬 라이브러리
├── test/                # 테스트 코드
├── platformio.ini       # PlatformIO 설정
└── README.md           # 이 파일
```

## 문제 해결

### CAN 초기화 실패

1. **CAN 트랜시버 연결 확인**
   - CAN_H, CAN_L 케이블 확인
   - 120Ω 종단 저항 확인

2. **CAN 속도 확인**
   - 네트워크의 다른 장치와 동일한 속도 사용
   - [platformio.ini](platformio.ini)에서 수정 가능

3. **핀 설정 확인**
   - TX: GPIO 0
   - RX: GPIO 1

### 업로드 실패

1. **USB 케이블 확인**
   - 데이터 전송 지원 케이블 사용

2. **드라이버 설치**
   - CH340/CP2102 USB 드라이버 설치

3. **포트 확인**
   - 장치 관리자에서 COM 포트 확인
   - [platformio.ini](platformio.ini)에서 `upload_port` 설정

## 참고 자료

- [PlatformIO 문서](https://docs.platformio.org/)
- [ESP32 Arduino Core](https://github.com/espressif/arduino-esp32)
- [Arduino CAN 라이브러리](https://github.com/sandeepmistry/arduino-CAN)
- [LILYGO GitHub](https://github.com/Xinyuan-LilyGO)

## 라이선스

MIT License
