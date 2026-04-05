#include <genesis.h>
#include "shrimp.h"
#include "background.h"

int main(bool hardReset)
{
    SPR_init();
    JOY_init();
    VDP_setScrollingMode(HSCROLL_LINE, VSCROLL_PLANE);

    PAL_setPalette(PAL1, background.palette->data, CPU);
    VDP_drawImageEx(BG_A, &background, TILE_ATTR_FULL(PAL1, 0, 0, 0, 1), 0, 0, 0, CPU);

    PAL_setPalette(PAL2, shrimp.palette->data, CPU);
    Sprite* shrimpo = SPR_addSprite(&shrimp, 12, 12, TILE_ATTR(PAL2, TRUE, FALSE, FALSE));
    //SPR_setAutoAnimation(shrimpo, true);

    s16 hscroll[224];
    u16 frame = 0;

    fix32 shrimpX = FIX32(64);
    fix32 shrimpY = FIX32(64);

    while(TRUE)
    {
        u16 state = JOY_readJoypad(JOY_1);

        if (state & BUTTON_RIGHT) {
            shrimpX += FIX32(0.1);
        }

        if (state & BUTTON_LEFT) {
            shrimpX -= FIX32(0.1);
        }

        if (state & BUTTON_UP) {
            shrimpY -= FIX32(0.1);
        }

        if (state & BUTTON_DOWN) {
            shrimpY += FIX32(0.1);
        }

        for(u16 i = 0; i < 224; i++)
        {
            hscroll[i] = sinFix16((i << 3) + (frame << 2)) >> 4;
        }

        VDP_setHorizontalScrollLine(BG_A, 0, hscroll, 224, CPU);

        SPR_setPosition(shrimpo, F16_toInt(shrimpX), F16_toInt(shrimpY));
        
        if (frame % 30 == 0) SPR_nextFrame(shrimpo);

        SPR_update();
        SYS_doVBlankProcess();

        frame++;
    }

    return 0;
}
