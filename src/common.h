#ifndef COMMON_H
#define COMMON_H
#include<stdint.h>
#include "raylib.h"

typedef uint8_t u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef uint64_t u64;

typedef float f32;
typedef double f64;


// ---------SETS---------------------------------
#define DECLARE_SET(Name, LIST) \
    typedef enum { \
        LIST(DECLARE_FLAG) \
    } Name;

#define DECLARE_FLAG(name, bit) name = (1u << bit),
//-------------------------------------------------


#define MAX_DECK_SIZE 50
#define MAX_BUFS_SIZE 50
#define MAX_HAND_SIZE 10
#define CARD_WIDTH 60
#define CARD_HEIGHT 80




#define DEBUG(msg) \
    TraceLog(LOG_INFO, "%s:%s:%d: ", msg, __FILE__, __LINE__)





#endif
