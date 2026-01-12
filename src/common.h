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


#define arr_define(type, len, name) \
    typedef struct { \
        u32 size; \
        type items[len]; \
    } name##Array;

#define arr_get(arr, idx) ((assert((idx) < (arr).size), (arr).items[idx]))

#define arr_capacity(arr) \
    (sizeof((arr).items) / sizeof((arr).items[0]))

#define arr_push(arr, value) \
    do { \
        if ((arr).size < arr_capacity(arr)) { \
            (arr).items[(arr).size++] = (value); \
        } \
    } while(0)


#define arr_try_push(arr, value)                                 \
    ((arr).size < arr_capacity(arr)                              \
        ? ((arr).items[(arr).size++] = (value), 1)               \
        : 0)

#define arr_pop(arr) ((assert((arr).size > 0), (arr).items[--(arr).size]))

#define arr_try_pop(arr, out)                       \
    ((arr).size > 0                                \
        ? (*(out) = (arr).items[--(arr).size], 1)  \
        : 0)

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
