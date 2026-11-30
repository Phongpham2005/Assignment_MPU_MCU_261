/*
 * fsm_automatic.h
 *
 * Automatic 2-road traffic light finite state machine.
 * Pure software layer: contains zero HAL_* calls.
 */

#ifndef INC_FSM_AUTOMATIC_H_
#define INC_FSM_AUTOMATIC_H_

void fsm_automatic_init(void);
void fsm_automatic_run(void);  /* Schedule every 10 ms */

#endif /* INC_FSM_AUTOMATIC_H_ */
