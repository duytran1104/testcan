#include "mcp2515.h"

// Lấy biến hspi1 đã được khởi tạo sẵn từ file main.c do CubeMX sinh ra
extern SPI_HandleTypeDef hspi1;

// Hàm kéo chân CS xuống thấp (Ra lệnh cho chip chuẩn bị nhận tín hiệu)
void MCP2515_CS_Low(void) {
    HAL_GPIO_WritePin(MCP2515_CS_PORT, MCP2515_CS_PIN, GPIO_PIN_RESET);
}

// Hàm kéo chân CS lên cao (Kết thúc ra lệnh)
void MCP2515_CS_High(void) {
    HAL_GPIO_WritePin(MCP2515_CS_PORT, MCP2515_CS_PIN, GPIO_PIN_SET);
}

// Hàm gửi 1 byte qua SPI
void SPI_Tx(uint8_t data) {
    HAL_SPI_Transmit(&hspi1, &data, 1, 10);
}

// Hàm reset MCP2515 (Cực kỳ quan trọng để dọn sạch lỗi cũ)
void MCP2515_Reset(void) {
    MCP2515_CS_Low();
    SPI_Tx(0xC0); // Lệnh Reset nội bộ của MCP2515
    MCP2515_CS_High();
    HAL_Delay(10); // Đợi chip khởi động lại
}

// Hàm ghi giá trị vào thanh ghi
void MCP2515_WriteRegister(uint8_t address, uint8_t value) {
    MCP2515_CS_Low();
    SPI_Tx(0x02); // Lệnh Write
    SPI_Tx(address); // Địa chỉ thanh ghi
    SPI_Tx(value);   // Giá trị cần ghi
    MCP2515_CS_High();
}

// Hàm thiết lập tốc độ (Đã được tính toán phần cứng cho 500kbps với thạch anh 8MHz)
uint8_t MCP2515_SetBitrate(uint8_t canSpeed, uint8_t clock) {
    MCP2515_WriteRegister(0x2A, 0x00); // CNF1
    MCP2515_WriteRegister(0x29, 0x90); // CNF2
    MCP2515_WriteRegister(0x28, 0x02); // CNF3
    return MCP2515_OK;
}

// Chuyển module sang chế độ Normal để có thể bắn tín hiệu lên xe
uint8_t MCP2515_SetNormalMode(void) {
    MCP2515_WriteRegister(0x0F, 0x00); // Ghi 0x00 vào thanh ghi CANCTRL
    return MCP2515_OK;
}

// Hàm đóng gói và bắn dữ liệu CAN (Tối ưu cho gói tin ID tiêu chuẩn 11-bit)
uint8_t MCP2515_SendMessage(struct can_frame *frame) {
    MCP2515_CS_Low();
    SPI_Tx(0x40); // Lệnh Load TX Buffer 0

    // Đẩy mã ID của đồng hồ vào thanh ghi
    SPI_Tx((frame->can_id >> 3) & 0xFF); // TXB0SIDH
    SPI_Tx((frame->can_id << 5) & 0xE0); // TXB0SIDL
    SPI_Tx(0x00); // Không dùng Extended ID
    SPI_Tx(0x00);

    // Gửi độ dài gói tin (DLC)
    SPI_Tx(frame->can_dlc);

    // Gửi mảng dữ liệu
    for(int i = 0; i < frame->can_dlc; i++) {
        SPI_Tx(frame->data[i]);
    }
    MCP2515_CS_High();

    // Ra lệnh bắn gói tin (Request To Send - RTS)
    MCP2515_CS_Low();
    SPI_Tx(0x81); // Bắn Buffer 0 đi
    MCP2515_CS_High();

    return MCP2515_OK;
}
