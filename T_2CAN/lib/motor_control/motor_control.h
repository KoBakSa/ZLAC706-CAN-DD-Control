#pragma once

#include <Arduino.h>
#include "amr_config.h"
#include "zlac706.h"

class MotorControl {
public:
  MotorControl();

  // 초기화 및 스캔
  void startScan();
  void scanTick();  // loop에서 반복 호출
  bool isScanComplete() const { return _scanComplete; }
  int motorsFound() const;

  // CAN 수신 처리 (콜백에서 호출)
  void onCanRx(uint16_t id, uint8_t *data, uint8_t len, CanChannel ch);

  // 모터 제어
  void enableAll();
  void disableAll();
  void brakeAll();
  void setSpeedModeAll();
  void setPositionModeAll();
  void setAccDecAll(uint8_t acc_100ms, uint8_t dec_100ms);

  // 속도 설정 (RPM)
  void setSpeedRPM(int leftRPM, int rightRPM);
  void stopAll();  // 속도 0

  // 상태 읽기 요청
  void requestAllStatus();  // 전압/전류/알람
  void requestAllSpeed();
  void requestAllPosition();

  // 모터 접근
  ZLAC706& left()  { return _left; }
  ZLAC706& right() { return _right; }
  const ZLAC706& left() const  { return _left; }
  const ZLAC706& right() const { return _right; }

  // 하트비트 상태
  bool allHeartbeatsAlive() const;
  bool anyAlarm() const;

  // 비상 정지 (Safety Manager에서 직접 호출)
  void emergencyBrake();

  // 상태
  SystemState getState() const { return _state; }
  void setState(SystemState s) { _state = s; }

private:
  ZLAC706 _left;
  ZLAC706 _right;

  // 스캔 상태
  bool _scanning;
  bool _scanComplete;
  int  _scanId;
  unsigned long _lastScanTime;

  SystemState _state;

  void _onDeviceFound(uint16_t id, CanChannel ch);
  void _initMotors();
};

// 전역 인스턴스
extern MotorControl motorCtrl;
