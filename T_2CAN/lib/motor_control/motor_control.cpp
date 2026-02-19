#include "motor_control.h"

MotorControl motorCtrl;

MotorControl::MotorControl()
  : _left(LEFT_MOTOR_ID), _right(RIGHT_MOTOR_ID),
    _scanning(false), _scanComplete(false), _scanId(0),
    _lastScanTime(0), _state(STATE_INIT) {
}

void MotorControl::startScan() {
  _scanning = true;
  _scanComplete = false;
  _scanId = 0;
  _lastScanTime = 0;
  _left.setFound(false);
  _right.setFound(false);
  _state = STATE_SCANNING;
  Serial.println(">> CAN ID scan start (0~109)...");
}

void MotorControl::scanTick() {
  if (!_scanning) return;

  if (millis() - _lastScanTime > 100) {
    _lastScanTime = millis();
    if (_scanId <= CAN_SCAN_MAX_ID) {
      ZLAC706::scanRead(_scanId);
      _scanId++;
    } else {
      // 스캔 완료
      int found = motorsFound();
      if (found >= 2) {
        _scanning = false;
        _scanComplete = true;
        _initMotors();
      } else if (found == 1) {
        // 1개만 발견 - 재스캔
        Serial.printf(">> 모터 %d개 발견. 2개 필요. 3초 후 재스캔...\n", found);
        delay(3000);
        _scanId = 0;
      } else {
        Serial.println(">> 스캔 완료. 응답 없음. 5초 후 재스캔...");
        delay(5000);
        _scanId = 0;
      }
    }
  }
}

int MotorControl::motorsFound() const {
  int count = 0;
  if (_left.isFound()) count++;
  if (_right.isFound()) count++;
  return count;
}

void MotorControl::onCanRx(uint16_t id, uint8_t *data, uint8_t len, CanChannel ch) {
  if (_scanning) {
    _onDeviceFound(id, ch);
    return;
  }

  // 응답을 해당 모터로 라우팅
  if (id == (uint16_t)LEFT_MOTOR_ID && _left.isFound()) {
    _left.parseResponse(data, len);
  } else if (id == (uint16_t)RIGHT_MOTOR_ID && _right.isFound()) {
    _right.parseResponse(data, len);
  }
}

void MotorControl::_onDeviceFound(uint16_t id, CanChannel ch) {
  if (id == (uint16_t)LEFT_MOTOR_ID && !_left.isFound()) {
    _left.setChannel(ch);
    _left.setFound(true);
    Serial.printf(">>> LEFT motor found! ID=%d on CAN %c <<<\n", id, ch == CAN_CH_A ? 'A' : 'B');
  } else if (id == (uint16_t)RIGHT_MOTOR_ID && !_right.isFound()) {
    _right.setChannel(ch);
    _right.setFound(true);
    Serial.printf(">>> RIGHT motor found! ID=%d on CAN %c <<<\n", id, ch == CAN_CH_A ? 'A' : 'B');
  }
}

void MotorControl::_initMotors() {
  Serial.println("\n>> 양쪽 모터 발견! 속도 모드 초기화...");
  _state = STATE_READY;

  delay(100);
  _left.setSpeedMode();
  _right.setSpeedMode();
  delay(100);
  _left.setAccDec(10, 10);   // 가속 1초, 감속 1초
  _right.setAccDec(10, 10);
  delay(100);

  Serial.println("==========================================");
  Serial.println("  명령어 안내:");
  Serial.println("  s100    -> 정방향 100 RPM (양쪽)");
  Serial.println("  s-100   -> 역방향 100 RPM");
  Serial.println("  s0      -> 속도 0");
  Serial.println("  sl100   -> 좌측만 100 RPM");
  Serial.println("  sr100   -> 우측만 100 RPM");
  Serial.println("  start   -> 모터 Enable");
  Serial.println("  stop    -> 모터 Disable (릴리즈)");
  Serial.println("  brake   -> 비상 정지 (축 잠금)");
  Serial.println("  pos     -> 엔코더 위치 읽기");
  Serial.println("  status  -> 전체 상태");
  Serial.println("  scan    -> CAN ID 재스캔");
  Serial.println("==========================================\n");
}

void MotorControl::enableAll() {
  _left.enable();
  delay(10);
  _right.enable();
  _state = STATE_ENABLED;
  Serial.println(">> 모터 Enable (양쪽)");
}

void MotorControl::disableAll() {
  _left.disable();
  delay(10);
  _right.disable();
  _state = STATE_READY;
  Serial.println(">> 모터 Disable (양쪽)");
}

void MotorControl::brakeAll() {
  _left.brake();
  delay(10);
  _right.brake();
  Serial.println(">> 비상 정지 (양쪽 축 잠금)");
}

void MotorControl::setSpeedModeAll() {
  _left.setSpeedMode();
  delay(10);
  _right.setSpeedMode();
}

void MotorControl::setPositionModeAll() {
  _left.setPositionMode();
  delay(10);
  _right.setPositionMode();
}

void MotorControl::setAccDecAll(uint8_t acc_100ms, uint8_t dec_100ms) {
  _left.setAccDec(acc_100ms, dec_100ms);
  delay(10);
  _right.setAccDec(acc_100ms, dec_100ms);
}

void MotorControl::setSpeedRPM(int leftRPM, int rightRPM) {
  _left.setSpeedRPM(leftRPM);
  delay(10);
  _right.setSpeedRPM(rightRPM);
  if (_state == STATE_ENABLED || _state == STATE_RUNNING) {
    _state = STATE_RUNNING;
  }
}

void MotorControl::stopAll() {
  setSpeedRPM(0, 0);
}

void MotorControl::requestAllStatus() {
  _left.requestVoltage();  delay(20);
  _left.requestCurrent();  delay(20);
  _left.requestAlarm();    delay(20);
  _right.requestVoltage(); delay(20);
  _right.requestCurrent(); delay(20);
  _right.requestAlarm();
}

void MotorControl::requestAllSpeed() {
  _left.requestSpeed();  delay(20);
  _right.requestSpeed();
}

void MotorControl::requestAllPosition() {
  _left.requestPosition();  delay(20);
  _right.requestPosition();
}

bool MotorControl::allHeartbeatsAlive() const {
  return _left.isHeartbeatAlive() && _right.isHeartbeatAlive();
}

bool MotorControl::anyAlarm() const {
  return _left.hasAlarm() || _right.hasAlarm();
}

void MotorControl::emergencyBrake() {
  // Safety bypass: 직접 CAN 프레임 전송
  uint8_t data[8] = {
    0x00, FC_WRITE, 0x00, REG_BRAKE,
    0x00, 0x00, 0x00, BRAKE_ENGAGE
  };
  canBus.send(_left.getChannel(), LEFT_MOTOR_ID, data);
  canBus.send(_right.getChannel(), RIGHT_MOTOR_ID, data);
  _state = STATE_ESTOP;
  Serial.println(">> EMERGENCY BRAKE!");
}
