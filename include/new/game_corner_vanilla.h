#ifndef GUARD_GC_VANILLA_H
#define GUARD_GC_VANILLA_H

// Vanilla BPRE functions/data missing from BPRE.ld and the template headers (addresses from pokefirered.sym).

#undef AddCoins
#define AddCoins                   ((bool8 (*)(u16))0x080D05A5)
#undef RemoveCoins
#define RemoveCoins                ((bool8 (*)(u16))0x080D05E5)
#undef GetCoins
#define GetCoins                   ((u16 (*)(void))0x080D0555)
#undef GetTextWindowPalette
#define GetTextWindowPalette       ((const u16 * (*)(u8))0x08150409)
#undef SetSpriteMatrixAnchor
#define SetSpriteMatrixAnchor      ((void (*)(struct Sprite *, s16, s16))0x08007FFD)
#undef LoadMenuMessageWindowGfx
#define LoadMenuMessageWindowGfx   ((void (*)(u8, u16, u8))0x0814FEAD)
#undef GiveMonToPlayer
#define GiveMonToPlayer            ((u8 (*)(struct Pokemon *))0x08040B15)
#undef GetBgTilemapBuffer
#define GetBgTilemapBuffer         ((void * (*)(u8))0x08002009)
#undef IsPlayerPartyAndPokemonStorageFull
#define IsPlayerPartyAndPokemonStorageFull ((bool8 (*)(void))0x08040F6D)
#undef ObjAffineSet
#define ObjAffineSet               ((void (*)(const void *, void *, s32, s32))0x081E3B7D)
#undef SetCoins
#define SetCoins                   ((void (*)(u16))0x080D057D)
#undef Menu_ProcessInput
#define Menu_ProcessInput          ((s8 (*)(void))0x0810F999)
#undef CreateWindowFromRect
#define CreateWindowFromRect       ((u8 (*)(u8, u8, u8, u8))0x0809D655)

#undef gSpecialVar_Result
#define gSpecialVar_Result         (*(vu16 *)0x020370D0)
#undef gSpecialVar_0x8004
#define gSpecialVar_0x8004         (*(vu16 *)0x020370C0)
#undef gSpecialVar_0x8005
#define gSpecialVar_0x8005         (*(vu16 *)0x020370C2)
#undef gSpecialVar_0x8006
#define gSpecialVar_0x8006         (*(vu16 *)0x020370C4)
#undef gSpecialVar_0x8007
#define gSpecialVar_0x8007         (*(vu16 *)0x020370C6)

#undef gPlttBufferUnfaded
#define gPlttBufferUnfaded         ((u16 *)0x020371F8)
#undef gPlttBufferFaded
#define gPlttBufferFaded           ((u16 *)0x020375F8)
#undef gTradeGba_Gfx
#define gTradeGba_Gfx              ((const u32 *)0x08EAEA80)
#undef gTradeGba2_Pal
#define gTradeGba2_Pal             ((const u16 *)0x08EAEA20)

#endif
