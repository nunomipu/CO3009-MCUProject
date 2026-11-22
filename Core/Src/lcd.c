#include "lcd.h"
#include <stdio.h>
#include <string.h>

#ifdef HAL_I2C_MODULE_ENABLED
extern I2C_HandleTypeDef hi2c1;
#endif

static uint8_t is_pcf8574 = 0;
static uint8_t active_addr = LCD_I2C_ADDR_GROVE;
uint8_t detected_i2c_addr = 0;

static void lcd_send_cmd(uint8_t cmd) {
#ifdef HAL_I2C_MODULE_ENABLED
    if (!is_pcf8574) {
        uint8_t buf[2] = {0x80, cmd};
        HAL_I2C_Master_Transmit(&hi2c1, active_addr, buf, 2, 10);
    } else {
        uint8_t u = (cmd & 0xF0);
        uint8_t l = ((cmd << 4) & 0xF0);
        uint8_t buf[4] = {u | 0x0C, u | 0x08, l | 0x0C, l | 0x08};
        HAL_I2C_Master_Transmit(&hi2c1, active_addr, buf, 4, 10);
    }
    if (cmd == 0x01 || cmd == 0x02) {
        HAL_Delay(2);
    }
#else
    (void)cmd;
#endif
}

static void lcd_send_data(uint8_t data) {
#ifdef HAL_I2C_MODULE_ENABLED
    if (!is_pcf8574) {
        uint8_t buf[2] = {0x40, data};
        HAL_I2C_Master_Transmit(&hi2c1, active_addr, buf, 2, 10);
    } else {
        uint8_t u = (data & 0xF0);
        uint8_t l = ((data << 4) & 0xF0);
        uint8_t buf[4] = {u | 0x0D, u | 0x09, l | 0x0D, l | 0x09};
        HAL_I2C_Master_Transmit(&hi2c1, active_addr, buf, 4, 10);
    }
#else
    (void)data;
#endif
}

void lcd_init(void) {
#ifdef HAL_I2C_MODULE_ENABLED
    HAL_Delay(50);

    // Xử lý lỗi kẹt cờ BUSY trên I2C1 của STM32F103 nếu có
    if (__HAL_I2C_GET_FLAG(&hi2c1, I2C_FLAG_BUSY)) {
        SET_BIT(hi2c1.Instance->CR1, I2C_CR1_SWRST);
        CLEAR_BIT(hi2c1.Instance->CR1, I2C_CR1_SWRST);
        HAL_I2C_Init(&hi2c1);
    }

    // Tự động quét tìm địa chỉ I2C thật của LCD (tránh địa chỉ 0x38 của DHT20)
    detected_i2c_addr = 0;
    for (uint8_t addr = 1; addr < 128; addr++) {
        if (addr == 0x38) continue;
        if (HAL_I2C_IsDeviceReady(&hi2c1, (uint16_t)(addr << 1), 2, 10) == HAL_OK) {
            detected_i2c_addr = addr;
            break;
        }
    }

    if (detected_i2c_addr == 0x3E) {
        is_pcf8574 = 0;
        active_addr = (0x3E << 1);
        lcd_send_cmd(0x38);
        HAL_Delay(5);
        lcd_send_cmd(0x38);
        HAL_Delay(1);
        lcd_send_cmd(0x0C);
        lcd_send_cmd(0x01);
        lcd_send_cmd(0x06);
    } else {
        is_pcf8574 = 1;
        if (detected_i2c_addr != 0) {
            active_addr = (uint8_t)(detected_i2c_addr << 1);
        } else {
            active_addr = LCD_I2C_ADDR_PCF8574;
        }

        HAL_Delay(50);
        lcd_send_cmd(0x33);
        HAL_Delay(5);
        lcd_send_cmd(0x32);
        HAL_Delay(5);
        lcd_send_cmd(0x28);
        HAL_Delay(1);
        lcd_send_cmd(0x0C);
        HAL_Delay(1);
        lcd_send_cmd(0x06);
        HAL_Delay(1);
        lcd_send_cmd(0x01);
    }
#endif
}

void lcd_clear(void) {
    lcd_send_cmd(0x01);
}

void lcd_set_cursor(uint8_t row, uint8_t col) {
    uint8_t addr = (row == 0) ? (0x80 + col) : (0xC0 + col);
    lcd_send_cmd(addr);
}

void lcd_print_string(const char *str) {
    while (*str) {
        lcd_send_data((uint8_t)(*str++));
    }
}

void lcd_print_num(int num) {
    char buf[12];
    snprintf(buf, sizeof(buf), "%d", num);
    lcd_print_string(buf);
}

void lcd_update_screen(void) {
    char line1[17];
    char line2[17];

    if (show_dht_screen) {
        if (dht20_ok) {
            int t_x10 = (int)(env_temperature * 10.0f);
            int h_x10 = (int)(env_humidity * 10.0f);
            if (t_x10 < 0) t_x10 = 0;
            if (h_x10 < 0) h_x10 = 0;
            snprintf(line1, sizeof(line1), "TEMP: %2d.%d C    ", t_x10 / 10, t_x10 % 10);
            snprintf(line2, sizeof(line2), "HUMI: %2d.%d %%    ", h_x10 / 10, h_x10 % 10);
        } else {
            snprintf(line1, sizeof(line1), "DHT20 SENSOR    ");
            snprintf(line2, sizeof(line2), "NOT CONNECTED!  ");
        }
    } else {
        switch (status) {
            case AUTO_RED1_GREEN2:
                snprintf(line1, sizeof(line1), "AUTO R1:RED  %02ds", countdown_road1);
                snprintf(line2, sizeof(line2), "     R2:GRN  %02ds", countdown_road2);
                break;
            case AUTO_RED1_AMBER2:
                snprintf(line1, sizeof(line1), "AUTO R1:RED  %02ds", countdown_road1);
                snprintf(line2, sizeof(line2), "     R2:AMB  %02ds", countdown_road2);
                break;
            case AUTO_GREEN1_RED2:
                snprintf(line1, sizeof(line1), "AUTO R1:GRN  %02ds", countdown_road1);
                snprintf(line2, sizeof(line2), "     R2:RED  %02ds", countdown_road2);
                break;
            case AUTO_AMBER1_RED2:
                snprintf(line1, sizeof(line1), "AUTO R1:AMB  %02ds", countdown_road1);
                snprintf(line2, sizeof(line2), "     R2:RED  %02ds", countdown_road2);
                break;

            case MAN_RED1_GREEN2:
                snprintf(line1, sizeof(line1), "MAN  R1:RED     ");
                snprintf(line2, sizeof(line2), "     R2:GRN     ");
                break;
            case MAN_RED1_AMBER2:
                snprintf(line1, sizeof(line1), "MAN  R1:RED     ");
                snprintf(line2, sizeof(line2), "     R2:AMB     ");
                break;
            case MAN_GREEN1_RED2:
                snprintf(line1, sizeof(line1), "MAN  R1:GRN     ");
                snprintf(line2, sizeof(line2), "     R2:RED     ");
                break;
            case MAN_AMBER1_RED2:
                snprintf(line1, sizeof(line1), "MAN  R1:AMB     ");
                snprintf(line2, sizeof(line2), "     R2:RED     ");
                break;

            case TUNE_RED:
            case TUNE_GREEN:
            case TUNE_AMBER: {
                if (tune_saved) {
                    const char *short_lbl = (status == TUNE_RED)   ? "RED:" :
                                            (status == TUNE_GREEN) ? "GRN:" : "AMB:";
                    snprintf(line1, sizeof(line1), "TUNE %s  %02d OK", short_lbl, temp_time);
                } else {
                    const char *label = (status == TUNE_RED)   ? "RED:  " :
                                        (status == TUNE_GREEN) ? "GREEN:" : "AMBER:";
                    snprintf(line1, sizeof(line1), "TUNE %s %02ds ", label, temp_time);
                }
                if (tune_error) {
                    snprintf(line2, sizeof(line2), "ERR: R != G + A ");
                } else {
                    snprintf(line2, sizeof(line2), "R:%02d  G:%02d  A:%02d", time_red, time_green, time_amber);
                }
                break;
            }

            default:
                snprintf(line1, sizeof(line1), "TRAFFIC LIGHT   ");
                snprintf(line2, sizeof(line2), "SYSTEM INIT...  ");
                break;
        }
    }

    lcd_set_cursor(0, 0);
    lcd_print_string(line1);
    lcd_set_cursor(1, 0);
    lcd_print_string(line2);

    static char prev_line1[17] = "";
    static char prev_line2[17] = "";
    if (strcmp(line1, prev_line1) != 0 || strcmp(line2, prev_line2) != 0) {
        strncpy(prev_line1, line1, sizeof(prev_line1));
        strncpy(prev_line2, line2, sizeof(prev_line2));
        printf("\r[%s]  |  [%s]\n", line1, line2);
    }
}

