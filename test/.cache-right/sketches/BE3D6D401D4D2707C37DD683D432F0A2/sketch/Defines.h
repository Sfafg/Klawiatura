#line 1 "/home/slawek/dev/Klawiatura/test/Defines.h"
#pragma once
//#define RIGHT_SIDE

#ifdef RIGHT_SIDE
#define IS_RIGHT_SIDE true
#else
#define IS_RIGHT_SIDE false
#endif
#define IS_LEFT_SIDE !IS_RIGHT_SIDE

// ROW_COUNT * COLUMN_COUNT <= 32 !!!
#define ROW_COUNT 5
#define COLUMN_COUNT 5

#define LAYER_COUNT 6
#define KEY_LAYER_BIT_COUNT 3 // ceil(log_2(LAYER_COUNT))

#define KEY_CLICK_TIME 150
#define KEY_HOLD_TIME 150
#define KEY_DBL_CLICK_TIME 250

#define MAX_CONNECTED_DEVICES 5
