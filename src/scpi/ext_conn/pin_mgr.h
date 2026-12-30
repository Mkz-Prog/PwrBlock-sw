/*
 * Copyright 2026 Everypin
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#pragma once

#include <scpi/scpi.h>

#define GPIO_PIN_COUNT 7
#define I2C_PIN_COUNT  2
#define UART_PIN_COUNT 2
#define SPI_PIN_COUNT  3

#define GENERAL_PIN_COUNT                                                      \
    (GPIO_PIN_COUNT + I2C_PIN_COUNT + UART_PIN_COUNT + SPI_PIN_COUNT)

/**
 * @brief PinMgr's states (functions) of pins.
 *
 */
typedef enum
{
    PIN_MGR_STATE_GPIO = 0,
    PIN_MGR_STATE_I2C,
    PIN_MGR_STATE_UART,
    PIN_MGR_STATE_SPI,
    PIN_MGR_STATE_OFF,
} PinMgrState;

/**
 * @brief PinMgr's constraints for specific pins.
 *
 */
typedef enum
{
    PIN_MGR_DEFAULT_GPIO =
        0,                 // This pin can only be configured as GPIO or OFF.
    PIN_MGR_DEFAULT_I2C,   // This pin can only be configured as GPIO, OFF and
                           // I2C.
    PIN_MGR_DEFAULT_UART,  // This pin can only be configured as GPIO, OFF and
                           // UART.
    PIN_MGR_DEFAULT_SPI,   // This pin can only be configured as GPIO, OFF and
                           // SPI.
} PinMgrConstraint;

/**
 * @brief Enum for response statuses of PinMgr functions.
 *
 */
typedef enum
{
    PIN_MGR_RESP_OK = 0,              // The command completed successfully.
    PIN_MGR_RESP_SAME_STATE_ERR,      // The command did not change the state.
    PIN_MGR_RESP_CONSTRAINT_ERR,      // The command is not applicable to the
                                      // current pin.
    PIN_MGR_RESP_BAD_TRANSITION_ERR,  // The transition to new state is not
                                      // available from the current state.
    PIN_MGR_RESP_INVALID_PIN_STATE    // The current pin is in unavailable state
                                      // for its constraint.
} PinMgrStatus;

typedef struct
{
    PinMgrState      state;
    PinMgrConstraint constraint;
} PinMgrConfig;
