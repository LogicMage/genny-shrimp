#include <genesis.h>

__attribute__((externally_visible))
const ROMHeader rom_header = {
#if (ENABLE_BANK_SWITCH != 0)
    "SEGA SSF        ",
#elif (MODULE_MEGAWIFI != 0)
    "SEGA MEGAWIFI   ",
#else
    "SEGA MEGA DRIVE ",
#endif
    "(C)HYPA OFFENSE ",
    "GENNY SHRIMP                                    ",
    "GENNY SHRIMP                                    ",
    "GM 00000000-00",
    0x000,
    "JD              ",
    0x00000000,
#if (ENABLE_BANK_SWITCH != 0)
    0x003FFFFF,
#else
    0x000FFFFF,
#endif
    0xE0FF0000,
    0xE0FFFFFF,
    "RA",
    0xF820,
    0x00200000,
    0x0020FFFF,
    "            ",
    "DEMONSTRATION PROGRAM                   ",
    "JUE             "
};

//build and run
//make && flatpak run com.retrodev.blastem out/rom.bin

//build resource bin & header
//java -jar /opt/toolchains/mars/m68k-elf/bin/rescomp.jar shrimp.res