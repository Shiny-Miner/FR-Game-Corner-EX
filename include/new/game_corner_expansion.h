#ifndef GUARD_GAME_CORNER_EXPANSION_H
#define GUARD_GAME_CORNER_EXPANSION_H

#include "../constants/vars.h"

// Credits won during a game; the script pays them out afterwards.
// VAR_TEMP_4 is cleared on map load, so pay out before leaving the map.
#define GAME_CORNER_VAR_WINNINGS        VAR_TEMP_4

#define GAME_CORNER_VAR_ID_CHECK        0

// Flappy Bird high score. 0 = don't save. These saved vars/flags are unused by vanilla FireRed.
#define FLAPPY_VAR_HIGH_SCORE           0x4029

// Derby: two saved flags and twelve saved vars.
#define DERBY_FLAG_NICKNAME             0x4A7
#define DERBY_FLAG_RESET                0x4A8
#define DERBY_VAR_RACER_NAME_1          0x408C
#define DERBY_VAR_RACER_NAME_2          0x408D
#define DERBY_VAR_RACER_NAME_3          0x408E
#define DERBY_VAR_RACER_NAME_4          0x408F
#define DERBY_VAR_RACER_NAME_5          0x4090
#define DERBY_VAR_RACER_NAME_6          0x4091
#define DERBY_VAR_RACER_1               0x4092
#define DERBY_VAR_RACER_2               0x4093
#define DERBY_VAR_RACER_3               0x4094
#define DERBY_VAR_RACER_4               0x4095
#define DERBY_VAR_RACER_5               0x4096
#define DERBY_VAR_RACER_6               0x4097

// Voltorb Flip level. 0 = every game starts at level 1; otherwise a free saved var that climbs after each win.
#define FLIP_VAR_LEVEL                  0

// The games keep their state pointers in a fixed RAM block (0xA0 bytes) because this template's linker.ld has no
// EWRAM section, so static variables can't hold state. Change GC_RAM_BASE if that address is used elsewhere.
#define GC_RAM_BASE                     0x0203FC00
#define GC_RAM_PTR(type, slot)          (*(type *)(GC_RAM_BASE + ((slot) * 4)))

#ifndef PALETTES_ALL
#define PALETTES_ALL                    0xFFFFFFFF
#endif
#ifndef TEXT_SKIP_DRAW
#define TEXT_SKIP_DRAW                  0xFF
#endif
#ifndef COPYWIN_BOTH
#define COPYWIN_BOTH                    3
#endif
#define VFLIP_FONT                      0   // FireRed's small font

#ifndef SE_SELECT
#define SE_SELECT                       5
#endif
#define SE_PIN                          21
#define SE_BALL                         23
#define SE_DEX_SCROLL                   101
#define SE_M_EXPLOSION                  171
#define MUS_OBTAIN_ITEM                 258

// Vanilla functions/data missing from BPRE.ld, bound to their BPRE addresses. Include after the vanilla headers.
void __attribute__((long_call)) TransferPlttBuffer(void);
#define WaitFanfare                       ((bool8 (*)(bool8))(0x08071C10 | 1))
#define FreeTempTileDataBuffersIfPossible ((bool8 (*)(void))(0x080F682C | 1))
#define gStandardMenuPalette              ((const u16 *)0x0841F408)

#endif // GUARD_GAME_CORNER_EXPANSION_H
