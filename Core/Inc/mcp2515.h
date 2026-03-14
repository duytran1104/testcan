#ifndef __MCP2515_H
#define __MCP2515_H

#include "main.h"
#include <stdint.h>

// ==========================================================
// CẤU HÌNH CHÂN CHIP SELECT (CS)
// Bắt buộc phải khớp với chân PA4 đã cấu hình trên CubeMX
// ==========================================================
#define MCP2515_CS_PORT GPIOA
#define MCP2515_CS_PIN  GPIO_PIN_4

// ==========================================================
// CÁC HẰNG SỐ CƠ BẢN
// ==========================================================
#define MCP2515_OK    0
#define MCP2515_FAIL  1
#define CAN_500KBPS   1
#define MCP_8MHZ      1

// ==========================================================
// CẤU TRÚC GÓI TIN CAN CHUẨN (Khung dữ liệu)
// ==========================================================
struct can_frame {
    uint32_t can_id;    // Mã ID của thiết bị (VD: 0x3B3 cho Ford Ranger)
    uint8_t  can_dlc;   // Chiều dài dữ liệu (VD: 8 byte)
    uint8_t  data[8];   // Mảng chứa 8 byte dữ liệu
};

// ==========================================================
// KHAI BÁO CÁC HÀM GIAO TIẾP
// ==========================================================
void MCP2515_Reset(void);
uint8_t MCP2515_SetBitrate(uint8_t canSpeed, uint8_t clock);
uint8_t MCP2515_SetNormalMode(void);
uint8_t MCP2515_SendMessage(struct can_frame *frame);

#endif /* __MCP2515_H */
