// Script entry points: `callnative <StartX>` then `waitstate`. The game runs as its own CB2 and resumes the script
// when it ends. See assembly/gc_scripts.s for ready-made scripts.
#include "../include/new/game_corner_compat.h"
#include "../include/new/gc_voltorbflip.h"

void GC_StartVoltorbFlip(void)
{
    gMain.savedCallback = CB2_ReturnToFieldContinueScript;
    SetMainCallback2(CB2_ShowVoltorbFlip);
    ScriptContext2_Enable();
}

// Game-select menu: setvar VAR_0x8004, <page 0-2>; callnative GC_ShowGameMenu; waitstate.
// VAR_RESULT = game id, 100 = "More...", 101 = "Back", 255 = cancelled (B).
static const u8 sLabel_0[] = { 0xD0, 0xC9, 0xC6, 0xCE, 0xC9, 0xCC, 0xBC, 0x00, 0xC0, 0xC6, 0xC3, 0xCA, 0xFF }; // VOLTORB FLIP
static const u8 sLabel_1[] = { 0xCD, 0xC8, 0xBB, 0xC5, 0xBF, 0xFF }; // SNAKE
static const u8 sLabel_2[] = { 0xC0, 0xC6, 0xBB, 0xCA, 0xCA, 0xD3, 0x00, 0xBC, 0xC3, 0xCC, 0xBE, 0xFF }; // FLAPPY BIRD
static const u8 sLabel_3[] = { 0xBC, 0xC6, 0xC9, 0xBD, 0xC5, 0x00, 0xCD, 0xCE, 0xBB, 0xBD, 0xC5, 0xBF, 0xCC, 0xFF }; // BLOCK STACKER
static const u8 sLabel_4[] = { 0xBC, 0xC6, 0xBB, 0xBD, 0xC5, 0xC4, 0xBB, 0xBD, 0xC5, 0xFF }; // BLACKJACK
static const u8 sLabel_5[] = { 0xBE, 0xBF, 0xCC, 0xBC, 0xD3, 0xFF }; // DERBY
static const u8 sLabel_6[] = { 0xCA, 0xC3, 0xC8, 0xBC, 0xBB, 0xC6, 0xC6, 0xF0, 0x00, 0xC7, 0xBF, 0xC9, 0xD1, 0xCE, 0xC2, 0xFF }; // PINBALL: MEOWTH
static const u8 sLabel_7[] = { 0xCA, 0xC3, 0xC8, 0xBC, 0xBB, 0xC6, 0xC6, 0xF0, 0x00, 0xBE, 0xC3, 0xC1, 0xC6, 0xBF, 0xCE, 0xCE, 0xFF }; // PINBALL: DIGLETT
static const u8 sLabel_8[] = { 0xCA, 0xC3, 0xC8, 0xBC, 0xBB, 0xC6, 0xC6, 0xF0, 0x00, 0xCD, 0xBF, 0xBF, 0xC6, 0xFF }; // PINBALL: SEEL
static const u8 sLabel_9[] = { 0xCA, 0xC3, 0xC8, 0xBC, 0xBB, 0xC6, 0xC6, 0xF0, 0x00, 0xC1, 0xBF, 0xC8, 0xC1, 0xBB, 0xCC, 0xFF }; // PINBALL: GENGAR
static const u8 sLabel_10[] = { 0xCA, 0xBB, 0xBD, 0xC2, 0xC3, 0xC8, 0xC5, 0xC9, 0xFF }; // PACHINKO
static const u8 sLabel_11[] = { 0xC1, 0xBB, 0xBD, 0xC2, 0xBB, 0xF0, 0x00, 0xBC, 0xBB, 0xCD, 0xC3, 0xBD, 0xFF }; // GACHA: BASIC
static const u8 sLabel_12[] = { 0xC1, 0xBB, 0xBD, 0xC2, 0xBB, 0xF0, 0x00, 0xC1, 0xCC, 0xBF, 0xBB, 0xCE, 0xFF }; // GACHA: GREAT
static const u8 sLabel_13[] = { 0xC1, 0xBB, 0xBD, 0xC2, 0xBB, 0xF0, 0x00, 0xCF, 0xC6, 0xCE, 0xCC, 0xBB, 0xFF }; // GACHA: ULTRA
static const u8 sLabel_14[] = { 0xC1, 0xBB, 0xBD, 0xC2, 0xBB, 0xF0, 0x00, 0xC7, 0xBB, 0xCD, 0xCE, 0xBF, 0xCC, 0xFF }; // GACHA: MASTER
static const u8 sLabel_100[] = { 0xC7, 0xC9, 0xCC, 0xBF, 0xAD, 0xAD, 0xAD, 0xFF }; // MORE...
static const u8 sLabel_101[] = { 0xBC, 0xBB, 0xBD, 0xC5, 0xFF }; // BACK

#define GC_MENU_MAX_ITEMS 7
#define GC_MENU_NEXT   100
#define GC_MENU_BACK   101

static const u8 sPageItems[3][GC_MENU_MAX_ITEMS] =
{
    { 0, 1, 2, 3, 4, 5, GC_MENU_NEXT },
    { 6, 7, 8, 9, 10, GC_MENU_NEXT, GC_MENU_BACK },
    { 11, 12, 13, 14, GC_MENU_BACK, 0xFF, 0xFF },
};
static const u8 sPageCount[3] = { 7, 7, 5 };

static const u8 *const sLabels[] =
{
    [0] = sLabel_0,
    [1] = sLabel_1,
    [2] = sLabel_2,
    [3] = sLabel_3,
    [4] = sLabel_4,
    [5] = sLabel_5,
    [6] = sLabel_6,
    [7] = sLabel_7,
    [8] = sLabel_8,
    [9] = sLabel_9,
    [10] = sLabel_10,
    [11] = sLabel_11,
    [12] = sLabel_12,
    [13] = sLabel_13,
    [14] = sLabel_14
};

static const u8 *GetItemLabel(u8 id)
{
    if (id == GC_MENU_NEXT) return sLabel_100;
    if (id == GC_MENU_BACK) return sLabel_101;
    return sLabels[id];
}

static void Task_GameMenu(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    s8 input = Menu_ProcessInput();

    if (input == -2)
        return;

    if (input == -1)
        gSpecialVar_Result = 0xFF;
    else
        gSpecialVar_Result = sPageItems[data[1]][input];

    ClearStdWindowAndFrame(data[0], TRUE);
    RemoveWindow(data[0]);
    DestroyTask(taskId);
    EnableBothScriptContexts();
}

void GC_ShowGameMenu(void)
{
    u8 i, page, winId, taskId;

    page = gSpecialVar_0x8004;
    if (page > 2)
        page = 0;

    winId = CreateWindowFromRect(1, 1, 16, sPageCount[page] * 2);
    DrawStdWindowFrame(winId, FALSE);
    for (i = 0; i < sPageCount[page]; i++)
        AddTextPrinterParameterized(winId, FONT_NORMAL, GetItemLabel(sPageItems[page][i]), 8, 1 + i * 16, TEXT_SKIP_DRAW, NULL);
    CopyWindowToVram(winId, COPYWIN_BOTH);
    Menu_InitCursor(winId, FONT_NORMAL, 0, 1, 16, sPageCount[page], 0);

    taskId = CreateTask(Task_GameMenu, 80);
    gTasks[taskId].data[0] = winId;
    gTasks[taskId].data[1] = page;
}
