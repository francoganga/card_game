#include <stdio.h>
#include "game.h"
#include "cards.h"
#include <assert.h>
#include "raylib.h"
#include "animation.h"
#include "raymath.h"
#include "common.h"

const char* bufTypeToString(BufType type)
{
    switch(type) {
        case BUF_VULNERABLE: return "BUF_VULNERABLE";
        case BUF_WEAK:       return "BUF_WEAK";
        case BUF_FRAIL:      return "BUF_FRAIL";
        case BUF_POISON:     return "BUF_POISON";
        case BUF_STRENGTH:   return "BUF_STRENGTH";
        case BUF_DEXTERITY:  return "BUF_DEXTERITY";
        default: assert(false);
    }
}

u32 nextRandom(u32* seed) {
    uint32_t x = *seed;
    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;
    *seed = x;
    return x;
}

void shuffleDeck(GameState *gs) {
    for (int i = gs->player.deck.size - 1; i > 0; i--) {
        int j = nextRandom(&gs->rng_seed) % (i + 1);
        //Card* temp = gs->player.deck[i];
        Card* temp = arr_get(gs->player.deck, i);
        gs->player.deck.items[i] = gs->player.deck.items[j];
        gs->player.deck.items[j] = temp;
    }
}

// initialize the discard pile with the deck contents,
// then the deck will stay static and use only the discard pile
// for gameplay deck stays read only
void initializePlayerDeckIronClad(Entity *player)
{
    player->deck.size = 0;
    int strikes = 5;
    int defends = 4;

    arr_push(player->deck, &bashCard);

    for (int i = 0; i < strikes; ++i)
    {
        assert(player->deck.size < MAX_DECK_SIZE);
        arr_push(player->deck, &strikeCard);
    }

    for (int i = 0; i < defends; ++i)
    {
        assert(player->deck.size < MAX_DECK_SIZE);
        arr_push(player->deck, &defendCard);
    }
}

void initBattle(Entity* player)
{
    for (int i = 0; i < player->deck.size; ++i)
    {
        //player->discard[player->discard_size++] = player->deck[i];
        arr_push(player->draw_pile, arr_get(player->deck, i));
    }

}

// assume the deck would be shuffled before this call
void drawCards(Entity* player)
{
    assert(player->draw_pile.size > 0);

    //FIXME: move this to the state
    int defaultCardDrawQuantity = 5;

    for (int i = 0; i < defaultCardDrawQuantity; ++i)
    {
        //Card *card = player->discard[--player->discard_size];
        Card *card = arr_pop(player->draw_pile);
        //player->hand[player->hand_size++] = card;
        arr_push(player->hand, card);
    }
}


void dealDamage(Entity *player, Entity *target, int baseDamage)
{

    (void)player;
    

    int damage = baseDamage;

    // check strenght / debuffs
    for (int i = 0; i < target->bufs.size; ++i)
    {
        Buf buf = arr_get(target->bufs, i);

        if (buf.type == BUF_VULNERABLE)
        {
            damage = damage * 150/100;
        }
    }

    printf("damage=%d\n", damage);

    int dmg = damage - target->block;
    if (dmg < 0) dmg = 0;

    printf("deal %d damage\n", dmg);
    target->hp -= dmg;

    target->block -= damage;
    if (target->block < 0) target->block = 0;
}

void playCard(GameState* gameState, int cardIndex, int targetId)
{
    assert(cardIndex < MAX_HAND_SIZE);

    Entity *player = &gameState->player;

    //Card *card = player->hand[cardIndex];
    Card *card = arr_get(player->hand, cardIndex);

    if (gameState->player.energy < card->cost) return;
    printf("playing card: %s\n", card->name);

    player->energy -= card->cost;

    Entity *target = &gameState->enemies[targetId];

    if (card->type == CARD_ATTACK)
    {
        dealDamage(player, target, card->damage);
    }

    if (card->effect) card->effect(gameState, targetId);
}


void begin_ui(UIState* ui)
{
    Vector2 mp = GetMousePosition();

    ui->mouse_pos      = (Vec2){mp.x, mp.y};
    ui->mouse_down     = 0;
    ui->mouse_pressed  = 0;
    ui->mouse_released = 0;

    if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) ui->mouse_down |= UI_MOUSE_BUTTON_LEFT;
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) ui->mouse_pressed |= UI_MOUSE_BUTTON_LEFT;
    if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) ui->mouse_released |= UI_MOUSE_BUTTON_LEFT;


    if (IsMouseButtonDown(MOUSE_BUTTON_RIGHT)) ui->mouse_down |= UI_MOUSE_BUTTON_RIGHT;
    if (IsMouseButtonPressed(MOUSE_BUTTON_RIGHT)) ui->mouse_pressed |= UI_MOUSE_BUTTON_RIGHT;
    if (IsMouseButtonReleased(MOUSE_BUTTON_RIGHT)) ui->mouse_released |= UI_MOUSE_BUTTON_RIGHT;

    if (IsMouseButtonDown(MOUSE_BUTTON_MIDDLE)) ui->mouse_down |= UI_MOUSE_BUTTON_MIDDLE;
    if (IsMouseButtonPressed(MOUSE_BUTTON_MIDDLE)) ui->mouse_pressed |= UI_MOUSE_BUTTON_MIDDLE;
    if (IsMouseButtonReleased(MOUSE_BUTTON_MIDDLE)) ui->mouse_released |= UI_MOUSE_BUTTON_MIDDLE;

}

void end_ui(UIState* ui)
{

    ui->last_active_id = ui->active_id;
    ui->last_hover_id  = ui->hover_id;
    ui->last_mouse_pos = ui->mouse_pos;

    if (!ui->updated_hover) ui->hover_id = 0;
    ui->updated_hover = false;


    if (!ui->updated_active)
    {
        ui->active_id = 0;
    }
	ui->updated_active = false;
}


// void updateAnimations(GameState *gs, float dt)
// {
//
//     for (int i = 0; i < MAX_HAND_SIZE; ++i)
//     {
//         CardAnimation *anim = &gs->animations[i];
//
//         if (!anim->active) return;
//
//         anim->elapsed += dt;
//         float t = anim->elapsed / anim->duration;
//         if (t >= 1.0f) {
//             if (anim->animationFlags & ANIMATION_FLAGS_WIDTH)
//             {
//                 anim->card->width = anim->width;
//             }
//
//             if (anim->animationFlags & ANIMATION_FLAGS_POSITION)
//             {
//                 anim->card->position = anim->position;
//             }
//
//             anim->active = false;
//         } else {
//             float eased = EaseInOutCubic(t);
//
//             if (anim->animationFlags & ANIMATION_FLAGS_WIDTH)
//             {
//                 anim->card->width = anim->_start_width + (anim->width - anim->_start_width) * eased;
//             }
//
//             if (anim->animationFlags & ANIMATION_FLAGS_HEIGHT)
//             {
//                 anim->card->height = anim->_start_height + (anim->height - anim->_start_height) * eased;
//             }
//
//             if (anim->animationFlags & ANIMATION_FLAGS_POSITION)
//             {
//
//                 Vector2 res = Vector2Lerp(anim->_start_position, anim->position, t);
//
//                 anim->card->position = res;
//             }
//
//             if (anim->animationFlags & ANIMATION_FLAGS_SCALE)
//             {
//                 anim->card->scale = 1 + (anim->scale - 1) * eased;
//             }
//
//             // anim->current.x = anim->start.x + (anim->target.x - anim->start.x) * eased;
//             // anim->current.y = anim->start.y + (anim->target.y - anim->start.y) * eased;
//         }
//     }
// }

// void draw_card(CardView *card)
// {
//     int x = card->position.x + card->width/2;
//     int y = card->position.y + card->height/2;
//
//     Rectangle card_rect = {
//         .x = x,
//         .y = y,
//         .width = card->width,
//         .height = card->height,
//     };
//
//     char buf[10];
//
//
//     snprintf(buf, sizeof(buf), "%d", card->id);
//
//     DrawRectanglePro(card_rect, (Vector2){card->width/2, card->height/2}, card->rotation, card->color);
//     //DrawRectangleLinesEx(card_rect, 3, WHITE);
//     DrawText(buf, x - card->width/2 + 10, y - card->height/2 + 10, 10, WHITE);
//     //DrawCircleV((Vector2) {card->position.x, card->position.y}, 5, RAYWHITE);
//     // DrawLineV(
//     //         (Vector2){card->position.x, card->position.y - card->height/2},
//     //         (Vector2){card->position.x, card->position.y + card->height/2},
//     //         WHITE
//     //         );
//     //
//     // DrawLineV(
//     //         (Vector2){card->position.x - card->width/2, card->position.y},
//     //         (Vector2){card->position.x + card->width/2, card->position.y},
//     //         WHITE
//     //         );
// }

// Rectangle card_to_rect(CardView card)
// {
//     return (Rectangle) {
//         .x = card.position.x - card.width/2,
//         .y = card.position.y - card.height/2,
//         .width = card.width,
//         .height = card.height,
//     };
// }
