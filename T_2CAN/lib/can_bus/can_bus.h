#pragma once

#include <Arduino.h>
#include "amr_config.h"
#include "mcp2515.h"
#include "driver/twai.h"
#include <SPI.h>

// CAN 채널 식별
enum CanChannel { CAN_CH_A = 0, CAN_CH_B = 1 };

// CAN 수신 콜백 타입
typedef void (*CanRxCallback)(uint16_t id, uint8_t *data, uint8_t len, CanChannel ch);

class CanBus {
public:
  void init();

  // 전송
  bool sendA(uint16_t id, uint8_t *data, uint8_t len = 8);
  bool sendB(uint16_t id, uint8_t *data, uint8_t len = 8);
  bool send(CanChannel ch, uint16_t id, uint8_t *data, uint8_t len = 8);
  void sendBoth(uint16_t id, uint8_t *data, uint8_t len = 8);

  // 수신 (poll 방식, loop에서 호출)
  void receiveA();
  void receiveB();
  void receive();  // A + B 모두

  // 콜백 등록
  void setRxCallback(CanRxCallback cb) { _rxCallback = cb; }

  // CAN B 상태
  bool isBusOff();

private:
  MCP2515 *_canA = nullptr;
  struct can_frame _canA_rx;
  struct can_frame _canA_tx;
  CanRxCallback _rxCallback = nullptr;
};

// 전역 인스턴스
extern CanBus canBus;
