#include "pin_mgr.h"


/* TODO:
    - CLEAN ALL UNUSED FUNCTIONS FROM i2c and GPIO
    - MAKE CALLS OF INTERNAL INITS
    - MAKE ARRAY OF SPECIFIC PINS
*/

static PinMgrConfig pins[GENERAL_PIN_COUNT];

void pin_mgr_init(void)
{
    // GPIO
    uint32_t start_index = 0;
    for (uint32_t index = start_index; index < start_index + GENERAL_PIN_COUNT;
         ++index) {
        pins[index].state      = PIN_MGR_STATE_GPIO;
        pins[index].constraint = PIN_MGR_DEFAULT_GPIO;
    }

    // I2C
    start_index += GENERAL_PIN_COUNT;
    for (uint32_t index = start_index; index < start_index + I2C_PIN_COUNT;
         ++index) {
        pins[index].state      = PIN_MGR_STATE_I2C;
        pins[index].constraint = PIN_MGR_DEFAULT_I2C;
    }
    // UART
    start_index += I2C_PIN_COUNT;
    for (uint32_t index = start_index; index < start_index + UART_PIN_COUNT;
         ++index) {
        pins[index].state      = PIN_MGR_STATE_UART;
        pins[index].constraint = PIN_MGR_DEFAULT_UART;
    }
    // SPI
    start_index += UART_PIN_COUNT;
    for (uint32_t index = start_index; index < start_index + SPI_PIN_COUNT;
         ++index) {
        pins[index].state      = PIN_MGR_STATE_SPI;
        pins[index].constraint = PIN_MGR_DEFAULT_SPI;
    }
}

PinMgrStatus pin_mgr_change_state(uint32_t pin, PinMgrState new_state)
{
    uint32_t ind = pin - 1;

    PinMgrState*     cur_state = &pins[ind].state;
    PinMgrConstraint constr    = pins[ind].constraint;

    if (new_state == *cur_state) {
        return PIN_MGR_RESP_SAME_STATE_ERR;
    }

    switch (constr) {
        case PIN_MGR_DEFAULT_GPIO:
            switch (new_state) {
                case PIN_MGR_STATE_OFF:
                    if (*cur_state != PIN_MGR_STATE_GPIO) {
                        return PIN_MGR_RESP_INVALID_PIN_STATE;
                    }
                    // State is GPIO
                    // HAL_GPIO_DeInit(GPIO_TypeDef *GPIOx, uint32_t GPIO_Pin);
                    /*
                    We need to consider how to handle things when calling
                    functions from the HAL.
                    */
                    *cur_state = PIN_MGR_STATE_OFF;
                    break;
                case PIN_MGR_STATE_GPIO:
                    if (*cur_state != PIN_MGR_STATE_OFF) {
                        return PIN_MGR_RESP_BAD_TRANSITION_ERR;
                    }
                    // HAL_GPIO_Init(GPIO_TypeDef *GPIOx, GPIO_InitTypeDef
                    // *GPIO_Init);
                    *cur_state = PIN_MGR_STATE_GPIO;
                    break;
                default: return PIN_MGR_RESP_CONSTRAINT_ERR;
            }
        case PIN_MGR_DEFAULT_I2C:
            switch (new_state) {
                case PIN_MGR_STATE_OFF:
                    switch (*cur_state) {
                        case PIN_MGR_STATE_GPIO:
                            // State is GPIO
                            // HAL_GPIO_DeInit(GPIO_TypeDef *GPIOx, uint32_t
                            // GPIO_Pin);
                            *cur_state = PIN_MGR_STATE_OFF;
                            break;
                        case PIN_MGR_STATE_I2C:
                            // HAL_I2C_DeInit(I2C_HandleTypeDef *hi2c);
                            *cur_state = PIN_MGR_STATE_OFF;
                            break;
                        default: return PIN_MGR_RESP_INVALID_PIN_STATE;
                    }
                case PIN_MGR_STATE_GPIO:
                    if (*cur_state != PIN_MGR_STATE_OFF) {
                        return PIN_MGR_RESP_BAD_TRANSITION_ERR;
                    }
                    // HAL_GPIO_Init(GPIO_TypeDef *GPIOx, GPIO_InitTypeDef
                    // *GPIO_Init);
                    *cur_state = PIN_MGR_STATE_GPIO;
                    break;
                case PIN_MGR_STATE_I2C:
                    if (*cur_state != PIN_MGR_STATE_OFF) {
                        return PIN_MGR_RESP_BAD_TRANSITION_ERR;
                    }

                    // HAL_I2C_Init(I2C_HandleTypeDef *hi2c);
                    *cur_state = PIN_MGR_STATE_I2C;
                    break;
                default: return PIN_MGR_RESP_CONSTRAINT_ERR;
            }
        case PIN_MGR_DEFAULT_UART:
            switch (new_state) {
                case PIN_MGR_STATE_OFF:
                    switch (*cur_state) {
                        case PIN_MGR_STATE_GPIO:
                            // State is GPIO
                            // HAL_GPIO_DeInit(GPIO_TypeDef *GPIOx, uint32_t
                            // GPIO_Pin);
                            *cur_state = PIN_MGR_STATE_OFF;
                            break;
                        case PIN_MGR_STATE_UART:
                            // HAL_UART_DeInit(UART_HandleTypeDef *huart);
                            *cur_state = PIN_MGR_STATE_OFF;
                            break;
                        default: return PIN_MGR_RESP_INVALID_PIN_STATE;
                    }
                case PIN_MGR_STATE_GPIO:
                    if (*cur_state != PIN_MGR_STATE_OFF) {
                        return PIN_MGR_RESP_BAD_TRANSITION_ERR;
                    }
                    // HAL_GPIO_Init(GPIO_TypeDef *GPIOx, GPIO_InitTypeDef
                    // *GPIO_Init);
                    *cur_state = PIN_MGR_STATE_GPIO;
                    break;
                case PIN_MGR_STATE_UART:
                    if (*cur_state != PIN_MGR_STATE_OFF) {
                        return PIN_MGR_RESP_BAD_TRANSITION_ERR;
                    }

                    // HAL_UART_Init(UART_HandleTypeDef *huart);
                    *cur_state = PIN_MGR_STATE_UART;
                    break;
                default: return PIN_MGR_RESP_CONSTRAINT_ERR;
            }
        case PIN_MGR_DEFAULT_SPI:
            switch (new_state) {
                case PIN_MGR_STATE_OFF:
                    switch (*cur_state) {
                        case PIN_MGR_STATE_GPIO:
                            // State is GPIO
                            // HAL_GPIO_DeInit(GPIO_TypeDef *GPIOx, uint32_t
                            // GPIO_Pin);
                            *cur_state = PIN_MGR_STATE_OFF;
                            break;
                        case PIN_MGR_STATE_SPI:
                            // HAL_SPI_DeInit(SPI_HandleTypeDef *hspi);
                            *cur_state = PIN_MGR_STATE_OFF;
                            break;
                        default: return PIN_MGR_RESP_INVALID_PIN_STATE;
                    }
                case PIN_MGR_STATE_GPIO:
                    if (*cur_state != PIN_MGR_STATE_OFF) {
                        return PIN_MGR_RESP_BAD_TRANSITION_ERR;
                    }
                    // HAL_GPIO_Init(GPIO_TypeDef *GPIOx, GPIO_InitTypeDef
                    // *GPIO_Init);
                    *cur_state = PIN_MGR_STATE_GPIO;
                    break;
                case PIN_MGR_STATE_SPI:
                    if (*cur_state != PIN_MGR_STATE_OFF) {
                        return PIN_MGR_RESP_BAD_TRANSITION_ERR;
                    }

                    // HAL_SPI_Init(SPI_HandleTypeDef *hspi);
                    *cur_state = PIN_MGR_STATE_SPI;
                    break;
                default: return PIN_MGR_RESP_CONSTRAINT_ERR;
            }
    }

    return PIN_MGR_RESP_OK;
}

// Invalid signatures -- need to init after initialization will be clear.
// PinMgrStatus pin_mgr_set_gpio(PinMgrState* cur_state, PinMgrConstraint
// constr){
// };
// PinMgrStatus pin_mgr_set_off(PinMgrState* cur_state, PinMgrConstraint
// constr){
// };
