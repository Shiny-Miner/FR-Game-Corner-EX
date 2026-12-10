#ifndef GUARD_GAME_CORNER_COMPAT_H
#define GUARD_GAME_CORNER_COMPAT_H

// Common includes and Emerald->FireRed compatibility layer; every game file starts with this include.

#include "../global.h"
#include "../malloc.h"
#include "../bg.h"
#include "../window.h"
#include "../text.h"
#include "../sprite.h"
#include "../task.h"
#include "../palette.h"
#include "../gpu_regs.h"
#include "../main.h"
#include "../sound.h"
#include "../string_util.h"
#include "../event_data.h"
#include "../overworld.h"
#include "../random.h"
#include "../decompress.h"
#include "../scanline_effect.h"
#include "../coins.h"
#include "../menu.h"
#include "../script.h"
#include "../constants/rgb.h"
#include "../constants/vars.h"
#include "Vanilla_functions.h"

#include "game_corner_expansion.h"
#include "game_corner_songs.h"
#include "game_corner_species.h"
#include "../pokemon.h"
#include "game_corner_vanilla.h"
#include "game_corner_games.h"

#ifndef TASK_NONE
#define TASK_NONE               0xFF
#endif
#ifndef TAG_NONE
#define TAG_NONE                0xFFFF
#endif
#define PLTT_SIZE_4BPP          0x20
#define BG_PLTT_ID(n)           ((n) * 16)
#define OBJ_PLTT_ID(n)          (256 + (n) * 16)
#define PALETTES_BG             0x0000FFFF
#define MAX_COIN_DIGITS         4
#define NO_ANCHOR               0x7FFF
// Same definition as the Emerald expansion (the hardware shape is really 64x32)
#define SPRITE_SIZE_64x16       ((ST_OAM_SIZE_3 << 2) | (ST_OAM_H_RECTANGLE))
// FireRed font ids; the narrow fonts fall back to the small font
#define FONT_SMALL              0
#define FONT_NORMAL             2
#define FONT_NARROW             0
#define FONT_SMALL_NARROW       0
#define FONT_SHORT              2
#define FONT_BOLD               7

#define FLAG_GET_SEEN           0
#define FLAG_GET_CAUGHT         1
#define FLAG_SET_SEEN           2
#define FLAG_SET_CAUGHT         3
#define FLAG_IS_CHAMPION        FLAG_SYS_GAME_CLEAR
// Temp var holding the species won from Gacha, for the script to name
#define VAR_TEMP_TRANSFERRED_SPECIES 0x4005
#ifndef MON_GIVEN_TO_PARTY
#define MON_GIVEN_TO_PARTY      0
#define MON_GIVEN_TO_PC         1
#define MON_CANT_GIVE           2
#endif
u16 __attribute__((long_call)) CreateMonPicSprite_HandleDeoxys(u16 species, u32 otId, u32 personality, bool8 isFrontPic, s16 x, s16 y, u8 paletteSlot, u16 paletteTag);
struct GCMonCoords { u8 size; u8 y_offset; };
extern const struct GCMonCoords gMonFrontPicCoords[];

// Silenced: gfx arrays passed to u8* fields (same bytes), and harmless warnings from the original code (unused
// parameters/tables, signed/unsigned loop compares, intentional fall-through, `-1 << 8`).
// -Wmisleading-indentation and -Wmaybe-uninitialized stay on because they found real bugs.
#pragma GCC diagnostic ignored "-Wincompatible-pointer-types"
#pragma GCC diagnostic ignored "-Wunused-parameter"
#pragma GCC diagnostic ignored "-Wunused-const-variable"
#pragma GCC diagnostic ignored "-Wunused-function"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"
#pragma GCC diagnostic ignored "-Wshift-negative-value"

#define LoadMessageBoxGfx               LoadMenuMessageWindowGfx
#define ScriptContext_Stop              ScriptContext1_Stop
#define ConvertUIntToDecimalStringN     ConvertIntToDecimalStringN
#define PlayCry_Normal                  PlayCry1
#define DecompressAndLoadBgGfxUsingHeap DecompressAndCopyTileDataToVram
#define DecompressDataWithHeaderWram    LZ77UnCompWram
#define DecompressDataWithHeaderVram    LZ77UnCompVram

void __attribute__((long_call)) PlayCry1(u16 species, s8 pan);
void __attribute__((long_call)) LoadUserWindowBorderGfx(u8 windowId, u16 destOffset, u8 palOffset);
void __attribute__((long_call)) ResetVramOamAndBgCntRegs(void);
extern const s16 gSineTable[];

// Emerald zeroes a new window's pixel buffer, FireRed doesn't, so new windows are cleared here.
extern struct Window gWindows[WINDOWS_MAX];

static inline u16 GC_AddWindow(const struct WindowTemplate *template)
{
    u16 id = AddWindow(template);

    if (id != 0xFF && gWindows[id].tileData != NULL)
        FillWindowPixelBuffer(id, PIXEL_FILL(0));
    return id;
}

static inline bool16 GC_InitWindows(const struct WindowTemplate *templates)
{
    u8 i;
    bool16 ok = InitWindows(templates);

    for (i = 0; i < WINDOWS_MAX; i++)
        if (gWindows[i].window.bg != 0xFF && gWindows[i].tileData != NULL)
            FillWindowPixelBuffer(i, PIXEL_FILL(0));
    return ok;
}
#define AddWindow   GC_AddWindow
#define InitWindows GC_InitWindows

static inline void ResetAllBgsCoordinates(void)
{
    u8 i;
    for (i = 0; i < 4; i++)
    {
        ChangeBgX(i, 0, 0);
        ChangeBgY(i, 0, 0);
    }
}

static inline u8 CountDigits(int value)
{
    u8 n = 1;
    if (value < 0) value = -value;
    while (value >= 10) { value /= 10; n++; }
    return n;
}

static inline s32 GetStringRightAlignXOffset(u8 fontId, const u8 *str, s32 totalWidth)
{
    return totalWidth - GetStringWidth(fontId, str, 0);
}

#endif // GUARD_GAME_CORNER_COMPAT_H
