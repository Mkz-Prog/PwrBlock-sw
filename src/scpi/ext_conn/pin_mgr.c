#include "pin_mgr.h"


/* TODO:
    - CLEAN ALL UNUSED FUNCTIONS FROM i2c and GPIO
    - MAKE A FSM
    - MAKE CALLS OF INTERNEAL INITS
    - MAKE ARRAY OF PINS FUNCTIONS (STATES)
*/

static PinMgrConfig pins[GENERAL_PIN_COUNT];

void pin_mgr_init(void)
{
    for (uint32_t index = 0; index < GENERAL_PIN_COUNT; ++index) {
        pins[index].state = PIN_MGR_STATE_OFF;
        pins[index].constraint = PIN_MGR_DEFAULT_GPIO;

        // what default states should be?
    }
}
