# Two-Road Traffic Light System (CO3009)

Firmware for a two-road intersection traffic light controller running on the **XNUCLEO-F103RB** board (`STM32F103RBTx`), built for the Microprocessors – Microcontrollers (CO3009) course project at HCMUT.

The whole system runs on a cooperative **O(1) delta-queue scheduler** driven by a 10 ms `TIM2` interrupt, with hardware-independent finite state machines (no `HAL_*` calls inside `fsm_*.c`).

## Features

- **O(1) Cooperative Scheduler (`scheduler.c`)**: Static array sorted by relative delay (`SCH_MAX_TASKS = 20`). `SCH_Update()` runs in O(1) inside the 10 ms `TIM2` ISR, one-shot tasks (`Period == 0`) are automatically removed after running once, and the CPU sleeps via `__WFI()` when idle.
- **Automatic Mode**: Cycles through 4 mutually-exclusive phases (`RED1-GREEN2`, `RED1-AMBER2`, `GREEN1-RED2`, `AMBER1-RED2`) with 1-second LCD countdowns. Default timings: Red = 5 s, Green = 3 s, Amber = 2 s.
- **Manual Mode**: Freezes the current phase from Automatic mode and lets the user step through the 4 phases manually with a push button.
- **Timing Adjustment Mode**: Adjusts Red (`2–99 s`), Green (`1–98 s`), and Amber (`1–98 s`) durations while blinking the selected color at 2 Hz on both roads. Enforces `time_red == time_green + time_amber` before returning to Automatic mode.
- **DHT20 & I2C LCD**: Reads temperature and humidity over I2C1 using a 2-phase non-blocking task (no `HAL_Delay` in the loop, 2 s refresh) and displays status on a 16x2 I2C LCD (auto-detects Grove `0x3E` or PCF8574 `0x27`, with I2C1 `BUSY`-flag recovery).
- **UART Console Mirror**: Mirrors LCD changes over `USART2` (`115200 bps`, 8N1) for quick debugging via ST-LINK Virtual COM Port, alongside a 500 ms heartbeat LED on `PA5`.

## Hardware Setup

Board: **XNUCLEO-F103RB** (`STM32F103RB`, 8 MHz HSI) with GROVE expansion shield.

| Peripheral | Arduino Header | STM32 Pin | Mode | Label |
|---|---|---|---|---|
| Traffic light 1 | D3, D4 | PB3, PB5 | Output Push-Pull | `TL1_A`, `TL1_B` |
| Traffic light 2 | D5, D6 | PB4, PB10 | Output Push-Pull | `TL2_A`, `TL2_B` |
| Buttons 1, 2 | D7, D8 | PA8, PA9 | Input (active-low) | `BTN_1`, `BTN_2` |
| Buttons 3, 4 | D9, D10 | PC7, PB6 | Input (active-low) | `BTN_3`, `BTN_4` |
| DHT20 & LCD | I2C slot | PB8 (SCL), PB9 (SDA) | I2C1 AF_OD (Remap) | `0x38` (DHT20), `0x3E`/`0x27` (LCD) |
| Heartbeat LED | — | PA5 | Output Push-Pull | `LD2` |
| Serial Debug | — | PA2 (TX), PA3 (RX) | USART2 (115200 8N1) | — |
| SWD Debug | — | PA13, PA14 | Serial Wire | — |

2-signal traffic light encoding: `(0, 0) = Off`, `(0, 1) = Amber`, `(1, 0) = Green`, `(1, 1) = Red`.

## Folder Structure

```text
CO3009-MCUProject/
├── Core/
│   ├── Inc/
│   │   ├── global.h            # Shared system states, durations, sensor readings
│   │   ├── scheduler.h         # O(1) cooperative scheduler API
│   │   ├── software_timer.h    # 5-channel 10 ms software timers
│   │   ├── button.h            # 3-sample debounce + short/long press
│   │   ├── traffic_light.h     # 2-pin light control API
│   │   ├── dht20.h             # Non-blocking DHT20 I2C driver
│   │   ├── lcd.h               # 16x2 I2C LCD driver + screen formatter
│   │   ├── fsm_automatic.h     # Automatic mode FSM
│   │   ├── fsm_manual.h        # Manual mode FSM
│   │   ├── fsm_tuning.h        # Timing adjustment FSM
│   │   └── main.h
│   ├── Src/                    # Corresponding .c source files
│   └── Startup/
│       └── startup_stm32f103rbtx.s
├── Drivers/                    # CMSIS & STM32F1xx HAL drivers
├── project_mcu.ioc             # STM32CubeMX configuration
├── STM32F103RBTX_FLASH.ld
├── .gitignore
└── README.md
```

## Building and Flashing

1. Clone the repository:
   ```bash
   git clone https://github.com/nunomipu/CO3009-MCUProject.git
   ```
2. Open **STM32CubeIDE** -> **File** -> **Open Projects from File System...** -> select the cloned folder and click **Finish**.
3. Before flashing for the first time, open `project_mcu.ioc` and double-check:
   - MCU: `STM32F103RBTx`
   - **System Core -> SYS -> Debug**: `Serial Wire` (required so the board does not lock out SWD after the first flash)
   - **TIM2**: Internal Clock (8 MHz HSI), `PSC = 7999`, `ARR = 9` (10 ms tick), NVIC interrupt enabled
4. Connect the XNUCLEO-F103RB board via USB (ST-LINK).
5. Build (`Ctrl + B`) and flash (**Run -> Run** or **Debug**).
6. *(Optional)* Open any serial monitor at `115200 bps` (8N1) on the ST-LINK COM port to view the mirrored LCD output.

## Operating Instructions

After reset, the system starts in **Automatic Mode** (`AUTO_RED1_GREEN2`, Road 1 Red 5 s / Road 2 Green 3 s).

| Button | Automatic Mode | Manual Mode | Timing Adjustment Mode |
|---|---|---|---|
| **BTN_1 (D7)** | Short press: switch to Manual mode (keeps current lights) | Short press: enter Tuning mode (`TUNE_RED`) | Short press: next color (`RED -> GREEN -> AMBER -> AUTO`)<br>Hold >= 0.5 s: save current value (`OK`) |
| **BTN_2 (D8)** | — | Press: next phase (hold >= 1 s auto-repeats every 250 ms) | Press: +1 s (hold >= 1 s auto-repeats every 250 ms) |
| **BTN_3 (D9)** | — | — | Press: -1 s (hold >= 1 s auto-repeats every 250 ms) |
| **BTN_4 (D10)** | Toggle LCD between Traffic Light view and DHT20 Temp/Humidity | Toggle LCD between Traffic Light view and DHT20 Temp/Humidity | Toggle LCD between Tuning view and DHT20 Temp/Humidity |

### Timing Validation

When exiting `TUNE_AMBER` via a short press on `BTN_1`, the firmware checks:

```text
time_red == time_green + time_amber
```

- **Valid**: Clears the blink timer, applies the new durations, and restarts Automatic Mode from `AUTO_RED1_GREEN2`.
- **Invalid**: Displays `ERR: R != G + A` on the LCD and loops back to `TUNE_RED` until a valid combination is saved.
