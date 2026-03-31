#include <genesis.h>
#include "shrimp.h"
#include "background.h"

int main(bool hardReset)
{
    SPR_init();
    JOY_init();

    PAL_setPalette(PAL1, background.palette->data, CPU);
    VDP_drawImageEx(BG_A, &background, TILE_ATTR_FULL(PAL1, 0, 0, 0, 1), 0, 0, 0, CPU);

    PAL_setPalette(PAL2, shrimp.palette->data, CPU);
    Sprite* shrimpo = SPR_addSprite(&shrimp, 12, 12, TILE_ATTR(PAL2, TRUE, FALSE, FALSE));

    SPR_setPosition(shrimpo, 64, 64);

    while(TRUE)
    {
        SPR_update();
        SYS_doVBlankProcess();
    }

    return 0;
}
