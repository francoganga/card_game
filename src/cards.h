#ifndef CARDS_H
#define CARDS_H


typedef enum {
    TARGET_ENEMY,
    TARGET_SELF,
    TARGET_ALL_ENEMIES
} TargetType;

typedef enum {
    CARD_ATTACK,
    CARD_SKILL,
    CARD_POWER
} CardType;

typedef void (*CardEffectFn)(void* gameState, int targetId);

typedef struct {
    int id;
    const char* name;
    CardType type;
    int cost;
    int damage;
    int block;
    TargetType target;
    CardEffectFn effect;
} Card;


extern Card strikeCard;
extern Card defendCard;
extern Card bashCard;

#endif
