#include <stdio.h>
#include "game.h"
#include "cards.h"
#include<assert.h>
#include "raylib.h"

const char* bufTypeToString(BufType type)
{
    switch(type) {
        case BUF_VULNERABLE: return "BUF_VULNERABLE";
        case BUF_WEAK:       return "BUF_WEAK";
        case BUF_FRAIL:      return "BUF_FRAIL";
        case BUF_POISON:     return "BUF_POISON";
        case BUF_STRENGTH:   return "BUF_STRENGTH";
        case BUF_DEXTERITY:  return "BUF_DEXTERITY";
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
    for (int i = gs->player.deck_size - 1; i > 0; i--) {
        int j = nextRandom(&gs->rng_seed) % (i + 1);
        Card* temp = gs->player.deck[i];
        gs->player.deck[i] = gs->player.deck[j];
        gs->player.deck[j] = temp;
    }
}

// initialize the discard pile with the deck contents,
// then the deck will stay static and use only the discard pile
// for gameplay deck stays read only
void initializePlayerDeckIronClad(Entity *player)
{
    player->deck_size = 0;
    int strikes = 5;
    int defends = 4;

    player->deck[player->deck_size++] = &bashCard;

    for (int i = 0; i < strikes; ++i)
    {
        assert(player->deck_size < MAX_DECK_SIZE);
        player->deck[player->deck_size++] = &strikeCard;
    }

    for (int i = 0; i < defends; ++i)
    {
        assert(player->deck_size < MAX_DECK_SIZE);
        player->deck[player->deck_size++] = &defendCard;
    }
}

void initBattle(Entity* player)
{
    for (int i = 0; i < player->deck_size; ++i)
    {
        player->discard[player->discard_size++] = player->deck[i];
    }

}

// assume the deck would be shuffled before this call
void drawCards(Entity* player)
{
    assert(player->discard_size > 0);

    int defaultCardDrawQuantity = 5;

    for (int i = 0; i < defaultCardDrawQuantity; ++i)
    {
        Card *card = player->discard[--player->discard_size];
        player->hand[player->hand_size++] = card;
    }
}


void dealDamage(Entity *player, Entity *target, int baseDamage)
{

    int damage = baseDamage;

    // check strenght / debuffs
    for (int i = 0; i < target->bufs_size; ++i)
    {
        Buf buf = target->bufs[i];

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
    assert(cardIndex < HAND_SIZE);

    Entity *player = &gameState->player;

    Card *card = player->hand[cardIndex];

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


u16 update_control(UIState* ui, u64 id, Rectangle rect, u8 allowed_buttons)
{

    u16 result = 0;

    bool hovered = CheckCollisionPointRec((Vector2){ui->mouse_pos.x, ui->mouse_pos.y}, rect);

    u8 mouse_pressed = ui->mouse_pressed & allowed_buttons;
    u8 mouse_down = ui->mouse_down & allowed_buttons;

    if (hovered && (!mouse_down || ui->active_id == id) && ui->hover_id != id)
    {
        ui->hover_id = id;
        ui->updated_hover = true;
    }

    if (ui->active_id == id)
    {
        if (mouse_pressed && !hovered || !mouse_down)
        {

            ui->active_id = id;
            ui->updated_active = true;
        }
        else 
        {
            printf("(%b | %b) & %b\n", ui->mouse_down, ui->mouse_pressed, UI_MOUSE_BUTTON_LEFT);
            if ((ui->mouse_down | ui->mouse_pressed) & UI_MOUSE_BUTTON_LEFT)
            {
                result = UI_State_Dragging;
            }

        }

    }

    if (ui->hover_id == id)
    {
        ui->updated_hover = true;
        if (mouse_pressed && ui->active_id != id)
        {
            ui->active_id = id;
            ui->updated_active = true;

        }
        else if (!hovered)
        {
            ui->hover_id = 0;
            ui->updated_hover = true;
        }

    }

    return result;

}
