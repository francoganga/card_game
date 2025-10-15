#ifndef UI_H
#define UI_H
#include "common.h"
#include<stdbool.h>
#include "vector.h"

#define BUTTON_FLAGS(X) \
    X(UI_MOUSE_BUTTON_LEFT,   0) \
    X(UI_MOUSE_BUTTON_RIGHT,  1) \
    X(UI_MOUSE_BUTTON_MIDDLE, 2)

DECLARE_SET(UI_Buttons, BUTTON_FLAGS)

#define UI_STATE_FLAGS(X) \
    X(UI_State_Click,        1) \
	X(UI_State_Right_Click,  2) \
	X(UI_State_Middle_Click, 3) \
	X(UI_State_Dragging,     4) \
	X(UI_State_Active_In,    5) \
	X(UI_State_Active_Out,   6) \
	X(UI_State_Hover_In,     7) \
	X(UI_State_Hover_Out,    8) \
	X(UI_State_Active,       9) \
	X(UI_State_Hover,        10)


DECLARE_SET(UI_State, UI_STATE_FLAGS)

typedef struct {

    u64 hover_id, active_id, drag_id;
    u64 last_hover_id, last_active_id;
    Vec2 mouse_pos, last_mouse_pos;
    f64 current_time, delta_time;

    bool updated_hover;
	bool updated_active;

    // bit set
    u8 mouse_down, mouse_pressed, mouse_released;


} UIState;



#endif
