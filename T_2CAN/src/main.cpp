/**
 * LILYGO T_2CAN - AMR Motor Controller (Phase 1)
 *
 * 2륜 차동 구동 AMR - 듀얼 ZLAC706 모터 제어
 * CAN A (MCP2515) + CAN B (TWAI) 동시 스캔 -> 자동 감지
 *
 * 시리얼 명령어:
 *   s100    -> 정방향 100 RPM (양쪽)
 *   s-100   -> 역방향 100 RPM
 *   s0      -> 속도 0
 *   sl100   -> 좌측만 100 RPM
 *   sr100   -> 우측만 100 RPM
 *   start   -> 모터 Enable
 *   stop    -> 모터 Disable (릴리즈)
 *   brake   -> 비상 정지 (축 잠금)
 *   pos     -> 엔코더 위치 읽기
 *   status  -> 전체 상태 (전압/전류/속도/위치)
 *   scan    -> CAN ID 재스캔
 */

#include <Arduino.h>
#include "amr_config.h"
#include "can_bus.h"
#include "motor_control.h"

// ===== 전역 상태 =====
bool motorEnabled = false;
unsigned long lastStatusTime = 0;

// ===== CAN 수신 콜백 =====
void onCanRx(uint16_t id, uint8_t *data, uint8_t len, CanChannel ch) {
  motorCtrl.onCanRx(id, data, len, ch);
}

// ===== 시리얼 명령 처리 =====
void processCommand(String cmd) {
  cmd.trim();
  if (cmd.length() == 0) return;

  if (!motorCtrl.isScanComplete()) {
    Serial.println(">> 스캔 중... 명령 대기");
    return;
  }

  if (cmd == "start") {
    motorCtrl.enableAll();
    motorEnabled = true;
  } else if (cmd == "stop") {
    motorCtrl.disableAll();
    motorEnabled = false;
  } else if (cmd == "brake") {
    motorCtrl.brakeAll();
    motorEnabled = false;
  } else if (cmd == "pos") {
    Serial.println(">> 엔코더 위치 읽기...");
    motorCtrl.requestAllPosition();
    delay(100);
    Serial.printf("  L(HB): pos=%d\n", motorCtrl.left().status().hb_position);
    Serial.printf("  R(HB): pos=%d\n", motorCtrl.right().status().hb_position);
  } else if (cmd == "status") {
    Serial.println(">> 전체 상태 읽기...");
    motorCtrl.requestAllStatus();
    delay(200);
    motorCtrl.requestAllSpeed();
    delay(100);
    motorCtrl.requestAllPosition();
    delay(100);
    // 하트비트 기반 즉시 표시
    const auto& ls = motorCtrl.left().status();
    const auto& rs = motorCtrl.right().status();
    float lrpm = motorCtrl.left().getRPM();
    float rrpm = motorCtrl.right().getRPM();
    Serial.printf("  LEFT : pos=%d  spd=%.1fRPM  cur=%dmA  hb=%s\n",
                  ls.hb_position, lrpm, ls.hb_current,
                  motorCtrl.left().isHeartbeatAlive() ? "OK" : "LOST");
    Serial.printf("  RIGHT: pos=%d  spd=%.1fRPM  cur=%dmA  hb=%s\n",
                  rs.hb_position, rrpm, rs.hb_current,
                  motorCtrl.right().isHeartbeatAlive() ? "OK" : "LOST");
  } else if (cmd == "scan") {
    Serial.println(">> 재스캔 시작...");
    motorEnabled = false;
    motorCtrl.startScan();
  } else if (cmd.startsWith("sl")) {
    // 좌측만 속도 설정
    int rpm = cmd.substring(2).toInt();
    if (!motorEnabled) { motorCtrl.enableAll(); motorEnabled = true; delay(100); }
    motorCtrl.left().setSpeedRPM(rpm);
    Serial.printf(">> 좌측: %d RPM\n", rpm);
  } else if (cmd.startsWith("sr")) {
    // 우측만 속도 설정
    int rpm = cmd.substring(2).toInt();
    if (!motorEnabled) { motorCtrl.enableAll(); motorEnabled = true; delay(100); }
    motorCtrl.right().setSpeedRPM(rpm);
    Serial.printf(">> 우측: %d RPM\n", rpm);
  } else if (cmd.startsWith("s")) {
    // 양쪽 동일 속도
    int rpm = cmd.substring(1).toInt();
    if (rpm > MAX_MOTOR_RPM) rpm = MAX_MOTOR_RPM;
    if (rpm < -MAX_MOTOR_RPM) rpm = -MAX_MOTOR_RPM;
    if (!motorEnabled) {
      Serial.println(">> 모터 자동 Enable");
      motorCtrl.enableAll();
      motorEnabled = true;
      delay(100);
    }
    motorCtrl.setSpeedRPM(rpm, rpm);
    Serial.printf(">> 양쪽 속도: %d RPM\n", rpm);
  } else {
    Serial.println(">> 알 수 없는 명령어");
  }
}

// ===== Setup =====
void setup() {
  Serial.begin(115200);
  delay(1000);

  Serial.println("==========================================");
  Serial.println("  AMR Motor Controller v1.0 (Phase 1)");
  Serial.println("  2WD Differential Drive");
  Serial.println("  Left(ID2) + Right(ID1) @ 500kbps");
  Serial.println("==========================================\n");

  // CAN 초기화
  canBus.init();
  canBus.setRxCallback(onCanRx);

  // 모터 스캔 시작
  motorCtrl.startScan();
}

// ===== Loop =====
void loop() {
  // CAN 수신 처리
  canBus.receive();

  // 시리얼 명령
  if (Serial.available()) {
    String cmd = Serial.readStringUntil('\n');
    processCommand(cmd);
  }

  // 스캔 모드
  if (!motorCtrl.isScanComplete()) {
    motorCtrl.scanTick();
    return;
  }

  // 주기적 상태 표시 (2초마다)
  if (millis() - lastStatusTime > 2000) {
    lastStatusTime = millis();

    // 하트비트 요약
    float lrpm = motorCtrl.left().getRPM();
    float rrpm = motorCtrl.right().getRPM();
    Serial.printf("[HB] L: pos=%d %.1fRPM %dmA | R: pos=%d %.1fRPM %dmA\n",
                  motorCtrl.left().status().hb_position, lrpm,
                  motorCtrl.left().status().hb_current,
                  motorCtrl.right().status().hb_position, rrpm,
                  motorCtrl.right().status().hb_current);

    // 엔코더 위치 요청
    motorCtrl.requestAllPosition();
    delay(50);
    motorCtrl.requestAllSpeed();
  }
}
