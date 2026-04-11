#include <genesis.h>
#include "shrimp.h"
#include "background.h"
#include "cursor.h"
#include "food.h"

#define MAX_SHRIMP 32
#define MAX_FOOD 32

typedef struct
{
    Sprite* spr;
    s16 baseX;
    s16 baseY;
    u16 angle;
} Shrimp;

int main(bool hardReset)
{
    SPR_init();
    JOY_init();
    VDP_setScrollingMode(HSCROLL_LINE, VSCROLL_PLANE);

    PAL_setPalette(PAL1, background.palette->data, CPU);
    VDP_drawImageEx(BG_A, &background, TILE_ATTR_FULL(PAL1, 0, 0, 0, 1), 0, 0, 0, CPU);

    PAL_setPalette(PAL2, shrimp.palette->data, CPU);
    PAL_setPalette(PAL3, cursor.palette->data, CPU);

    Sprite* pointer = SPR_addSprite(&cursor, 12, 12,
        TILE_ATTR(PAL3, TRUE, FALSE, FALSE));

    Shrimp shrimpList[MAX_SHRIMP];
    u16 shrimpCount = 0;
    Sprite* foodList[MAX_FOOD];
    u16 foodCount = 0;

    s16 hscroll[224];
    u16 frame = 0;
    u16 prevState = 0;

    fix32 pointerX = FIX32(64);
    fix32 pointerY = FIX32(64);

    random();
    while(TRUE)
    {
        u16 state = JOY_readJoypad(JOY_1);

        if (state & BUTTON_RIGHT) pointerX += FIX32(0.1);
        if (state & BUTTON_LEFT) pointerX -= FIX32(0.1);
        if (state & BUTTON_UP) pointerY -= FIX32(0.1);
        if (state & BUTTON_DOWN) pointerY += FIX32(0.1);

        if ((frame % 300) == 0 && shrimpCount < MAX_SHRIMP)
        {
            s16 randX = random() % 272 + 16;
            s16 randY = random() % 176;

            shrimpList[shrimpCount].spr = SPR_addSprite(&shrimp, randX, randY,
                TILE_ATTR(PAL2, TRUE, FALSE, FALSE));

            shrimpList[shrimpCount].baseX = randX;
            shrimpList[shrimpCount].baseY = randY;
            shrimpList[shrimpCount].angle = random() & 1023;

            shrimpCount++;
        }

        for(u16 i = 0; i < 224; i++)
        {
            hscroll[i] = sinFix16((i << 3) + (frame << 2)) >> 4;
        }

        VDP_setHorizontalScrollLine(BG_A, 0, hscroll, 200, CPU);

        SPR_setPosition(pointer, F16_toInt(pointerX), F16_toInt(pointerY));

        for(u16 i = 0; i < shrimpCount; i++)
        {
            Shrimp* s = &shrimpList[i];

            s->angle += 4;

            s16 offsetX = sinFix16(s->angle) >> 5;
            s16 offsetY = cosFix16(s->angle) >> 5;

            SPR_setPosition(
                s->spr,
                s->baseX + offsetX,
                s->baseY + offsetY
            );
        }
        
        if (frame % 30 == 0)
        {
            for(u16 i = 0; i < shrimpCount; i++)
            {
                SPR_nextFrame(shrimpList[i].spr);
            }
        }

        u16 pressed = state & ~prevState;

        if ((pressed & BUTTON_A) && foodCount < MAX_FOOD)
        {
            foodList[foodCount++] = SPR_addSprite(
                &food,
                F16_toInt(pointerX),
                F16_toInt(pointerY),
                TILE_ATTR(PAL2, TRUE, FALSE, FALSE)
            );
        }

        SPR_update();

        char buffer[6];
        intToStr(shrimpCount, buffer, 1);
        VDP_drawText("Shrimp Count:", 2, 26);
        VDP_drawText("     ", 16, 26);
        VDP_drawText(buffer, 16, 26);
        VDP_drawText("Food Count: ", 20, 26);

        char buffer2[6];
        intToStr(foodCount, buffer2, 1);
        VDP_drawText("Food Count:", 20, 26);
        VDP_drawText("     ", 32, 26);
        VDP_drawText(buffer2, 32, 26);

        SYS_doVBlankProcess();

        prevState = state;

        frame++;
    }

    return 0;
}
