#include "dht20.h"

#ifdef HAL_I2C_MODULE_ENABLED
extern I2C_HandleTypeDef hi2c1;
#endif

static uint8_t dht_phase = 0;

void dht20_init(void) {
    dht_phase = 0;
}

// thực hiện theo 2 pha không chặn (Non-blocking):
// pha 0: Gửi lệnh Trigger đo (0xAC, 0x33, 0x00)
// pha 1: Ở chu kỳ gọi tiếp theo (>80ms sau), đọc 7 byte kết quả và tính toán
void dht20_read_task(void) {
#ifdef HAL_I2C_MODULE_ENABLED
    if (dht_phase == 0) {
        uint8_t cmd[3] = {0xAC, 0x33, 0x00};
        if (HAL_I2C_Master_Transmit(&hi2c1, DHT20_I2C_ADDR, cmd, 3, 20) == HAL_OK) {
            dht_phase = 1;
        } else {
            dht20_ok = 0;
        }
    } else {
        uint8_t data[7] = {0};
        if (HAL_I2C_Master_Receive(&hi2c1, DHT20_I2C_ADDR, data, 7, 20) == HAL_OK) {
            // Bit 7 của byte trạng thái (data[0]) == 0 nghĩa là đã đo xong
            if ((data[0] & 0x80) == 0x00) {
                uint32_t raw_hum = ((uint32_t)data[1] << 12) |
                                   ((uint32_t)data[2] << 4)  |
                                   ((uint32_t)(data[3] >> 4));
                uint32_t raw_tmp = (((uint32_t)(data[3] & 0x0F)) << 16) |
                                   ((uint32_t)data[4] << 8) |
                                   ((uint32_t)data[5]);

                env_humidity    = ((float)raw_hum * 100.0f) / 1048576.0f;
                env_temperature = ((float)raw_tmp * 200.0f) / 1048576.0f - 50.0f;
                dht20_ok = 1;
            }
        } else {
            dht20_ok = 0;
        }
        dht_phase = 0;
    }
#endif
}

