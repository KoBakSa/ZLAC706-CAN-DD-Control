#include "can_bus.h"

CanBus canBus;

void CanBus::init() {
  // === CAN B: ESP32-S3 TWAI (native) ===
  twai_general_config_t g = TWAI_GENERAL_CONFIG_DEFAULT(
    (gpio_num_t)CAN_TX_PIN, (gpio_num_t)CAN_RX_PIN, TWAI_MODE_NORMAL);
  twai_timing_config_t t = TWAI_TIMING_CONFIG_500KBITS();
  twai_filter_config_t f = TWAI_FILTER_CONFIG_ACCEPT_ALL();
  twai_driver_install(&g, &t, &f);
  twai_start();
  uint32_t alerts = TWAI_ALERT_TX_IDLE | TWAI_ALERT_TX_SUCCESS |
                    TWAI_ALERT_TX_FAILED | TWAI_ALERT_ERR_PASS |
                    TWAI_ALERT_BUS_ERROR | TWAI_ALERT_RX_DATA;
  twai_reconfigure_alerts(alerts, NULL);
  Serial.println("[CAN B] TWAI init OK");

  // === CAN A: MCP2515 (SPI) ===
  pinMode(MCP2515_RST_PIN, OUTPUT);
  digitalWrite(MCP2515_RST_PIN, HIGH); delay(100);
  digitalWrite(MCP2515_RST_PIN, LOW);  delay(100);
  digitalWrite(MCP2515_RST_PIN, HIGH); delay(100);

  SPI.begin(MCP2515_SCLK_PIN, MCP2515_MISO_PIN, MCP2515_MOSI_PIN, MCP2515_CS_PIN);
  _canA = new MCP2515(MCP2515_CS_PIN, 10000000, &SPI);
  _canA->reset();
  _canA->setBitrate(CAN_500KBPS);
  _canA->setNormalMode();
  Serial.println("[CAN A] MCP2515 init OK");
}

bool CanBus::sendA(uint16_t id, uint8_t *data, uint8_t len) {
  if (!_canA) return false;
  _canA_tx.can_id = id;
  _canA_tx.can_dlc = len;
  memcpy(_canA_tx.data, data, len);
  return (_canA->sendMessage(&_canA_tx) == MCP2515::ERROR_OK);
}

bool CanBus::sendB(uint16_t id, uint8_t *data, uint8_t len) {
  twai_message_t msg;
  msg.identifier = id;
  msg.extd = 0;
  msg.rtr = 0;
  msg.data_length_code = len;
  memcpy(msg.data, data, len);
  return (twai_transmit(&msg, pdMS_TO_TICKS(100)) == ESP_OK);
}

bool CanBus::send(CanChannel ch, uint16_t id, uint8_t *data, uint8_t len) {
  if (ch == CAN_CH_A) return sendA(id, data, len);
  return sendB(id, data, len);
}

void CanBus::sendBoth(uint16_t id, uint8_t *data, uint8_t len) {
  sendA(id, data, len);
  sendB(id, data, len);
}

void CanBus::receiveA() {
  if (!_canA || !_rxCallback) return;
  uint8_t irq = _canA->getInterrupts();
  if (irq & MCP2515::CANINTF_RX0IF) {
    if (_canA->readMessage(MCP2515::RXB0, &_canA_rx) == MCP2515::ERROR_OK) {
      _rxCallback(_canA_rx.can_id, _canA_rx.data, _canA_rx.can_dlc, CAN_CH_A);
    }
  }
  if (irq & MCP2515::CANINTF_RX1IF) {
    if (_canA->readMessage(MCP2515::RXB1, &_canA_rx) == MCP2515::ERROR_OK) {
      _rxCallback(_canA_rx.can_id, _canA_rx.data, _canA_rx.can_dlc, CAN_CH_A);
    }
  }
}

void CanBus::receiveB() {
  if (!_rxCallback) return;

  uint32_t alerts;
  twai_read_alerts(&alerts, pdMS_TO_TICKS(10));

  twai_status_info_t status;
  twai_get_status_info(&status);
  if (status.state == TWAI_STATE_BUS_OFF) twai_initiate_recovery();
  else if (status.state == TWAI_STATE_STOPPED) twai_start();

  if (alerts & TWAI_ALERT_RX_DATA) {
    twai_message_t rx;
    while (twai_receive(&rx, pdMS_TO_TICKS(10)) == ESP_OK) {
      // 루프백 필터: 자신이 보낸 프레임 무시
      if (rx.data[1] == FC_READ || rx.data[1] == FC_WRITE) continue;
      _rxCallback(rx.identifier, rx.data, rx.data_length_code, CAN_CH_B);
    }
  }
}

void CanBus::receive() {
  receiveA();
  receiveB();
}

bool CanBus::isBusOff() {
  twai_status_info_t status;
  twai_get_status_info(&status);
  return (status.state == TWAI_STATE_BUS_OFF);
}
