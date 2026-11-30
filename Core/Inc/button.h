/*
 * button.h
 *
 * Shared button module API contract (implemented by Member 2 in button.c).
 * Hardware mapping from MPU_MCU_Assign.ioc:
 *   BTN_1 (D7  / PA8)  -> BTN_MODE
 *   BTN_2 (D8  / PA9)  -> BTN_SELECT
 *   BTN_3 (D9  / PC7)  -> BTN_INC
 *   BTN_4 (D10 / PB6)  -> BTN_CONFIRM
 *   B1    (PC13)       -> BTN_USER (optional)
 */

#ifndef INC_BUTTON_H_
#define INC_BUTTON_H_

#include <stdint.h>

typedef enum {
    BTN_MODE    = 0U,  /* Switch mode: Auto -> Manual -> Tuning */
    BTN_SELECT  = 1U,  /* Select road or light color */
    BTN_INC     = 2U,  /* Increment timing / cycle manual state */
    BTN_CONFIRM = 3U,  /* Confirm and apply tuning changes */
    BTN_USER    = 4U,  /* On-board USER button (PC13) */
    BTN_COUNT   = 5U
} ButtonId_t;

void    button_init(void);
void    button_read(void);                      /* Schedule every 10 ms */
uint8_t button_is_pressed(uint8_t index);       /* Returns 1 once per press (auto-clear) */
uint8_t button_is_long_pressed(uint8_t index);  /* Returns 1 when held past threshold */

#endif /* INC_BUTTON_H_ */
