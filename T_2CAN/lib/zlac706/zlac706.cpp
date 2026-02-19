#include "zlac706.h"

ZLAC706::ZLAC706(uint16_t canId)
  : _canId(canId), _channel(CAN_CH_B) {
  memset(&_status, 0, sizeof(_status));
}

bool ZLAC706::_send(uint8_t *data, uint8_t len) {
  if (!_status.found) return false;
  return canBus.send(_channel, _canId, data, len);
}

bool ZLAC706::writeReg(uint8_t regAddr, int32_t value) {
  uint8_t data[8] = {
    0x00, FC_WRITE, 0x00, regAddr,
    (uint8_t)((value >> 24) & 0xFF),
    (uint8_t)((value >> 16) & 0xFF),
    (uint8_t)((value >> 8) & 0xFF),
    (uint8_t)(value & 0xFF)
  };
  return _send(data);
}

bool ZLAC706::readReg(uint8_t regAddr) {
  uint8_t data[8] = {0x00, FC_READ, 0x00, regAddr, 0x00, 0x00, 0x00, 0x00};
  return _send(data);
}

void ZLAC706::enable() {
  writeReg(REG_CONTROL, MOTOR_ENABLE);
}

void ZLAC706::disable() {
  writeReg(REG_CONTROL, MOTOR_DISABLE);
}

void ZLAC706::brake() {
  writeReg(REG_BRAKE, BRAKE_ENGAGE);
}

void ZLAC706::setSpeedMode() {
  writeReg(REG_MODE, MODE_SPEED);
}

void ZLAC706::setPositionMode() {
  writeReg(REG_MODE, MODE_POSITION);
}

void ZLAC706::setAccDec(uint8_t acc_100ms, uint8_t dec_100ms) {
  int32_t val = (acc_100ms << 8) | dec_100ms;
  writeReg(REG_ACC_DEC_S, val);
}

void ZLAC706::setSpeedRPM(int rpm) {
  if (rpm > MAX_MOTOR_RPM) rpm = MAX_MOTOR_RPM;
  if (rpm < -MAX_MOTOR_RPM) rpm = -MAX_MOTOR_RPM;
  int32_t val = (int32_t)((float)rpm / (float)ZLAC706_MAX_RPM * (float)ENCODER_CPR);
  writeReg(REG_SPEED, val);
}

void ZLAC706::setPosition(int32_t position) {
  writeReg(REG_POSITION, position);
}

void ZLAC706::requestSpeed()    { readReg(REG_RD_SPEED); }
void ZLAC706::requestPosition() { readReg(REG_RD_POS_FB); }
void ZLAC706::requestVoltage()  { readReg(REG_RD_VOLTAGE); }
void ZLAC706::requestCurrent()  { readReg(REG_RD_CURRENT); }
void ZLAC706::requestAlarm()    { readReg(REG_RD_ALARM); }

void ZLAC706::parseResponse(uint8_t *data, uint8_t len) {
  uint8_t fc = data[1];
  uint8_t reg = data[3];

  if (fc == FC_HEARTBEAT) {
    _status.hb_last_time = millis();
    if (reg == HB_REG_POSITION) {
      _status.hb_position = ((int32_t)data[4] << 24) | ((int32_t)data[5] << 16) |
                            ((int32_t)data[6] << 8) | data[7];
    } else if (reg == HB_REG_CUR_SPD) {
      _status.hb_current = (int16_t)((data[4] << 8) | data[5]);
      _status.hb_speed_raw = (int16_t)((data[6] << 8) | data[7]);
    }
    return;
  }

  if (fc == FC_RESP_OK) {
    int16_t d16 = (int16_t)((data[6] << 8) | data[7]);
    int32_t d32 = ((int32_t)data[4] << 24) | ((int32_t)data[5] << 16) |
                  ((int32_t)data[6] << 8) | data[7];

    switch (reg) {
      case REG_RD_VOLTAGE:   _status.voltage = d16; break;
      case REG_RD_CURRENT:   _status.current = d16; break;
      case REG_RD_ALARM:     _status.alarm = data[7]; break;
      case REG_RD_SPEED:     _status.speed_raw = d16; break;
      case REG_RD_POS_FB:    _status.position_fb = d32; break;
      case REG_RD_POS_GIVEN: _status.position_given = d32; break;
    }
  }
}

float ZLAC706::getRPM() const {
  return (float)_status.hb_speed_raw / (float)ENCODER_CPR * (float)ZLAC706_MAX_RPM;
}

float ZLAC706::getSpeedMPS() const {
  float rpm = getRPM();
  return rpm / 60.0f * 2.0f * 3.14159265f * WHEEL_RADIUS;
}

bool ZLAC706::isHeartbeatAlive(uint32_t timeoutMs) const {
  if (_status.hb_last_time == 0) return false;
  return (millis() - _status.hb_last_time) < timeoutMs;
}

bool ZLAC706::hasAlarm() const {
  return (_status.alarm > 0x01);  // 0x00=정지, 0x01=시동, 나머지=알람
}

void ZLAC706::scanRead(uint16_t id) {
  uint8_t data[8] = {0x00, FC_READ, 0x00, REG_RD_ALARM, 0x00, 0x00, 0x00, 0x00};
  canBus.sendBoth(id, data);
}
