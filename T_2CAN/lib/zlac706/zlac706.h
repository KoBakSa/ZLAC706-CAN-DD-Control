#pragma once

#include <Arduino.h>
#include "amr_config.h"
#include "can_bus.h"

// ZLAC706 모터 상태 데이터
struct MotorStatus {
  // 하트비트 데이터 (자동 수신)
  int32_t  hb_position;     // Reg 0x20: 엔코더 위치
  int16_t  hb_current;      // Reg 0x21: 전류 (mA)
  int16_t  hb_speed_raw;    // Reg 0x21: 속도 (raw)
  uint32_t hb_last_time;    // 마지막 하트비트 수신 시각

  // 레지스터 읽기 데이터
  int16_t  voltage;         // 전압 (V)
  int16_t  current;         // 전류 (mA)
  uint8_t  alarm;           // 알람 상태
  int16_t  speed_raw;       // 속도 (raw)
  int32_t  position_fb;     // 위치 피드백 (엔코더)
  int32_t  position_given;  // 위치 지령값

  // 연결 상태
  bool     found;           // 스캔에서 발견됨
  CanChannel channel;       // 연결된 CAN 채널
};

class ZLAC706 {
public:
  ZLAC706(uint16_t canId);

  // 초기화
  void setChannel(CanChannel ch) { _channel = ch; }
  void setFound(bool f) { _status.found = f; _status.channel = _channel; }
  bool isFound() const { return _status.found; }
  uint16_t getId() const { return _canId; }
  CanChannel getChannel() const { return _channel; }

  // 명령 전송
  bool writeReg(uint8_t regAddr, int32_t value);
  bool readReg(uint8_t regAddr);

  // 모터 제어
  void enable();
  void disable();
  void brake();
  void setSpeedMode();
  void setPositionMode();
  void setAccDec(uint8_t acc_100ms, uint8_t dec_100ms);
  void setSpeedRPM(int rpm);
  void setPosition(int32_t position);

  // 상태 읽기 요청
  void requestSpeed();
  void requestPosition();
  void requestVoltage();
  void requestCurrent();
  void requestAlarm();

  // 수신 데이터 파싱 (콜백에서 호출)
  void parseResponse(uint8_t *data, uint8_t len);

  // 상태 접근
  const MotorStatus& status() const { return _status; }
  float getRPM() const;
  float getSpeedMPS() const;  // m/s (바퀴 둘레 기준)
  bool isHeartbeatAlive(uint32_t timeoutMs = MOTOR_HB_TIMEOUT) const;
  bool hasAlarm() const;

  // 스캔용 (양쪽 CAN에 전송)
  static void scanRead(uint16_t id);

private:
  uint16_t _canId;
  CanChannel _channel;
  MotorStatus _status;

  bool _send(uint8_t *data, uint8_t len = 8);
};
