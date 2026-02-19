#pragma once

// ===== Robot Geometry =====
#define WHEEL_SEPARATION  0.40f   // 좌우 바퀴 간격 (m) - 실측 후 수정!
#define WHEEL_RADIUS      0.16f   // 바퀴 반경 (m) - ZLTECH ~12.6인치 휠
#define ENCODER_CPR       8192    // ZLAC706 엔코더 카운트/회전
#define ZLAC706_MAX_RPM   3000    // ZLAC706 최대 RPM (프로토콜 기준)

// Encoder → meter 변환: 1 count = (2*PI*R) / CPR
#define METERS_PER_COUNT  (2.0f * 3.14159265f * WHEEL_RADIUS / (float)ENCODER_CPR)

// ===== CAN Pin Definitions =====
// CAN B: ESP32-S3 TWAI (native)
#define CAN_TX_PIN        7
#define CAN_RX_PIN        6

// CAN A: MCP2515 (SPI)
#define MCP2515_CS_PIN    10
#define MCP2515_SCLK_PIN  12
#define MCP2515_MOSI_PIN  11
#define MCP2515_MISO_PIN  13
#define MCP2515_RST_PIN   9

// ===== Motor CAN IDs =====
#define LEFT_MOTOR_ID     2
#define RIGHT_MOTOR_ID    1
#define CAN_SCAN_MAX_ID   109

// ===== ZLAC706 Protocol =====
#define FC_WRITE          0xDA
#define FC_READ           0xDC
#define FC_RESP_OK        0xDB
#define FC_RESP_ERR       0xFF
#define FC_HEARTBEAT      0xFE

// Register Addresses - Control
#define REG_CONTROL       0x10  // Enable/Disable (0x1F/0x0F)
#define REG_SPEED         0x11  // 목표 속도
#define REG_ACC_DEC_P     0x12  // 위치모드 가감속
#define REG_ACC_DEC_S     0x13  // 속도모드 가감속
#define REG_TRAP_SPEED    0x14  // 위치모드 최대속도
#define REG_POSITION      0x16  // 목표 위치 (32-bit)
#define REG_POS_CTRL      0x17  // 위치모드 제어 (0x4F=절대, 0x5F=상대)
#define REG_MODE          0x19  // 동작 모드 (0x2F=속도, 0x3F=위치)
#define REG_BRAKE         0x30  // 비상 정지 (0x1F)

// Register Addresses - Read
#define REG_RD_VOLTAGE    0xE1
#define REG_RD_CURRENT    0xE2
#define REG_RD_ALARM      0xE3
#define REG_RD_SPEED      0xE4
#define REG_RD_POS_GIVEN  0xE6  // 위치 지령값 (32-bit)
#define REG_RD_POS_FB     0xE8  // 위치 피드백 (32-bit, 엔코더)

// Heartbeat Sub-registers
#define HB_REG_POSITION   0x20  // 위치 피드백
#define HB_REG_CUR_SPD    0x21  // 전류 + 속도

// Control Values
#define MOTOR_ENABLE      0x1F
#define MOTOR_DISABLE     0x0F
#define MODE_SPEED        0x2F
#define MODE_POSITION     0x3F
#define BRAKE_ENGAGE      0x1F

// ===== Safety Timeouts (ms) =====
#define CMD_VEL_WARN_MS   300
#define CMD_VEL_SOFT_MS   500
#define CMD_VEL_HARD_MS   1000
#define MOTOR_HB_TIMEOUT  500
#define AGENT_PING_MS     2000

// ===== Speed Limits =====
#define MAX_LINEAR_VEL    1.0f    // m/s
#define MAX_ANGULAR_VEL   2.0f    // rad/s
#define MAX_MOTOR_RPM     1000

// ===== Control Loop Rates =====
#define MOTOR_CTRL_HZ     50
#define ODOM_PUBLISH_HZ   20
#define SAFETY_CHECK_HZ   50
#define DIAG_PUBLISH_HZ   2
#define MOTOR_CTRL_MS     (1000 / MOTOR_CTRL_HZ)
#define ODOM_PUBLISH_MS   (1000 / ODOM_PUBLISH_HZ)
#define SAFETY_CHECK_MS   (1000 / SAFETY_CHECK_HZ)
#define DIAG_PUBLISH_MS   (1000 / DIAG_PUBLISH_HZ)

// ===== System States =====
enum SystemState {
  STATE_INIT = 0,
  STATE_SCANNING,
  STATE_READY,
  STATE_ENABLED,
  STATE_RUNNING,
  STATE_ERROR,
  STATE_ESTOP
};

// ===== Safety Levels =====
enum SafetyLevel {
  SAFETY_NORMAL = 0,
  SAFETY_WARNING,
  SAFETY_SOFT_STOP,
  SAFETY_HARD_STOP,
  SAFETY_EMERGENCY
};
