#include "../include/new/game_corner_compat.h"

//#include "game_corner_blackjack.h"

enum
{
    DERBY_STATE_INIT,
    DERBY_STATE_PROCESS_INPUT,
    DERBY_STATE_BET_2_START,
    DERBY_STATE_BET_2,
    DERBY_STATE_RACE_DELAY,
    DERBY_STATE_START_FADE,
    DERBY_STATE_FADEIN,
    DERBY_STATE_DELAY_2,
    DERBY_STATE_COUNTDOWN,
    DERBY_STATE_RACE_START,
    DERBY_STATE_RACE_MID,
    DERBY_STATE_FINAL_DELAY,
    DERBY_STATE_START_EXIT,
    DERBY_STATE_EXIT,
};

enum {
    SPR_CREDIT_DIG_1,
    SPR_CREDIT_DIG_10,
    SPR_CREDIT_DIG_100,
    SPR_CREDIT_DIG_1000,
};

enum {
    SPR_BET_DIG_1,
    SPR_BET_DIG_10,
    SPR_BET_DIG_100,
    SPR_BET_DIG_1000,
};

enum {
    SPR_POT_DIG_1,
    SPR_POT_DIG_10,
    SPR_POT_DIG_100,
    SPR_POT_DIG_1000,
};

enum {
    DERBY_RACER_1,
    DERBY_RACER_2,
    DERBY_RACER_3,
    DERBY_RACER_4,
    DERBY_RACER_5,
    DERBY_RACER_6,
    DERBY_RACER_COUNT,
};

enum {
    CONDITION_1_STAR,
    CONDITION_2_STAR,
    CONDITION_3_STAR,
    CONDITION_4_STAR,
    CONDITION_5_STAR,
};

enum {
    DERBY_SPECIES_PONYTA_1,
    DERBY_SPECIES_PONYTA_2,
    DERBY_SPECIES_PONYTA_3,
    DERBY_SPECIES_PONYTA_4,
    DERBY_SPECIES_PONYTA_5,
    DERBY_SPECIES_RATTATA,
    DERBY_SPECIES_RAPIDASH,
    DERBY_SPECIES_FEEBAS,
    DERBY_SPECIES_COUNT,
};

enum {
    BET_MULTIPLIER_NONE,
    BET_MULTIPLIER_1_1,
    BET_MULTIPLIER_1_2,
    BET_MULTIPLIER_1_3,
    BET_MULTIPLIER_1_5,
    BET_MULTIPLIER_2_0,
    BET_MULTIPLIER_3_0,
    BET_MULTIPLIER_JACKPOT,
};

#define DERBY_SPECIES_PONYTA_COUNT DERBY_SPECIES_RATTATA

#define SPR_CREDIT_DIGITS SPR_CREDIT_DIG_1
#define SPR_BET_DIGITS SPR_BET_DIG_1
#define SPR_POTENTIAL_DIGITS SPR_POT_DIG_1

#define MAX_SPRITES_CREDIT 4
#define MAX_SPRITES_BET 4
#define MAX_SPRITES_POTENTIAL 4

struct Derby {
    u8 state;
    u8 racerSpecies[DERBY_RACER_COUNT];
    u8 racerShiny[DERBY_RACER_COUNT];
    u8 racerCondition[DERBY_RACER_COUNT];
    u8 racerSpeciesSpriteId[DERBY_RACER_COUNT];
    u8 racerSpeedPay[DERBY_RACER_COUNT];
    s32 racerSpeedStart[DERBY_RACER_COUNT]; // speed x100
    s32 racerSpeedRace[DERBY_RACER_COUNT];   // speed x100
    u8 MenuPosition; // 0-5
    u8 exitToggle;
    u8 SpeciesNameSpriteId;
    u8 ConditionSpriteId;
    u8 PayoutSpriteId;
    u8 uiSpriteId;
    u8 Arrow1SpriteId;
    u8 Arrow2SpriteId;
    u8 CreditIconSpriteId[2];
    u8 CreditSpriteIds[MAX_SPRITES_CREDIT];
    u8 BetSpriteIds[MAX_SPRITES_BET];
    u8 PotentialSpriteIds[MAX_SPRITES_POTENTIAL];
    u8 Menu;
    u8 RacerSelected;
    u8 Swap1;
    u8 P10SpriteId;
    u32 Bet;
    u32 PotentialWin;
    u32 delay;
    u8 RacerSprite1;
    u8 RacerSprite2;
    u8 RacerSprite3;
    u8 RacerSprite4;
    u8 RacerSprite5;
    u8 RacerSprite6;
    u8 CursorSpriteId;
    u8 Timer;
    u8 Swap2;
    s16 CountdownX;
    s16 CountdownY;
    u8 CountdownSpriteId;
    u32 frames;
    u8 place1;
    u8 place2;
    u8 place3;
    u8 place4;
    u8 place5;
    u8 place6;
    u8 ClefSpriteId;
};    

#define sDerby GC_RAM_PTR(struct Derby *, 24)
#define sDerbyBgBuffer GC_RAM_PTR(u8 *, 25)

static void FadeToDerbyScreen(u8 taskId);
static void InitDerbyScreen(void);
static void DerbyVBlankCallback(void);

static const u8 sTestText[] = { 0xCE, 0xBF, 0xCD, 0xCE, 0xFF };

// BG Images/Tilemaps

// Betting Slip
extern const u32 gc_derby_betslip_bg_lzTiles[];
#define Derby_BG_Bet_Img gc_derby_betslip_bg_lzTiles
extern const u8 gc_derby_betslip_bg[632];
#define Derby_BG_Bet_Tilemap gc_derby_betslip_bg
extern const u16 gc_derby_bet_bg_palPal[16];
#define Derby_BG_Bet_Pal gc_derby_bet_bg_palPal

// Betting Slip 2
extern const u32 gc_derby_betslip_bg_2_lzTiles[];
#define Derby_BG_Bet_Img_2 gc_derby_betslip_bg_2_lzTiles
extern const u8 gc_derby_betslip_bg_2[632];
#define Derby_BG_Bet_Tilemap_2 gc_derby_betslip_bg_2
extern const u16 gc_derby_bet_bg_2_palPal[16];
#define Derby_BG_Bet_Pal_2 gc_derby_bet_bg_2_palPal

// Racetrack
extern const u32 gc_derby_race_bg_lzTiles[];
#define Derby_Race_Img gc_derby_race_bg_lzTiles
extern const u8 gc_derby_race_bg[240];
#define Derby_Race_Tilemap gc_derby_race_bg
extern const u16 gc_derby_racetrack_bg_palPal[16];
#define Derby_Race_Pal gc_derby_racetrack_bg_palPal

// Betting Menu Pokemon Sprites and Palettes

extern const u32 gc_pokemon_ponyta_anim_front_lzTiles[];
#define PonytaGFX gc_pokemon_ponyta_anim_front_lzTiles
extern const u16 gc_pokemon_ponyta_normal_palPal[16];
#define PonytaNormalPAL gc_pokemon_ponyta_normal_palPal
extern const u16 gc_pokemon_ponyta_shiny_palPal[16];
#define PonytaShinyPAL gc_pokemon_ponyta_shiny_palPal

extern const u32 gc_pokemon_rapidash_anim_front_lzTiles[];
#define RapidashGFX gc_pokemon_rapidash_anim_front_lzTiles
extern const u16 gc_pokemon_rapidash_normal_palPal[16];
#define RapidashNormalPAL gc_pokemon_rapidash_normal_palPal
extern const u16 gc_pokemon_rapidash_shiny_palPal[16];
#define RapidashShinyPAL gc_pokemon_rapidash_shiny_palPal

extern const u32 gc_pokemon_rattata_anim_front_lzTiles[];
#define RattataGFX gc_pokemon_rattata_anim_front_lzTiles
extern const u16 gc_pokemon_rattata_normal_palPal[16];
#define RattataNormalPAL gc_pokemon_rattata_normal_palPal
extern const u16 gc_pokemon_rattata_shiny_palPal[16];
#define RattataShinyPAL gc_pokemon_rattata_shiny_palPal

extern const u32 gc_pokemon_feebas_anim_front_lzTiles[];
#define FeebasGFX gc_pokemon_feebas_anim_front_lzTiles
extern const u16 gc_pokemon_feebas_normal_palPal[16];
#define FeebasNormalPAL gc_pokemon_feebas_normal_palPal
extern const u16 gc_pokemon_feebas_shiny_palPal[16];
#define FeebasShinyPAL gc_pokemon_feebas_shiny_palPal

// Betting Menu Text

// Pokemon Names

extern const u32 gc_derby_species_name_name_ponyta_lzTiles[];
#define Name_PonytaGFX gc_derby_species_name_name_ponyta_lzTiles
extern const u32 gc_derby_species_name_name_rapidash_lzTiles[];
#define Name_RapidashGFX gc_derby_species_name_name_rapidash_lzTiles
extern const u32 gc_derby_species_name_name_rattata_lzTiles[];
#define Name_RattataGFX gc_derby_species_name_name_rattata_lzTiles
extern const u32 gc_derby_species_name_name_feebas_lzTiles[];
#define Name_FeebasGFX gc_derby_species_name_name_feebas_lzTiles

extern const u16 gc_derby_bet_text_palPal[16];
#define TextPAL gc_derby_bet_text_palPal

// Conditions

extern const u32 gc_derby_condition_condition_1_lzTiles[];
#define Condition_1_GFX gc_derby_condition_condition_1_lzTiles
extern const u32 gc_derby_condition_condition_2_lzTiles[];
#define Condition_2_GFX gc_derby_condition_condition_2_lzTiles
extern const u32 gc_derby_condition_condition_3_lzTiles[];
#define Condition_3_GFX gc_derby_condition_condition_3_lzTiles
extern const u32 gc_derby_condition_condition_4_lzTiles[];
#define Condition_4_GFX gc_derby_condition_condition_4_lzTiles
extern const u32 gc_derby_condition_condition_5_lzTiles[];
#define Condition_5_GFX gc_derby_condition_condition_5_lzTiles

extern const u16 gc_derby_condition_palPal[16];
#define ConditionPAL gc_derby_condition_palPal

// Payout

extern const u32 gc_derby_payout_payout_1_lzTiles[];
#define Payout_1_GFX gc_derby_payout_payout_1_lzTiles
extern const u32 gc_derby_payout_payout_2_lzTiles[];
#define Payout_2_GFX gc_derby_payout_payout_2_lzTiles
extern const u32 gc_derby_payout_payout_3_lzTiles[];
#define Payout_3_GFX gc_derby_payout_payout_3_lzTiles
extern const u32 gc_derby_payout_payout_4_lzTiles[];
#define Payout_4_GFX gc_derby_payout_payout_4_lzTiles
extern const u32 gc_derby_payout_payout_5_lzTiles[];
#define Payout_5_GFX gc_derby_payout_payout_5_lzTiles
extern const u32 gc_derby_payout_payout_6_lzTiles[];
#define Payout_6_GFX gc_derby_payout_payout_6_lzTiles
extern const u32 gc_derby_payout_payout_7_lzTiles[];
#define Payout_7_GFX gc_derby_payout_payout_7_lzTiles

// UI

extern const u32 gc_derby_pokemon_ui_ui_1_lzTiles[];
#define UI_1_GFX gc_derby_pokemon_ui_ui_1_lzTiles
extern const u32 gc_derby_pokemon_ui_ui_2_lzTiles[];
#define UI_2_GFX gc_derby_pokemon_ui_ui_2_lzTiles
extern const u32 gc_derby_pokemon_ui_ui_3_lzTiles[];
#define UI_3_GFX gc_derby_pokemon_ui_ui_3_lzTiles
extern const u32 gc_derby_pokemon_ui_ui_4_lzTiles[];
#define UI_4_GFX gc_derby_pokemon_ui_ui_4_lzTiles
extern const u32 gc_derby_pokemon_ui_ui_5_lzTiles[];
#define UI_5_GFX gc_derby_pokemon_ui_ui_5_lzTiles
extern const u32 gc_derby_pokemon_ui_ui_6_lzTiles[];
#define UI_6_GFX gc_derby_pokemon_ui_ui_6_lzTiles

extern const u16 gc_derby_betmenu_interface_palPal[16];
#define BetMenuUIPAL gc_derby_betmenu_interface_palPal

// Arrows

extern const u32 gc_derby_arrow_1_lzTiles[];
#define Arrow_1_GFX gc_derby_arrow_1_lzTiles
extern const u32 gc_derby_arrow_2_lzTiles[];
#define Arrow_2_GFX gc_derby_arrow_2_lzTiles

// Credit Icon

extern const u32 gc_derby_credit_lzTiles[];
#define Credit_Icon_GFX gc_derby_credit_lzTiles
extern const u32 gc_derby_creditred_lzTiles[];
#define Credit_Red_Icon_GFX gc_derby_creditred_lzTiles
extern const u16 gc_derby_credit_palPal[16];
#define Credit_Icon_PAL gc_derby_credit_palPal

// Numbers

extern const u32 gc_derby_digits_lzTiles[];
#define Digits_Gfx gc_derby_digits_lzTiles
extern const u32 gc_derby_digits_2_lzTiles[];
#define Digits_2_Gfx gc_derby_digits_2_lzTiles
extern const u16 gc_derby_digits_palPal[16];
#define Digits_Pal gc_derby_digits_palPal

// P 10

extern const u32 gc_derby_10p_lzTiles[];
#define P10_GFX gc_derby_10p_lzTiles

// Pokemon OW Sprites

extern const u32 gc_derby_feebas_ow_lzTiles[];
#define Feebas_OW_GFX gc_derby_feebas_ow_lzTiles
extern const u32 gc_derby_ponyta_ow_lzTiles[];
#define Ponyta_OW_GFX gc_derby_ponyta_ow_lzTiles
extern const u32 gc_derby_rattata_ow_lzTiles[];
#define Rattata_OW_GFX gc_derby_rattata_ow_lzTiles
extern const u32 gc_derby_rapidash_ow_lzTiles[];
#define Rapidash_OW_GFX gc_derby_rapidash_ow_lzTiles

// Cursor

extern const u32 gc_derby_selection_lzTiles[];
#define Cursor_GFX gc_derby_selection_lzTiles
extern const u16 gc_derby_selection_palPal[16];
#define Cursor_PAL gc_derby_selection_palPal

// Countdown

extern const u32 gc_derby_countdown_countdown_3_lzTiles[];
#define Countdown_3_GFX gc_derby_countdown_countdown_3_lzTiles
extern const u32 gc_derby_countdown_countdown_2_lzTiles[];
#define Countdown_2_GFX gc_derby_countdown_countdown_2_lzTiles
extern const u32 gc_derby_countdown_countdown_1_lzTiles[];
#define Countdown_1_GFX gc_derby_countdown_countdown_1_lzTiles
extern const u32 gc_derby_countdown_go_lzTiles[];
#define Go_GFX gc_derby_countdown_go_lzTiles

extern const u16 gc_derby_countdown_countdown_palPal[16];
#define Countdown_PAL gc_derby_countdown_countdown_palPal

// Clefairy

extern const u32 gc_derby_clef_lzTiles[];
#define Clef_GFX gc_derby_clef_lzTiles
extern const u16 gc_derby_clef_palPal[16];
#define Clef_PAL gc_derby_clef_palPal

#define DERBY_BG_BASE 1
#define DERBY_MENUS 0

static const struct BgTemplate sDerbyBGtemplates[] = {
    {
       .bg = DERBY_BG_BASE,
       .charBaseIndex = 2,
       .mapBaseIndex = 31,
       .screenSize = 0,
       .paletteMode = 0,
       .priority = 3,
       .baseTile = 0
   },
   {
        .bg = DERBY_MENUS,
        .charBaseIndex = 0,
        .mapBaseIndex = 0x17,
        .screenSize = 0,
        .paletteMode = 0,
        .priority = 0,
        .baseTile = 0
    }
};

static const struct WindowTemplate sDerbyWinTemplates[] = {
    {
        .bg = DERBY_MENUS,
        .tilemapLeft = 6,
        .tilemapTop = 5,
        .width = 9,
        .height = 2,
        .paletteNum = 0xF,
        .baseBlock = 0x194,        
    },
    DUMMY_WIN_TEMPLATE,
};

#define GFX_BG_BETTING 1
#define GFX_BG_RACETRACK 2
#define GFX_PONYTA 3
#define GFX_RAPIDASH 4
#define GFX_RATTATA 5
#define GFX_FEEBAS 6
#define GFX_NAME_PONYTA 7
#define GFX_NAME_RATTATA 8
#define GFX_NAME_RAPIDASH 9
#define GFX_NAME_FEEBAS 10
#define GFX_CONDITION_1 11
#define GFX_CONDITION_2 12
#define GFX_CONDITION_3 13
#define GFX_CONDITION_4 14
#define GFX_CONDITION_5 15
#define GFX_PAYOUT_1 16
#define GFX_PAYOUT_2 17
#define GFX_PAYOUT_3 18
#define GFX_PAYOUT_4 19
#define GFX_PAYOUT_5 20
#define GFX_PAYOUT_6 21
#define GFX_PAYOUT_7 22
#define GFX_UI_1 23
#define GFX_UI_2 24
#define GFX_UI_3 25
#define GFX_UI_4 26
#define GFX_UI_5 27
#define GFX_UI_6 28
#define GFX_ARROW_1 29
#define GFX_ARROW_2 30
#define GFX_CREDIT_ICON 31
#define GFX_CREDIT_DIGITS 32
#define GFX_BET_DIGITS 33
#define GFX_CREDIT_ICON_RED 34
#define GFX_POTENTIAL_DIGITS 35
#define GFX_P10 36
#define GFX_PONYTA_OW 37
#define GFX_RATTATA_OW 38
#define GFX_RAPIDASH_OW 39
#define GFX_FEEBAS_OW 40
#define GFX_CURSOR 41
#define GFX_COUNTDOWN_3 42
#define GFX_COUNTDOWN_2 43
#define GFX_COUNTDOWN_1 44
#define GFX_GO 45
#define GFX_CLEFAIRY 46

#define PAL_BG_BETTING 1
#define PAL_BG_RACETRACK 2
#define PAL_PONYTA 3
#define PAL_PONYTA_SHINY 4
#define PAL_RAPIDASH 5
#define PAL_RAPIDASH_SHINY 6
#define PAL_RATTATA 7
#define PAL_RATTATA_SHINY 8
#define PAL_FEEBAS 9
#define PAL_FEEBAS_SHINY 10
#define PAL_BET_MENU_TEXT 11
#define PAL_CONDITION 12
#define PAL_UI 13
#define PAL_CREDIT_ICON 14
#define PAL_DIGITS 15
#define PAL_CURSOR 16
#define PAL_COUNTDOWN 17
#define PAL_CLEFAIRY 18

static const struct SpritePalette sSpritePalettes[] =
{
    { .data = Derby_BG_Bet_Pal,      .tag = PAL_BG_BETTING },
    { .data = PonytaNormalPAL,         .tag = PAL_PONYTA },
    { .data = PonytaShinyPAL,         .tag = PAL_PONYTA_SHINY },
    { .data = RapidashNormalPAL,     .tag = PAL_RAPIDASH },
    { .data = RapidashShinyPAL,         .tag = PAL_RAPIDASH_SHINY },
    { .data = RattataNormalPAL,         .tag = PAL_RATTATA },
    { .data = RattataShinyPAL,         .tag = PAL_RATTATA_SHINY },
    { .data = FeebasNormalPAL,         .tag = PAL_FEEBAS },
    { .data = FeebasShinyPAL,         .tag = PAL_FEEBAS_SHINY },
    { .data = TextPAL,                 .tag = PAL_BET_MENU_TEXT },
    { .data = ConditionPAL,             .tag = PAL_CONDITION },
    { .data = BetMenuUIPAL,             .tag = PAL_UI },
    { .data = Credit_Icon_PAL,         .tag = PAL_CREDIT_ICON },
    { .data = Digits_Pal,             .tag = PAL_DIGITS },
    { .data = Cursor_PAL,             .tag = PAL_CURSOR },
    { .data = Countdown_PAL,         .tag = PAL_COUNTDOWN },
    {}
};

extern const u16 gc_derby_ponyta_ow_lzPal[16];
extern const u16 gc_derby_ponyta_ow_shiny_palPal[16];
extern const u16 gc_derby_rapidash_ow_lzPal[16];
extern const u16 gc_derby_rapidash_ow_shiny_palPal[16];
extern const u16 gc_derby_rattata_ow_lzPal[16];
extern const u16 gc_derby_rattata_ow_shiny_palPal[16];
extern const u16 gc_derby_feebas_ow_lzPal[16];
extern const u16 gc_derby_feebas_ow_shiny_palPal[16];
static const struct SpritePalette sSpritePalettesRace[] =
{
    { .data = Derby_BG_Bet_Pal,      .tag = PAL_BG_BETTING },
    { .data = gc_derby_ponyta_ow_lzPal,         .tag = PAL_PONYTA },
    { .data = gc_derby_ponyta_ow_shiny_palPal,         .tag = PAL_PONYTA_SHINY },
    { .data = gc_derby_rapidash_ow_lzPal,     .tag = PAL_RAPIDASH },
    { .data = gc_derby_rapidash_ow_shiny_palPal,         .tag = PAL_RAPIDASH_SHINY },
    { .data = gc_derby_rattata_ow_lzPal,         .tag = PAL_RATTATA },
    { .data = gc_derby_rattata_ow_shiny_palPal,         .tag = PAL_RATTATA_SHINY },
    { .data = gc_derby_feebas_ow_lzPal,         .tag = PAL_FEEBAS },
    { .data = gc_derby_feebas_ow_shiny_palPal,         .tag = PAL_FEEBAS_SHINY },
    { .data = TextPAL,                 .tag = PAL_BET_MENU_TEXT },
    { .data = ConditionPAL,             .tag = PAL_CONDITION },
    { .data = BetMenuUIPAL,             .tag = PAL_UI },
    { .data = Credit_Icon_PAL,         .tag = PAL_CREDIT_ICON },
    { .data = Digits_Pal,             .tag = PAL_DIGITS },
    { .data = Cursor_PAL,             .tag = PAL_CURSOR },
    { .data = Countdown_PAL,         .tag = PAL_COUNTDOWN },
    {}
};

static const struct SpritePalette sSpritePalettes2[] =
{
    { .data = Clef_PAL,                 .tag = PAL_CLEFAIRY },
    {}
};

static const struct CompressedSpriteSheet sSpriteSheet_Clefairy =
{
    .data = Clef_GFX,
    .size = 0x1000,
    .tag = GFX_CLEFAIRY,
};

static const struct OamData sOamData_Clefairy =
{
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = ST_OAM_OBJ_NORMAL,
    .shape = SPRITE_SHAPE(64x32),
    .size = SPRITE_SIZE(64x32),
    .tileNum = 0,
    .priority = 0,
};

static const union AnimCmd sClefAnimCmd_0[] = 
{
    ANIMCMD_FRAME(0, 20),
    ANIMCMD_FRAME(32, 20),
    ANIMCMD_FRAME(64, 20),
    ANIMCMD_FRAME(96, 20),
    ANIMCMD_JUMP(0)         // Loop back to the first frame (Frame 0)
};

static const union AnimCmd *const sClefAnimCmds[] = {
    sClefAnimCmd_0,  // Looping animation
};

static const struct SpriteTemplate sSpriteTemplate_Clefairy =
{
    .tileTag = GFX_CLEFAIRY,
    .paletteTag = PAL_CLEFAIRY,
    .oam = &sOamData_Clefairy,
    .anims = sClefAnimCmds,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy,
};

static const struct CompressedSpriteSheet sSpriteSheet_Countdown_3 =
{
    .data = Countdown_3_GFX,
    .size = 0x800,
    .tag = GFX_COUNTDOWN_3,
};

static const struct OamData sOamData_Countdown =
{
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = ST_OAM_OBJ_NORMAL,
    .shape = SPRITE_SHAPE(64x64),
    .size = SPRITE_SIZE(64x64),
    .tileNum = 0,
    .priority = 0,
};

static const struct SpriteTemplate sSpriteTemplate_Countdown_3 =
{
    .tileTag = GFX_COUNTDOWN_3,
    .paletteTag = PAL_COUNTDOWN,
    .oam = &sOamData_Countdown,
    .anims = gDummySpriteAnimTable,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy,
};

static const struct CompressedSpriteSheet sSpriteSheet_Countdown_2 =
{
    .data = Countdown_2_GFX,
    .size = 0x800,
    .tag = GFX_COUNTDOWN_2,
};

static const struct SpriteTemplate sSpriteTemplate_Countdown_2 =
{
    .tileTag = GFX_COUNTDOWN_2,
    .paletteTag = PAL_COUNTDOWN,
    .oam = &sOamData_Countdown,
    .anims = gDummySpriteAnimTable,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy,
};

static const struct CompressedSpriteSheet sSpriteSheet_Countdown_1 =
{
    .data = Countdown_1_GFX,
    .size = 0x800,
    .tag = GFX_COUNTDOWN_1,
};

static const struct SpriteTemplate sSpriteTemplate_Countdown_1 =
{
    .tileTag = GFX_COUNTDOWN_1,
    .paletteTag = PAL_COUNTDOWN,
    .oam = &sOamData_Countdown,
    .anims = gDummySpriteAnimTable,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy,
};

static const struct CompressedSpriteSheet sSpriteSheet_Go =
{
    .data = Go_GFX,
    .size = 0x800,
    .tag = GFX_GO,
};

static const struct SpriteTemplate sSpriteTemplate_Go =
{
    .tileTag = GFX_GO,
    .paletteTag = PAL_COUNTDOWN,
    .oam = &sOamData_Countdown,
    .anims = gDummySpriteAnimTable,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy,
};

static const struct CompressedSpriteSheet sSpriteSheet_Ponyta_OW =
{
    .data = Ponyta_OW_GFX,
    .size = 0x600,
    .tag = GFX_PONYTA_OW,
};

static const struct OamData sOamData_Horse_OW =
{
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = ST_OAM_OBJ_NORMAL,
    .shape = SPRITE_SHAPE(32x32),
    .size = SPRITE_SIZE(32x32),
    .tileNum = 0,
    .priority = 0,
};

static const union AnimCmd sHorseAnimCmd_0[] = 
{
    ANIMCMD_FRAME(0, 20),
    ANIMCMD_END
};

static const union AnimCmd sHorseAnimCmd_1[] = 
{
    ANIMCMD_FRAME(0, 5),
    ANIMCMD_FRAME(16, 5),
    ANIMCMD_FRAME(32, 5),
    ANIMCMD_JUMP(0)         // Loop back to the first frame (Frame 0)
};

static const union AnimCmd *const sHorseAnimCmds[] = {
    sHorseAnimCmd_0,  
    sHorseAnimCmd_1,
};

static const struct SpriteTemplate sSpriteTemplate_Ponyta_OW_Normal =
{
    .tileTag = GFX_PONYTA_OW,
    .paletteTag = PAL_PONYTA,
    .oam = &sOamData_Horse_OW,
    .anims = sHorseAnimCmds,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy,
};

static const struct SpriteTemplate sSpriteTemplate_Ponyta_OW_Shiny =
{
    .tileTag = GFX_PONYTA_OW,
    .paletteTag = PAL_PONYTA_SHINY,
    .oam = &sOamData_Horse_OW,
    .anims = sHorseAnimCmds,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy,
};

static const struct CompressedSpriteSheet sSpriteSheet_Rapidash_OW =
{
    .data = Rapidash_OW_GFX,
    .size = 0x600,
    .tag = GFX_RAPIDASH_OW,
};

static const struct SpriteTemplate sSpriteTemplate_Rapidash_OW_Normal =
{
    .tileTag = GFX_RAPIDASH_OW,
    .paletteTag = PAL_RAPIDASH,
    .oam = &sOamData_Horse_OW,
    .anims = sHorseAnimCmds,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy,
};

static const struct SpriteTemplate sSpriteTemplate_Rapidash_OW_Shiny =
{
    .tileTag = GFX_RAPIDASH_OW,
    .paletteTag = PAL_RAPIDASH_SHINY,
    .oam = &sOamData_Horse_OW,
    .anims = sHorseAnimCmds,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy,
};

static const struct CompressedSpriteSheet sSpriteSheet_Rattata_OW =
{
    .data = Rattata_OW_GFX,
    .size = 0x200,
    .tag = GFX_RATTATA_OW,
};

static const struct OamData sOamData_RatFish_OW =
{
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = ST_OAM_OBJ_NORMAL,
    .shape = SPRITE_SHAPE(32x16),
    .size = SPRITE_SIZE(32x16),
    .tileNum = 0,
    .priority = 0,
};

static const union AnimCmd sRattataAnimCmd_0[] = 
{
    ANIMCMD_FRAME(0, 20),
    ANIMCMD_END
};

static const union AnimCmd sRattataAnimCmd_1[] = 
{
    ANIMCMD_FRAME(0, 5),
    ANIMCMD_FRAME(8, 5),
    ANIMCMD_JUMP(0)         // Loop back to the first frame (Frame 0)
};

static const union AnimCmd *const sRattataAnimCmds[] = {
    sRattataAnimCmd_0,  
    sRattataAnimCmd_1,
};

static const struct SpriteTemplate sSpriteTemplate_Rattata_OW_Normal =
{
    .tileTag = GFX_RATTATA_OW,
    .paletteTag = PAL_RATTATA,
    .oam = &sOamData_RatFish_OW,
    .anims = sRattataAnimCmds,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy,
};

static const struct SpriteTemplate sSpriteTemplate_Rattata_OW_Shiny =
{
    .tileTag = GFX_RATTATA_OW,
    .paletteTag = PAL_RATTATA_SHINY,
    .oam = &sOamData_RatFish_OW,
    .anims = sRattataAnimCmds,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy,
};

static const struct CompressedSpriteSheet sSpriteSheet_Feebas_OW =
{
    .data = Feebas_OW_GFX,
    .size = 0x200,
    .tag = GFX_FEEBAS_OW,
};

static const union AnimCmd sFeebasAnimCmd_0[] = 
{
    ANIMCMD_FRAME(0, 20),
    ANIMCMD_FRAME(8, 20),
    ANIMCMD_JUMP(0)         // Loop back to the first frame (Frame 0)
};

static const union AnimCmd *const sFeebasAnimCmds[] = {
    sFeebasAnimCmd_0,  // Looping animation
};

static const struct SpriteTemplate sSpriteTemplate_Feebas_OW_Normal =
{
    .tileTag = GFX_FEEBAS_OW,
    .paletteTag = PAL_FEEBAS,
    .oam = &sOamData_RatFish_OW,
    .anims = sFeebasAnimCmds,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy,
};

static const struct SpriteTemplate sSpriteTemplate_Feebas_OW_Shiny =
{
    .tileTag = GFX_FEEBAS_OW,
    .paletteTag = PAL_FEEBAS_SHINY,
    .oam = &sOamData_RatFish_OW,
    .anims = sFeebasAnimCmds,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy,
};

static const struct CompressedSpriteSheet sSpriteSheets_CreditsInterface[] =
{
    {
        .data = Digits_Gfx,
        .size = 0x280,
        .tag = GFX_CREDIT_DIGITS
    },
    {}
};

static const struct OamData sOam_CreditDigit =
{
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = ST_OAM_OBJ_NORMAL,
    .shape = SPRITE_SHAPE(8x16),
    .size = SPRITE_SIZE(8x16),
    .priority = 2,
};

static const struct SpriteTemplate sSpriteTemplate_CreditDigit =
{
    .tileTag = GFX_CREDIT_DIGITS,
    .paletteTag = PAL_DIGITS,
    .oam = &sOam_CreditDigit,
    .anims = gDummySpriteAnimTable,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy
};

static const struct CompressedSpriteSheet sSpriteSheets_BetInterface =
{
    .data = Digits_2_Gfx,
    .size = 0x280,
    .tag = GFX_BET_DIGITS
};

static const struct SpriteTemplate sSpriteTemplate_BetDigit =
{
    .tileTag = GFX_BET_DIGITS,
    .paletteTag = PAL_DIGITS,
    .oam = &sOam_CreditDigit,
    .anims = gDummySpriteAnimTable,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy
};

static const struct CompressedSpriteSheet sSpriteSheets_PotentialInterface =
{
    .data = Digits_2_Gfx,
    .size = 0x280,
    .tag = GFX_POTENTIAL_DIGITS
};

static const struct SpriteTemplate sSpriteTemplate_PotentialDigit =
{
    .tileTag = GFX_POTENTIAL_DIGITS,
    .paletteTag = PAL_DIGITS,
    .oam = &sOam_CreditDigit,
    .anims = gDummySpriteAnimTable,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy
};

static const struct CompressedSpriteSheet sSpriteSheet_P10 =
{
    .data = P10_GFX,
    .size = 0x200,
    .tag = GFX_P10,
};

static const struct OamData sOamData_P10 =
{
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = ST_OAM_OBJ_NORMAL,
    .shape = SPRITE_SHAPE(32x16),
    .size = SPRITE_SIZE(32x16),
    .tileNum = 0,
    .priority = 0,
};

static const union AnimCmd sP10AnimCmd_0[] = 
{
    ANIMCMD_FRAME(0, 20),
    ANIMCMD_FRAME(8, 20),
    ANIMCMD_JUMP(0)         // Loop back to the first frame (Frame 0)
};

static const union AnimCmd *const sP10AnimCmds[] = {
    sP10AnimCmd_0,  // Looping animation
};

static const struct SpriteTemplate sSpriteTemplate_P10 =
{
    .tileTag = GFX_P10,
    .paletteTag = PAL_DIGITS,
    .oam = &sOamData_P10,
    .anims = sP10AnimCmds,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy,
};

static const struct CompressedSpriteSheet sSpriteSheet_Credit_Icon =
{
    .data = Credit_Icon_GFX,
    .size = 0x80,
    .tag = GFX_CREDIT_ICON,
};

static const struct CompressedSpriteSheet sSpriteSheet_Credit_Icon_Red =
{
    .data = Credit_Red_Icon_GFX,
    .size = 0x80,
    .tag = GFX_CREDIT_ICON_RED,
};

static const struct OamData sOamData_Credit_Icon =
{
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = ST_OAM_OBJ_NORMAL,
    .shape = SPRITE_SHAPE(32x8),
    .size = SPRITE_SIZE(32x8),
    .tileNum = 0,
    .priority = 0,
};

static const struct SpriteTemplate sSpriteTemplate_Credit_Icon =
{
    .tileTag = GFX_CREDIT_ICON,
    .paletteTag = PAL_CREDIT_ICON,
    .oam = &sOamData_Credit_Icon,
    .anims = gDummySpriteAnimTable,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy,
};

static const struct SpriteTemplate sSpriteTemplate_Credit_Icon_Red =
{
    .tileTag = GFX_CREDIT_ICON_RED,
    .paletteTag = PAL_CREDIT_ICON,
    .oam = &sOamData_Credit_Icon,
    .anims = gDummySpriteAnimTable,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy,
};

static const struct CompressedSpriteSheet sSpriteSheet_Name_Ponyta =
{
    .data = Name_PonytaGFX,
    .size = 0x400,
    .tag = GFX_NAME_PONYTA,
};

static const struct OamData sOamData_Menu_Data =
{
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = ST_OAM_OBJ_NORMAL,
    .shape = SPRITE_SHAPE(64x32),
    .size = SPRITE_SIZE(64x32),
    .tileNum = 0,
    .priority = 0,
};

static const struct OamData sOamData_MenuShort_Data =
{
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = ST_OAM_OBJ_NORMAL,
    .shape = SPRITE_SHAPE(32x32),
    .size = SPRITE_SIZE(32x32),
    .tileNum = 0,
    .priority = 0,
};

static const struct SpriteTemplate sSpriteTemplate_Name_Ponyta =
{
    .tileTag = GFX_NAME_PONYTA,
    .paletteTag = PAL_BET_MENU_TEXT,
    .oam = &sOamData_Menu_Data,
    .anims = gDummySpriteAnimTable,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy,
};

static const struct CompressedSpriteSheet sSpriteSheet_Name_Rapidash =
{
    .data = Name_RapidashGFX,
    .size = 0x400,
    .tag = GFX_NAME_RAPIDASH,
};

static const struct SpriteTemplate sSpriteTemplate_Name_Rapidash =
{
    .tileTag = GFX_NAME_RAPIDASH,
    .paletteTag = PAL_BET_MENU_TEXT,
    .oam = &sOamData_Menu_Data,
    .anims = gDummySpriteAnimTable,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy,
};

static const struct CompressedSpriteSheet sSpriteSheet_Name_Rattata =
{
    .data = Name_RattataGFX,
    .size = 0x400,
    .tag = GFX_NAME_RATTATA,
};

static const struct SpriteTemplate sSpriteTemplate_Name_Rattata =
{
    .tileTag = GFX_NAME_RATTATA,
    .paletteTag = PAL_BET_MENU_TEXT,
    .oam = &sOamData_Menu_Data,
    .anims = gDummySpriteAnimTable,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy,
};

static const struct CompressedSpriteSheet sSpriteSheet_Name_Feebas =
{
    .data = Name_FeebasGFX,
    .size = 0x400,
    .tag = GFX_NAME_FEEBAS,
};

static const struct SpriteTemplate sSpriteTemplate_Name_Feebas =
{
    .tileTag = GFX_NAME_FEEBAS,
    .paletteTag = PAL_BET_MENU_TEXT,
    .oam = &sOamData_Menu_Data,
    .anims = gDummySpriteAnimTable,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy,
};

static const struct CompressedSpriteSheet sSpriteSheet_Payout_1 =
{
    .data = Payout_1_GFX,
    .size = 0x200,
    .tag = GFX_PAYOUT_1,
};

static const struct SpriteTemplate sSpriteTemplate_Payout_1 =
{
    .tileTag = GFX_PAYOUT_1,
    .paletteTag = PAL_BET_MENU_TEXT,
    .oam = &sOamData_MenuShort_Data,
    .anims = gDummySpriteAnimTable,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy,
};

static const struct CompressedSpriteSheet sSpriteSheet_Payout_2 =
{
    .data = Payout_2_GFX,
    .size = 0x200,
    .tag = GFX_PAYOUT_2,
};

static const struct SpriteTemplate sSpriteTemplate_Payout_2 =
{
    .tileTag = GFX_PAYOUT_2,
    .paletteTag = PAL_BET_MENU_TEXT,
    .oam = &sOamData_MenuShort_Data,
    .anims = gDummySpriteAnimTable,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy,
};

static const struct CompressedSpriteSheet sSpriteSheet_Payout_3 =
{
    .data = Payout_3_GFX,
    .size = 0x200,
    .tag = GFX_PAYOUT_3,
};

static const struct SpriteTemplate sSpriteTemplate_Payout_3 =
{
    .tileTag = GFX_PAYOUT_3,
    .paletteTag = PAL_BET_MENU_TEXT,
    .oam = &sOamData_MenuShort_Data,
    .anims = gDummySpriteAnimTable,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy,
};

static const struct CompressedSpriteSheet sSpriteSheet_Payout_4 =
{
    .data = Payout_4_GFX,
    .size = 0x200,
    .tag = GFX_PAYOUT_4,
};

static const struct SpriteTemplate sSpriteTemplate_Payout_4 =
{
    .tileTag = GFX_PAYOUT_4,
    .paletteTag = PAL_BET_MENU_TEXT,
    .oam = &sOamData_MenuShort_Data,
    .anims = gDummySpriteAnimTable,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy,
};

static const struct CompressedSpriteSheet sSpriteSheet_Payout_5 =
{
    .data = Payout_5_GFX,
    .size = 0x200,
    .tag = GFX_PAYOUT_5,
};

static const struct SpriteTemplate sSpriteTemplate_Payout_5 =
{
    .tileTag = GFX_PAYOUT_5,
    .paletteTag = PAL_BET_MENU_TEXT,
    .oam = &sOamData_MenuShort_Data,
    .anims = gDummySpriteAnimTable,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy,
};

static const struct CompressedSpriteSheet sSpriteSheet_Payout_6 =
{
    .data = Payout_6_GFX,
    .size = 0x200,
    .tag = GFX_PAYOUT_6,
};

static const struct SpriteTemplate sSpriteTemplate_Payout_6 =
{
    .tileTag = GFX_PAYOUT_6,
    .paletteTag = PAL_BET_MENU_TEXT,
    .oam = &sOamData_MenuShort_Data,
    .anims = gDummySpriteAnimTable,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy,
};

static const struct CompressedSpriteSheet sSpriteSheet_Payout_7 =
{
    .data = Payout_7_GFX,
    .size = 0x400,
    .tag = GFX_PAYOUT_7,
};

static const struct SpriteTemplate sSpriteTemplate_Payout_7 =
{
    .tileTag = GFX_PAYOUT_7,
    .paletteTag = PAL_BET_MENU_TEXT,
    .oam = &sOamData_Menu_Data,
    .anims = gDummySpriteAnimTable,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy,
};

static const struct CompressedSpriteSheet sSpriteSheet_UI_1 =
{
    .data = UI_1_GFX,
    .size = 0x400,
    .tag = GFX_UI_1,
};

static const struct SpriteTemplate sSpriteTemplate_UI_1 =
{
    .tileTag = GFX_UI_1,
    .paletteTag = PAL_UI,
    .oam = &sOamData_Menu_Data,
    .anims = gDummySpriteAnimTable,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy,
};

static const struct CompressedSpriteSheet sSpriteSheet_UI_2 =
{
    .data = UI_2_GFX,
    .size = 0x400,
    .tag = GFX_UI_2,
};

static const struct SpriteTemplate sSpriteTemplate_UI_2 =
{
    .tileTag = GFX_UI_2,
    .paletteTag = PAL_UI,
    .oam = &sOamData_Menu_Data,
    .anims = gDummySpriteAnimTable,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy,
};

static const struct CompressedSpriteSheet sSpriteSheet_UI_3 =
{
    .data = UI_3_GFX,
    .size = 0x400,
    .tag = GFX_UI_3,
};

static const struct SpriteTemplate sSpriteTemplate_UI_3 =
{
    .tileTag = GFX_UI_3,
    .paletteTag = PAL_UI,
    .oam = &sOamData_Menu_Data,
    .anims = gDummySpriteAnimTable,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy,
};

static const struct CompressedSpriteSheet sSpriteSheet_UI_4 =
{
    .data = UI_4_GFX,
    .size = 0x400,
    .tag = GFX_UI_4,
};

static const struct SpriteTemplate sSpriteTemplate_UI_4 =
{
    .tileTag = GFX_UI_4,
    .paletteTag = PAL_UI,
    .oam = &sOamData_Menu_Data,
    .anims = gDummySpriteAnimTable,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy,
};

static const struct CompressedSpriteSheet sSpriteSheet_UI_5 =
{
    .data = UI_5_GFX,
    .size = 0x400,
    .tag = GFX_UI_5,
};

static const struct SpriteTemplate sSpriteTemplate_UI_5 =
{
    .tileTag = GFX_UI_5,
    .paletteTag = PAL_UI,
    .oam = &sOamData_Menu_Data,
    .anims = gDummySpriteAnimTable,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy,
};

static const struct CompressedSpriteSheet sSpriteSheet_UI_6 =
{
    .data = UI_6_GFX,
    .size = 0x400,
    .tag = GFX_UI_6,
};

static const struct SpriteTemplate sSpriteTemplate_UI_6 =
{
    .tileTag = GFX_UI_6,
    .paletteTag = PAL_UI,
    .oam = &sOamData_Menu_Data,
    .anims = gDummySpriteAnimTable,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy,
};

static const struct CompressedSpriteSheet sSpriteSheet_Arrow_1 =
{
    .data = Arrow_1_GFX,
    .size = 0x100,
    .tag = GFX_ARROW_1,
};

static const struct OamData sOamData_Arrows =
{
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = ST_OAM_OBJ_NORMAL,
    .shape = SPRITE_SHAPE(16x16),
    .size = SPRITE_SIZE(16x16),
    .tileNum = 0,
    .priority = 0,
};

static const union AnimCmd sArrowAnimCmd_0[] = 
{
    ANIMCMD_FRAME(0, 20),
    ANIMCMD_FRAME(4, 20),
    ANIMCMD_JUMP(0)         // Loop back to the first frame (Frame 0)
};

static const union AnimCmd *const sArrowAnimCmds[] = {
    sArrowAnimCmd_0,  // Looping animation
};

static const struct SpriteTemplate sSpriteTemplate_Arrow_1 =
{
    .tileTag = GFX_ARROW_1,
    .paletteTag = PAL_UI,
    .oam = &sOamData_Arrows,
    .anims = sArrowAnimCmds,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy,
};

static const struct CompressedSpriteSheet sSpriteSheet_Arrow_2 =
{
    .data = Arrow_2_GFX,
    .size = 0x100,
    .tag = GFX_ARROW_2,
};

static const struct SpriteTemplate sSpriteTemplate_Arrow_2 =
{
    .tileTag = GFX_ARROW_2,
    .paletteTag = PAL_UI,
    .oam = &sOamData_Arrows,
    .anims = sArrowAnimCmds,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy,
};

static const struct CompressedSpriteSheet sSpriteSheet_Cursor =
{
    .data = Cursor_GFX,
    .size = 0x100,
    .tag = GFX_CURSOR,
};

static const struct SpriteTemplate sSpriteTemplate_Cursor =
{
    .tileTag = GFX_CURSOR,
    .paletteTag = PAL_CURSOR,
    .oam = &sOamData_Arrows,
    .anims = sArrowAnimCmds,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy,
};

static const struct CompressedSpriteSheet sSpriteSheet_Condition_1 =
{
    .data = Condition_1_GFX,
    .size = 0x400,
    .tag = GFX_CONDITION_1,
};

static const struct SpriteTemplate sSpriteTemplate_Condition_1 =
{
    .tileTag = GFX_CONDITION_1,
    .paletteTag = PAL_CONDITION,
    .oam = &sOamData_Menu_Data,
    .anims = gDummySpriteAnimTable,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy,
};

static const struct CompressedSpriteSheet sSpriteSheet_Condition_2 =
{
    .data = Condition_2_GFX,
    .size = 0x400,
    .tag = GFX_CONDITION_2,
};

static const struct SpriteTemplate sSpriteTemplate_Condition_2 =
{
    .tileTag = GFX_CONDITION_2,
    .paletteTag = PAL_CONDITION,
    .oam = &sOamData_Menu_Data,
    .anims = gDummySpriteAnimTable,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy,
};

static const struct CompressedSpriteSheet sSpriteSheet_Condition_3 =
{
    .data = Condition_3_GFX,
    .size = 0x400,
    .tag = GFX_CONDITION_3,
};

static const struct SpriteTemplate sSpriteTemplate_Condition_3 =
{
    .tileTag = GFX_CONDITION_3,
    .paletteTag = PAL_CONDITION,
    .oam = &sOamData_Menu_Data,
    .anims = gDummySpriteAnimTable,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy,
};

static const struct CompressedSpriteSheet sSpriteSheet_Condition_4 =
{
    .data = Condition_4_GFX,
    .size = 0x400,
    .tag = GFX_CONDITION_4,
};

static const struct SpriteTemplate sSpriteTemplate_Condition_4 =
{
    .tileTag = GFX_CONDITION_4,
    .paletteTag = PAL_CONDITION,
    .oam = &sOamData_Menu_Data,
    .anims = gDummySpriteAnimTable,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy,
};

static const struct CompressedSpriteSheet sSpriteSheet_Condition_5 =
{
    .data = Condition_5_GFX,
    .size = 0x400,
    .tag = GFX_CONDITION_5,
};

static const struct SpriteTemplate sSpriteTemplate_Condition_5 =
{
    .tileTag = GFX_CONDITION_5,
    .paletteTag = PAL_CONDITION,
    .oam = &sOamData_Menu_Data,
    .anims = gDummySpriteAnimTable,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy,
};

static const struct CompressedSpriteSheet sSpriteSheet_Ponyta =
{
    .data = PonytaGFX,
    .size = 0x800,
    .tag = GFX_PONYTA,
};

static const struct OamData sOamData_Pokemon =
{
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = ST_OAM_OBJ_NORMAL,
    .shape = SPRITE_SHAPE(64x64),
    .size = SPRITE_SIZE(64x64),
    .tileNum = 0,
    .priority = 0,
};

static const struct SpriteTemplate sSpriteTemplate_PonytaNormal =
{
    .tileTag = GFX_PONYTA,
    .paletteTag = PAL_PONYTA,
    .oam = &sOamData_Pokemon,
    .anims = gDummySpriteAnimTable,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy,
};

static const struct SpriteTemplate sSpriteTemplate_PonytaShiny =
{
    .tileTag = GFX_PONYTA,
    .paletteTag = PAL_PONYTA_SHINY,
    .oam = &sOamData_Pokemon,
    .anims = gDummySpriteAnimTable,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy,
};

static const struct CompressedSpriteSheet sSpriteSheet_Rapidash =
{
    .data = RapidashGFX,
    .size = 0x800,
    .tag = GFX_RAPIDASH,
};

static const struct SpriteTemplate sSpriteTemplate_RapidashNormal =
{
    .tileTag = GFX_RAPIDASH,
    .paletteTag = PAL_RAPIDASH,
    .oam = &sOamData_Pokemon,
    .anims = gDummySpriteAnimTable,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy,
};

static const struct SpriteTemplate sSpriteTemplate_RapidashShiny =
{
    .tileTag = GFX_RAPIDASH,
    .paletteTag = PAL_RAPIDASH_SHINY,
    .oam = &sOamData_Pokemon,
    .anims = gDummySpriteAnimTable,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy,
};

static const struct CompressedSpriteSheet sSpriteSheet_Rattata =
{
    .data = RattataGFX,
    .size = 0x800,
    .tag = GFX_RATTATA,
};

static const struct SpriteTemplate sSpriteTemplate_RattataNormal =
{
    .tileTag = GFX_RATTATA,
    .paletteTag = PAL_RATTATA,
    .oam = &sOamData_Pokemon,
    .anims = gDummySpriteAnimTable,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy,
};

static const struct SpriteTemplate sSpriteTemplate_RattataShiny =
{
    .tileTag = GFX_RATTATA,
    .paletteTag = PAL_RATTATA_SHINY,
    .oam = &sOamData_Pokemon,
    .anims = gDummySpriteAnimTable,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy,
};

static const struct CompressedSpriteSheet sSpriteSheet_Feebas =
{
    .data = FeebasGFX,
    .size = 0x800,
    .tag = GFX_FEEBAS,
};

static const struct SpriteTemplate sSpriteTemplate_FeebasNormal =
{
    .tileTag = GFX_FEEBAS,
    .paletteTag = PAL_FEEBAS,
    .oam = &sOamData_Pokemon,
    .anims = gDummySpriteAnimTable,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy,
};

static const struct SpriteTemplate sSpriteTemplate_FeebasShiny =
{
    .tileTag = GFX_FEEBAS,
    .paletteTag = PAL_FEEBAS_SHINY,
    .oam = &sOamData_Pokemon,
    .anims = gDummySpriteAnimTable,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy,
};

void StartDerby(void)
{
    sDerby = AllocZeroed(sizeof(struct Derby));
    sDerbyBgBuffer = AllocZeroed(BG_SCREEN_SIZE);
    CreateTask(FadeToDerbyScreen, 0);
}

typedef struct  {
    int SpeciesId; // 0-4 Ponyta, 5 Rattata, 6 Rapidash, 7 Feebas
    u8 StartSpeed;
    u8 RaceSpeed;
} RaceSpeeds;

static const RaceSpeeds RaceSpeedsValues[] =
{
    {DERBY_SPECIES_PONYTA_1, 4, 5}, // Ponyta 1
    {DERBY_SPECIES_PONYTA_2, 3, 5}, // Ponyta 2
    {DERBY_SPECIES_PONYTA_3, 5, 4}, // Ponyta 3
    {DERBY_SPECIES_PONYTA_4, 5, 5}, // Ponyta 4
    {DERBY_SPECIES_PONYTA_5, 3, 6}, // Ponyta 5
    {DERBY_SPECIES_RATTATA, 5, 4}, // Rattata
    {DERBY_SPECIES_RAPIDASH, 4, 7}, // Rapidash
    {DERBY_SPECIES_FEEBAS, 0, 0}, // Feebas
};

typedef struct  {
    int ID;
    u8 NameString[16];
} RattataNames;

static const RattataNames RattataNamesValues[] = {
    {0, { 0xCC, 0xBF, 0xCF, 0xBC, 0xBF, 0xC8, 0xFF }},
    {1, { 0xCD, 0xCA, 0xBF, 0xBF, 0xBE, 0xCD, 0xCE, 0xBF, 0xCC, 0xFF }},
    {2, { 0xCD, 0xCB, 0xCF, 0xBF, 0xBB, 0xC5, 0xD3, 0xFF }},
    {3, { 0xBE, 0xBB, 0xCD, 0xC2, 0xFF }},
    {4, { 0xCD, 0xBD, 0xCF, 0xCC, 0xCC, 0xC3, 0xBF, 0xCC, 0xFF }},
    {5, { 0xBD, 0xC2, 0xBB, 0xCD, 0xBF, 0xFF }},
    {6, { 0xBC, 0xCC, 0xC3, 0xBB, 0xC8, 0xFF }},
    {7, { 0xCE, 0xBB, 0xC3, 0xC6, 0xCD, 0xCA, 0xC3, 0xC8, 0xFF }},
    {8, { 0xD1, 0xC2, 0xC3, 0xCD, 0xC5, 0xBF, 0xCC, 0xCD, 0xFF }},
    {9, { 0xCC, 0xCF, 0xCD, 0xC2, 0xFF }},
    {10, { 0xD4, 0xC9, 0xC9, 0xC7, 0xBF, 0xCC, 0xFF }},
    {11, { 0xD4, 0xC9, 0xC9, 0xC7, 0xC3, 0xBF, 0xFF }},
    {12, { 0xC4, 0xC9, 0xBF, 0xD3, 0xB4, 0xCD, 0x00, 0xCC, 0xBB, 0xCE, 0xCE, 0xBB, 0xCE, 0xBB, 0xFF }},
    {13, { 0xCC, 0xBB, 0xCE, 0xC8, 0xBB, 0xBE, 0xC9, 0xFF }},
    {14, { 0xCC, 0xBB, 0xCE, 0xC3, 0xBD, 0xBB, 0xCE, 0xC9, 0xCC, 0xFF }},
    {15, { 0xCC, 0xBB, 0xCE, 0xCE, 0xD3, 0xFF }},
    {16, { 0xC8, 0xD3, 0xC9, 0xC3, 0xC8, 0xC5, 0xFF }},
    {17, { 0xCC, 0xBB, 0xCE, 0xCD, 0xCF, 0xCA, 0xCC, 0xBF, 0xC7, 0xBF, 0xFF }},
    {18, { 0xCC, 0xBF, 0xC7, 0xD3, 0xFF }},
    {19, { 0xCC, 0xBB, 0xCE, 0xCC, 0xC9, 0xC8, 0xFF }},
    {20, { 0xBF, 0xC6, 0x00, 0xCC, 0xBB, 0xCE, 0xCE, 0xC9, 0xFF }},
    {21, { 0xCE, 0xCF, 0xCC, 0xBC, 0xC9, 0xFF }},
    {22, { 0xCC, 0xBB, 0xCE, 0xCE, 0xC2, 0xBF, 0xD1, 0xFF }},
    {23, { 0xCC, 0xBB, 0xCE, 0xCE, 0xBF, 0xCF, 0xCD, 0xFF }},
    {24, { 0xCC, 0xBB, 0xCE, 0xCE, 0xC3, 0xC8, 0xBB, 0xFF }},
    {25, { 0xCC, 0xBB, 0xCE, 0xBB, 0xBC, 0xBF, 0xC6, 0xC6, 0xBB, 0xFF }},
    {26, { 0xCC, 0xBB, 0xCE, 0xCE, 0xC9, 0xC8, 0xC3, 0xC9, 0xFF }},
    {27, { 0xCC, 0xBB, 0xCE, 0xC0, 0xC9, 0xCC, 0xBE, 0xFF }},
    {28, { 0xD1, 0xC3, 0xCD, 0xBD, 0xC9, 0xC8, 0xCD, 0xC3, 0xC8, 0xFF }},
    {29, { 0xCD, 0xCE, 0xBF, 0xD0, 0xBF, 0xFF }},
    {30, { 0xCC, 0xBB, 0xCE, 0xBB, 0xC6, 0xC3, 0xBF, 0xFF }},
    {31, { 0xCC, 0xBB, 0xCE, 0xBB, 0xC6, 0xC3, 0xBB, 0xFF }},
    {32, { 0xCC, 0xBB, 0xCE, 0xBB, 0xC6, 0xC3, 0xC8, 0xBB, 0xFF }},
    {33, { 0xCC, 0xBB, 0xCE, 0xC3, 0xC1, 0xBB, 0xC3, 0xC6, 0xFF }},
    {34, { 0xCC, 0xBB, 0xCE, 0xBB, 0xCD, 0xC2, 0xBB, 0xFF }},
    {35, { 0xC7, 0xCC, 0xAD, 0x00, 0xBE, 0xC3, 0xCC, 0xCE, 0xD3, 0xFF }},
    {36, { 0xCC, 0xBB, 0xCE, 0xC3, 0xC6, 0xBE, 0xBB, 0xFF }},
    {37, { 0xCC, 0xBB, 0xCE, 0xCC, 0xC3, 0xBD, 0xC3, 0xBB, 0xFF }},
    {38, { 0xCC, 0xBB, 0xCE, 0xCC, 0xC3, 0xBD, 0xC5, 0xFF }},
    {39, { 0xCC, 0xBB, 0xCE, 0xC3, 0xCD, 0xC9, 0xC8, 0xFF }},
    {40, { 0xCC, 0xBB, 0xCE, 0xBB, 0xCE, 0xC2, 0xBB, 0xC8, 0xFF }},
    {41, { 0xCC, 0xBB, 0xCE, 0xC9, 0xCA, 0xC2, 0xBF, 0xCC, 0xFF }},
    {42, { 0xCC, 0xBB, 0xCE, 0xCD, 0xC9, 0xC8, 0xFF }},
    {43, { 0xBD, 0xC2, 0xBF, 0xBF, 0xCD, 0xBF, 0xCC, 0xFF }},
    {44, { 0xCD, 0xCB, 0xCF, 0xC3, 0xCC, 0xBC, 0xD3, 0xFF }},
    {45, { 0xBC, 0xCF, 0xBD, 0xC5, 0xD3, 0xFF }},
    {46, { 0xBD, 0xC2, 0xC9, 0xC7, 0xCA, 0xD3, 0xFF }},
    {47, { 0xCD, 0xBD, 0xBB, 0xBC, 0xBC, 0xD3, 0xFF }},
    {48, { 0xC2, 0xBB, 0xC7, 0xBF, 0xC6, 0xC3, 0xC8, 0xFF }},
    {49, { 0xBD, 0xC2, 0xCF, 0xBC, 0xBC, 0xCD, 0xFF }},
    {50, { 0xBD, 0xC2, 0xBF, 0xBE, 0xBE, 0xBB, 0xCC, 0xFF }},
    {51, { 0xCA, 0xC3, 0xCA, 0xFF }},
    {52, { 0xCD, 0xCB, 0xCF, 0xBF, 0xBB, 0xC5, 0xBF, 0xCC, 0xFF }},
};

typedef struct  {
    int ID;
    u8 NameString[16];
} PonytaNames;

static const PonytaNames PonytaNamesValues[] = {
    {0, { 0xBB, 0xC3, 0xCC, 0x00, 0xBC, 0xC3, 0xCD, 0xBD, 0xCF, 0xC3, 0xCE, 0xFF }},
    {1, { 0xC7, 0xCC, 0xAD, 0x00, 0xD1, 0xC3, 0xC8, 0xC5, 0xD3, 0xFF }},
    {2, { 0xC0, 0xC6, 0xBB, 0xC7, 0xBF, 0xC0, 0xCF, 0xCC, 0xD3, 0xFF }},
    {3, { 0xCE, 0xCC, 0xC9, 0xCE, 0xFF }},
    {4, { 0xBC, 0xCF, 0xCC, 0xC8, 0xC9, 0xCF, 0xCE, 0xFF }},
    {5, { 0xCD, 0xCE, 0xCC, 0xC3, 0xBE, 0xBF, 0xCC, 0xFF }},
    {6, { 0xCC, 0xCF, 0xBC, 0xD3, 0xFF }},
    {7, { 0xCD, 0xCE, 0xCF, 0xBE, 0x00, 0xC7, 0xCF, 0xC0, 0xC0, 0xC3, 0xC8, 0xFF }},
    {8, { 0xC0, 0xC3, 0xBF, 0xCC, 0xD3, 0xBE, 0xBB, 0xCD, 0xC2, 0xFF }},
    {9, { 0xC7, 0xC9, 0xC9, 0xC8, 0x00, 0xCC, 0xC9, 0xBD, 0xC5, 0xCD, 0xFF }},
    {10, { 0xD1, 0xC3, 0xC6, 0xBE, 0xC0, 0xC3, 0xCC, 0xBF, 0xFF }},
    {11, { 0xC0, 0xC3, 0xCC, 0xBF, 0xCD, 0xCA, 0xC3, 0xC8, 0xFF }},
    {12, { 0xBD, 0xC2, 0xBB, 0xC7, 0xCA, 0xFF }},
    {13, { 0xCA, 0xC9, 0xC7, 0xCA, 0xC9, 0xC7, 0xFF }},
    {14, { 0xCA, 0xC3, 0xCA, 0xCA, 0xC3, 0xC8, 0xFF }},
    {15, { 0xBE, 0xBB, 0xC8, 0xBE, 0xBF, 0xC6, 0xC3, 0xC9, 0xC8, 0xFF }},
    {16, { 0xBD, 0xC3, 0xC8, 0xC8, 0xBB, 0xC7, 0xC9, 0xC8, 0xFF }},
    {17, { 0xCD, 0xCE, 0xBB, 0xCC, 0xBE, 0xCF, 0xCD, 0xCE, 0xFF }},
    {18, { 0xC2, 0xC9, 0xCE, 0x00, 0xCD, 0xCE, 0xCC, 0xBF, 0xBB, 0xC5, 0xFF }},
    {19, { 0xBD, 0xC9, 0xC6, 0xCE, 0xFF }},
    {20, { 0xC2, 0xC9, 0xCA, 0xBF, 0xFF }},
    {21, { 0xC6, 0xCF, 0xBD, 0xC5, 0xD3, 0xFF }},
    {22, { 0xC4, 0xBB, 0xBD, 0xC5, 0xCA, 0xC9, 0xCE, 0xFF }},
    {23, { 0xBC, 0xC3, 0xC1, 0xBC, 0xCF, 0xBD, 0xC5, 0xCD, 0xFF }},
    {24, { 0xBD, 0xC2, 0xBB, 0xBD, 0xC2, 0xC3, 0xC8, 0xC1, 0xFF }},
    {25, { 0xCA, 0xC9, 0xC8, 0xD3, 0x00, 0xCD, 0xC9, 0xCA, 0xCC, 0xBB, 0xC8, 0xC9, 0xFF }},
    {26, { 0xC2, 0xC9, 0xCE, 0xBC, 0xBF, 0xCE, 0xFF }},
    {27, { 0xCE, 0xBB, 0xCA, 0xC9, 0xC8, 0xBF, 0xFF }},
    {28, { 0xC6, 0xC3, 0xC6, 0x00, 0xCD, 0xCA, 0xBF, 0xBF, 0xBE, 0xD3, 0xFF }},
    {29, { 0xC6, 0xBF, 0xC9, 0xC8, 0xC3, 0xBF, 0xFF }},
    {30, { 0xCC, 0xC3, 0xCD, 0xC5, 0xC3, 0xCE, 0xBB, 0xC6, 0xC6, 0xFF }},
    {31, { 0xC0, 0xBB, 0xCD, 0xCE, 0xC0, 0xC3, 0xCC, 0xBF, 0xFF }},
    {32, { 0xC6, 0xCF, 0xBD, 0xC5, 0xD3, 0xBE, 0xBB, 0xCD, 0xC2, 0xFF }},
    {33, { 0xC2, 0xC9, 0xCE, 0x00, 0xC1, 0xC6, 0xCF, 0xBF, 0xFF }},
    {34, { 0xC0, 0xC6, 0xC3, 0xBD, 0xC5, 0xBF, 0xCC, 0xFF }},
    {35, { 0xBC, 0xCC, 0xBF, 0xBB, 0xBE, 0xD1, 0xC3, 0xC8, 0xC8, 0xBF, 0xCC, 0xFF }},
    {36, { 0xC6, 0xCF, 0xBD, 0xC5, 0xD3, 0x00, 0xBD, 0xC2, 0xBB, 0xCC, 0xC7, 0xFF }},
    {37, { 0xC1, 0xC9, 0xC6, 0xBE, 0xBF, 0xC8, 0x00, 0xCC, 0xCF, 0xC8, 0xFF }},
    {38, { 0xCD, 0xBD, 0xBB, 0xCC, 0xC6, 0xBF, 0xCE, 0xFF }},
    {39, { 0xBE, 0xD3, 0xC8, 0xBB, 0xC7, 0xC3, 0xCE, 0xBF, 0xFF }},
    {40, { 0xCD, 0xCF, 0xC8, 0xCD, 0xBF, 0xCE, 0xFF }},
    {41, { 0xC9, 0xC8, 0x00, 0xCE, 0xC2, 0xBF, 0x00, 0xBE, 0xC9, 0xCE, 0xFF }},
    {42, { 0xC0, 0xBB, 0xCD, 0xCE, 0xC0, 0xC9, 0xCC, 0xCE, 0xCF, 0xC8, 0xBF, 0xFF }},
    {43, { 0xCD, 0xCE, 0xBF, 0xBB, 0xBE, 0xD3, 0xCD, 0xCE, 0xCC, 0xC3, 0xBE, 0xBF, 0xFF }},
    {44, { 0xC7, 0xBB, 0xCC, 0xCD, 0xBD, 0xBB, 0xCA, 0xC9, 0xC8, 0xBF, 0xFF }},
    {45, { 0xC2, 0xC9, 0xC8, 0xCD, 0xBF, 0xFF }},
    {46, { 0xC2, 0xBF, 0xCC, 0xC9, 0xFF }},
    {47, { 0xC1, 0xC9, 0xC6, 0xBE, 0xBF, 0xC8, 0x00, 0xC2, 0xC9, 0xCA, 0xBF, 0xFF }},
    {48, { 0xCC, 0xBB, 0xCA, 0xC3, 0xBE, 0xBB, 0xCD, 0xC2, 0xFF }},
    {49, { 0xC0, 0xC6, 0xBB, 0xCD, 0xC2, 0xC0, 0xC3, 0xCC, 0xBF, 0xFF }},
    {50, { 0xBD, 0xCC, 0xC9, 0xD1, 0xC8, 0x00, 0xC4, 0xBF, 0xD1, 0xBF, 0xC6, 0xFF }},
    {51, { 0xD1, 0xC2, 0xC3, 0xC8, 0xC8, 0xBF, 0xD3, 0xFF }},
    {52, { 0xC7, 0xBB, 0xC4, 0xBF, 0xCD, 0xCE, 0xD3, 0xFF }},
};

typedef struct  {
    int ID;
    u8 NameString[16];
} RapidashNames;

static const RapidashNames RapidashNamesValues[] = {
    {0, { 0xCD, 0xBD, 0xC9, 0xCC, 0xBD, 0xC2, 0xBF, 0xCC, 0xFF }},
    {1, { 0xCC, 0xBF, 0xBE, 0x00, 0xBD, 0xC9, 0xC7, 0xBF, 0xCE, 0xFF }},
    {2, { 0xCC, 0xBB, 0xC1, 0xC3, 0xC8, 0xC1, 0xC0, 0xC3, 0xCC, 0xBF, 0xFF }},
    {3, { 0xC9, 0xC8, 0xAE, 0xBB, 0xAE, 0xCC, 0xC9, 0xC6, 0xC6, 0xBB, 0xFF }},
    {4, { 0xCE, 0xCC, 0xC3, 0xC6, 0xC6, 0xC3, 0xC9, 0xC8, 0xBB, 0xC3, 0xCC, 0xBF, 0xFF }},
    {5, { 0xC2, 0xC9, 0xCE, 0x00, 0xCA, 0xCF, 0xCC, 0xCD, 0xCF, 0xC3, 0xCE, 0xFF }},
    {6, { 0xBC, 0xCF, 0xCC, 0xC8, 0xC3, 0xC8, 0xC1, 0x00, 0xC1, 0xC6, 0xC9, 0xCC, 0xD3, 0xFF }},
    {7, { 0xBB, 0xCA, 0xC9, 0xC6, 0xC6, 0xC9, 0xFF }},
    {8, { 0xBC, 0xC3, 0xC1, 0x00, 0xC2, 0xC9, 0xC8, 0xCD, 0xBF, 0xFF }},
    {9, { 0xC1, 0xCC, 0xBF, 0xBB, 0xCD, 0xBF, 0x00, 0xC0, 0xC3, 0xCC, 0xBF, 0xFF }},
    {10, { 0xD1, 0xC3, 0xC6, 0xBE, 0x00, 0xBC, 0xC6, 0xBB, 0xD4, 0xBF, 0xFF }},
    {11, { 0xCC, 0xBF, 0xBE, 0x00, 0xC0, 0xC9, 0xCC, 0xCE, 0xCF, 0xC8, 0xBF, 0xFF }},
    {12, { 0xBD, 0xCC, 0xC3, 0xC7, 0xCD, 0xC9, 0xC8, 0xFF }},
    {13, { 0xD0, 0xC3, 0xBD, 0xCE, 0xC9, 0xCC, 0xD3, 0xFF }},
    {14, { 0xCA, 0xC9, 0xC8, 0xD3, 0xCE, 0xBB, 0xFF }},
    {15, { 0xC0, 0xC3, 0xCC, 0xBF, 0xBC, 0xBB, 0xC6, 0xC6, 0xFF }},
    {16, { 0xBC, 0xC6, 0xBB, 0xCD, 0xCE, 0x00, 0xBC, 0xCF, 0xCC, 0xC8, 0xFF }},
    {17, { 0xC0, 0xC6, 0xBB, 0xC7, 0xBF, 0xD3, 0xFF }},
    {18, { 0xCD, 0xCA, 0xBB, 0xCC, 0xC5, 0xC6, 0xBF, 0xFF }},
    {19, { 0xBE, 0xBB, 0xCA, 0xC3, 0xCC, 0xBB, 0xCD, 0xC2, 0xFF }},
    {20, { 0xBC, 0xCF, 0xCC, 0xC8, 0xCE, 0xC9, 0xCF, 0xCE, 0xFF }},
    {21, { 0xC7, 0xC3, 0xCD, 0xC0, 0xC3, 0xCC, 0xBF, 0xFF }},
    {22, { 0xC2, 0xCF, 0xC0, 0xC0, 0xC8, 0xB4, 0xCA, 0xCF, 0xC0, 0xC0, 0xFF }},
    {23, { 0xC2, 0xBF, 0xBB, 0xCE, 0xBD, 0xCC, 0xBB, 0xCD, 0xC2, 0xFF }},
    {24, { 0xC0, 0xC3, 0xCE, 0xD3, 0xC0, 0xC3, 0xC0, 0xCE, 0xD3, 0xFF }},
    {25, { 0xBD, 0xC9, 0xC7, 0xBF, 0xCE, 0xFF }},
    {26, { 0xCD, 0xCF, 0xC8, 0xCD, 0xC2, 0xC3, 0xC8, 0xBF, 0xFF }},
    {27, { 0xC1, 0xC9, 0xC6, 0xBE, 0xBF, 0xC8, 0xC1, 0xBB, 0xC6, 0xC6, 0xC9, 0xCA, 0xFF }},
    {28, { 0xC1, 0xC9, 0xC6, 0xBE, 0xC7, 0xC3, 0xC8, 0xBF, 0xFF }},
    {29, { 0xCA, 0xBF, 0xC1, 0xBB, 0xCD, 0xCF, 0xCD, 0xFF }},
    {30, { 0xD2, 0x00, 0xCD, 0xCA, 0xBF, 0xBF, 0xBE, 0xFF }},
    {31, { 0xD1, 0xC3, 0xCD, 0xC2, 0xFF }},
    {32, { 0xBC, 0xC3, 0xC1, 0x00, 0xC4, 0xBB, 0xC7, 0xBF, 0xCD, 0xFF }},
    {33, { 0xD0, 0xBF, 0xC6, 0xD0, 0xBF, 0xCE, 0x00, 0xBD, 0xCC, 0xC9, 0xD1, 0xC8, 0xFF }},
    {34, { 0xC6, 0xCF, 0xBD, 0xC5, 0xD3, 0x00, 0xCD, 0xCE, 0xCC, 0xC3, 0xC5, 0xBF, 0xFF }},
    {35, { 0xCC, 0xBF, 0xBE, 0x00, 0xBC, 0xCF, 0xC6, 0xC6, 0xBF, 0xCE, 0xFF }},
    {36, { 0xBC, 0xC6, 0xBB, 0xD4, 0xC3, 0xC8, 0xC1, 0x00, 0xCD, 0xCE, 0xBB, 0xCC, 0xFF }},
    {37, { 0xC2, 0xC9, 0xC9, 0xC0, 0xFF }},
    {38, { 0xBC, 0xCF, 0xCC, 0xC8, 0xC3, 0xC8, 0xC1, 0x00, 0xCD, 0xC5, 0xD3, 0xFF }},
    {39, { 0xC3, 0xCC, 0xC9, 0xC8, 0x00, 0xD1, 0xC3, 0xC6, 0xC6, 0xFF }},
    {40, { 0xBF, 0xC7, 0xBC, 0xBF, 0xCC, 0x00, 0xBE, 0xBB, 0xD1, 0xC8, 0xFF }},
    {41, { 0xC8, 0xC9, 0xBC, 0xC6, 0xBF, 0x00, 0xD0, 0xC3, 0xBD, 0xCE, 0xC9, 0xCC, 0xD3, 0xFF }},
    {42, { 0xC1, 0xC9, 0xC6, 0xBE, 0xCC, 0xCF, 0xCD, 0xC2, 0xFF }},
    {43, { 0xBC, 0xBF, 0xBF, 0xC0, 0xFF }},
    {44, { 0xBC, 0xC9, 0xC4, 0xBB, 0xBD, 0xC5, 0xFF }},
    {45, { 0xCD, 0xBD, 0xBB, 0xCC, 0xC6, 0xBF, 0xCE, 0x00, 0xD1, 0xC3, 0xC8, 0xBE, 0xFF }},
    {46, { 0xBC, 0xC9, 0xCD, 0xCD, 0xFF }},
    {47, { 0xBC, 0xCF, 0xCE, 0xCE, 0xBF, 0xCC, 0xFF }},
    {48, { 0xCA, 0xC9, 0xCC, 0xC5, 0xBD, 0xC2, 0xC9, 0xCA, 0xFF }},
    {49, { 0xC2, 0xC9, 0xCE, 0x00, 0xCA, 0xBB, 0xC8, 0xCE, 0xCD, 0xFF }},
    {50, { 0xCA, 0xC9, 0xCE, 0x00, 0xCC, 0xC9, 0xBB, 0xCD, 0xCE, 0xFF }},
    {51, { 0xCA, 0xBB, 0xCA, 0xCC, 0xC3, 0xC5, 0xBB, 0xFF }},
    {52, { 0xBF, 0xCA, 0xC9, 0xC8, 0xBB, 0xFF }},
};

typedef struct  {
    int ID;
    u8 NameString[16];
} FeebasNames;

static const FeebasNames FeebasNamesValues[] = {
    {0, { 0xC0, 0xC3, 0xCD, 0xC5, 0xFF }},
    {1, { 0xBC, 0xC3, 0xC8, 0xC1, 0xC6, 0xBF, 0xFF }},
    {2, { 0xBF, 0xBF, 0xC6, 0x00, 0xC7, 0xBD, 0xC8, 0xBF, 0xBB, 0xC6, 0xFF }},
    {3, { 0xBC, 0xBB, 0xCD, 0xCD, 0xC3, 0xC8, 0xC1, 0xBB, 0xFF }},
    {4, { 0xBC, 0xBF, 0xBF, 0xC0, 0xBB, 0xCD, 0xFF }},
    {5, { 0xCD, 0xC5, 0xC3, 0xCA, 0xCA, 0xBF, 0xCC, 0xFF }},
    {6, { 0xBC, 0xC9, 0xC8, 0xBF, 0xCD, 0xFF }},
    {7, { 0xC5, 0xBF, 0xC6, 0xCA, 0xCD, 0xCE, 0xBF, 0xCC, 0xFF }},
    {8, { 0xC6, 0xC9, 0xC9, 0xCA, 0xBE, 0xBF, 0xC6, 0xC9, 0xC9, 0xCA, 0xFF }},
    {9, { 0xC0, 0xC3, 0xC8, 0xC8, 0xFF }},
    {10, { 0xCE, 0xCC, 0xC9, 0xCF, 0xCE, 0x00, 0xCE, 0xCC, 0xC9, 0xCF, 0xBC, 0xC6, 0xBF, 0xFF }},
    {11, { 0xCE, 0xC2, 0xCC, 0xC9, 0xCE, 0xCE, 0xC6, 0xBF, 0xFF }},
    {12, { 0xCD, 0xCE, 0xC3, 0xC8, 0xC5, 0xD3, 0xFF }},
    {13, { 0xC7, 0xBB, 0xC8, 0xC9, 0xD1, 0xBB, 0xCC, 0xFF }},
    {14, { 0xC8, 0xBF, 0xCA, 0xCE, 0xCF, 0xC8, 0xBF, 0xFF }},
    {15, { 0xC7, 0xC3, 0xCC, 0xBB, 0xC5, 0xC6, 0xBF, 0x00, 0xBC, 0xAD, 0xFF }},
    {16, { 0xC0, 0xC3, 0xCD, 0xC2, 0xFF }},
    {17, { 0xC0, 0xCC, 0xBF, 0xBE, 0xBE, 0xC3, 0x00, 0xC0, 0xC3, 0xCD, 0xC2, 0xFF }},
    {18, { 0xCD, 0xD1, 0xC3, 0xC7, 0xC7, 0xD3, 0x00, 0xC7, 0xBD, 0xC0, 0xC6, 0xC9, 0xCA, 0xFF }},
    {19, { 0xCD, 0xC9, 0xC1, 0xC1, 0xD3, 0xFF }},
    {20, { 0xD1, 0xC3, 0xC1, 0xC1, 0xC6, 0xD3, 0xFF }},
    {21, { 0xC1, 0xCF, 0xCA, 0xCA, 0xD3, 0xFF }},
    {22, { 0xD1, 0xBB, 0xCE, 0xBF, 0xCC, 0xC6, 0xC9, 0xC1, 0xFF }},
    {23, { 0xC0, 0xC6, 0xC9, 0xCF, 0xC8, 0xBE, 0xBF, 0xCC, 0xFF }},
    {24, { 0xCE, 0xC2, 0xBF, 0x00, 0xBE, 0xCC, 0xC3, 0xCA, 0xFF }},
    {25, { 0xD1, 0xC3, 0xC1, 0xC1, 0xC6, 0xBF, 0xCD, 0xFF }},
    {26, { 0xBC, 0xC9, 0xC9, 0xC1, 0xBF, 0xCC, 0xC0, 0xC3, 0xCD, 0xC2, 0xFF }},
    {27, { 0xCE, 0xC2, 0xBF, 0x00, 0xBC, 0xC6, 0xC9, 0xBC, 0xFF }},
    {28, { 0xBE, 0xCC, 0xC3, 0xCA, 0xBE, 0xCC, 0xC9, 0xCA, 0xFF }},
    {29, { 0xC0, 0xBF, 0xBF, 0xBC, 0xCF, 0xCD, 0xFF }},
    {30, { 0xBC, 0xC3, 0xC1, 0x00, 0xC2, 0xC9, 0xCD, 0xCD, 0xFF }},
    {31, { 0xCD, 0xCA, 0xC6, 0xC3, 0xCD, 0xC2, 0xD3, 0xFF }},
    {32, { 0xBC, 0xC6, 0xC9, 0xC9, 0xCA, 0xFF }},
    {33, { 0xC0, 0xC6, 0xC9, 0xCA, 0xCD, 0xCE, 0xBF, 0xCC, 0xFF }},
    {34, { 0xD1, 0xBF, 0xCE, 0x00, 0xCE, 0xC9, 0xD1, 0xBF, 0xC6, 0xFF }},
    {35, { 0xBE, 0xC3, 0xCD, 0xBB, 0xCD, 0xCE, 0xBF, 0xCC, 0xFF }},
    {36, { 0xC7, 0xCC, 0xAD, 0x00, 0xC0, 0xC3, 0xBB, 0xCD, 0xBD, 0xC9, 0xFF }},
    {37, { 0xCD, 0xCA, 0xC6, 0xC9, 0xC9, 0xCD, 0xC2, 0xFF }},
    {38, { 0xCD, 0xC5, 0xC3, 0xBE, 0xC9, 0xC9, 0xCD, 0xC2, 0xFF }},
    {39, { 0xBC, 0xBF, 0xC6, 0xC6, 0xD3, 0xC0, 0xC6, 0xC9, 0xCA, 0x00, 0xBC, 0xC9, 0xBC, 0xFF }},
    {40, { 0xC1, 0xCF, 0xCC, 0xC1, 0xC6, 0xBF, 0xCD, 0xFF }},
    {41, { 0xD1, 0xC3, 0xBC, 0xBC, 0xC6, 0xBF, 0xFF }},
    {42, { 0xC8, 0xC9, 0xCE, 0xCD, 0xC9, 0xC0, 0xBB, 0xCD, 0xCE, 0xFF }},
    {43, { 0xBC, 0xC6, 0xC9, 0xC9, 0xCA, 0xC7, 0xBD, 0xCD, 0xCA, 0xC6, 0xBB, 0xCD, 0xC2, 0xFF }},
    {44, { 0xD1, 0xBF, 0xCE, 0x00, 0xCD, 0xC2, 0xBB, 0xC7, 0xBF, 0xFF }},
    {45, { 0xC8, 0xC9, 0xC9, 0xBE, 0xC6, 0xBF, 0xFF }},
    {46, { 0xC7, 0xBF, 0xBB, 0xCE, 0xC6, 0xC9, 0xBB, 0xC0, 0xFF }},
    {47, { 0xCE, 0xC2, 0xBF, 0xBC, 0xC3, 0xC1, 0xCD, 0xCA, 0xC6, 0xBB, 0xCD, 0xC2, 0xFF }},
    {48, { 0xBD, 0xBB, 0xC8, 0xC8, 0xC9, 0xC8, 0xBC, 0xBB, 0xC6, 0xC6, 0xFF }},
    {49, { 0xC1, 0xC6, 0xCF, 0xBC, 0xC1, 0xC6, 0xCF, 0xBC, 0xFF }},
    {50, { 0xC0, 0xC6, 0xC9, 0xCA, 0xCD, 0xCE, 0xBB, 0xCC, 0xFF }},
    {51, { 0xCA, 0xCF, 0xBE, 0xBE, 0xC6, 0xBF, 0xC2, 0xC9, 0xCA, 0xCA, 0xBF, 0xCC, 0xFF }},
    {52, { 0xBE, 0xCC, 0xAD, 0x00, 0xC0, 0xCF, 0xC7, 0xBF, 0xFF }},
};

#define MAX_NAMES 53

typedef struct  {
    u16 racerVar;
    u16 racerNicknameVar;
} DerbyRacerVars;

static const DerbyRacerVars sDerbyRacerVars[] =
{
    [DERBY_RACER_1] =
    {
        .racerVar = DERBY_VAR_RACER_1,
        .racerNicknameVar = DERBY_VAR_RACER_NAME_1,
    },
    [DERBY_RACER_2] =
    {
        .racerVar = DERBY_VAR_RACER_2,
        .racerNicknameVar = DERBY_VAR_RACER_NAME_2,
    },
    [DERBY_RACER_3] =
    {
        .racerVar = DERBY_VAR_RACER_3,
        .racerNicknameVar = DERBY_VAR_RACER_NAME_3,
    },
    [DERBY_RACER_4] =
    {
        .racerVar = DERBY_VAR_RACER_4,
        .racerNicknameVar = DERBY_VAR_RACER_NAME_4,
    },
    [DERBY_RACER_5] =
    {
        .racerVar = DERBY_VAR_RACER_5,
        .racerNicknameVar = DERBY_VAR_RACER_NAME_5,
    },
    [DERBY_RACER_6] =
    {
        .racerVar = DERBY_VAR_RACER_6,
        .racerNicknameVar = DERBY_VAR_RACER_NAME_6,
    },
};

static inline u32 GetDerbySpeciesSpeedPay(u32 species, u32 condition)
{
    switch (species)
    {
    case DERBY_SPECIES_FEEBAS:
        return BET_MULTIPLIER_JACKPOT; // Will never actually win lol
    case DERBY_SPECIES_RAPIDASH:
        if (condition >= CONDITION_4_STAR)
            return BET_MULTIPLIER_1_1;
        return BET_MULTIPLIER_1_2;
    case DERBY_SPECIES_RATTATA:
        if (condition == CONDITION_5_STAR)
            return BET_MULTIPLIER_1_3;
        else if ((condition == CONDITION_4_STAR) || (condition == CONDITION_3_STAR))
            return BET_MULTIPLIER_1_5;
        else if (condition == CONDITION_2_STAR)
            return BET_MULTIPLIER_2_0;
        return BET_MULTIPLIER_3_0;
    default:
        if (condition == CONDITION_5_STAR)
            return BET_MULTIPLIER_1_2;
        else if (condition == CONDITION_4_STAR)
            return BET_MULTIPLIER_1_3;
        else if ((condition == CONDITION_3_STAR) || (condition == CONDITION_2_STAR))
            return BET_MULTIPLIER_1_5;
        return BET_MULTIPLIER_2_0;
    }
}

static void GetRacerSpeeds(u8 racerSpecies, u8 racer)
{
    u8 sSpeed;
    u8 rSpeed;
    u8 condition;
    int i;

    for (i = 0; i < DERBY_RACER_COUNT; i++)
    {
        if (RaceSpeedsValues[i].SpeciesId == racerSpecies)
        {
            sSpeed = RaceSpeedsValues[i].StartSpeed;
            rSpeed = RaceSpeedsValues[i].RaceSpeed;
        }
    }

    sDerby->racerSpeedStart[racer] = sSpeed * (10 + sDerby->racerCondition[racer]) * 10;
    sDerby->racerSpeedRace[racer] = rSpeed * (10 + sDerby->racerCondition[racer]) * 10;
    condition = sDerby->racerCondition[racer];
    sDerby->racerSpeedPay[racer] = GetDerbySpeciesSpeedPay(racerSpecies, condition);
}

static inline bool32 GetDerbyShinyChance(void)
{
    if ((Random() % 8192) == 777) // Shiny
        return TRUE;
    return FALSE;
}

void GetNewDerby(void)
{
    u32 odds;
    u8 odd_one;

    int i;
    u8 conditions[DERBY_RACER_COUNT];
    u8 derbySpecies[DERBY_RACER_COUNT];
    u8 derbyShiny[DERBY_RACER_COUNT];
    u16 racerVar;
    int condition4Index;
    int condition3Index;
    int condition2Index;

    // Generate all derby species with random Ponyta by default
    for (i = DERBY_RACER_1; i < DERBY_RACER_COUNT; i++)
    {
        derbySpecies[i] = (Random() % DERBY_SPECIES_PONYTA_COUNT); // Ponyta 0-4
    }

    odds = (Random() % 100); // Feebas: 0-99
    if (odds != 99) // No Feebas
    {
        odds = (Random() % 300); // Ponyta/Rapidash/Rattata 0-2

        if ((odds >= 100) && (odds < 200)) // Rattata
        {
            odd_one = (Random() % DERBY_RACER_COUNT); // Picks a random racer
            derbySpecies[odd_one] = DERBY_SPECIES_RATTATA;
        }
        else if (odds >= 200) // Rapidash
        {
            odd_one = (Random() % DERBY_RACER_COUNT); // Picks a random racer
            derbySpecies[odd_one] = DERBY_SPECIES_RAPIDASH;
        }
    }
    else // Feebas
    {
        odd_one = (Random() % DERBY_RACER_COUNT); // Picks a random racer
        derbySpecies[odd_one] = DERBY_SPECIES_FEEBAS;
    }

    // Generate all derby species with random Ponyta by default
    for (i = DERBY_RACER_1; i < DERBY_RACER_COUNT; i++)
    {
        derbyShiny[i] = GetDerbyShinyChance();
    }

    // Generate all racers with low stars by default
    for (i = DERBY_RACER_1; i < DERBY_RACER_COUNT; i++)
    {
        conditions[i] = Random() % CONDITION_3_STAR;
    }

    condition4Index = Random() % DERBY_RACER_COUNT;
    conditions[condition4Index] = CONDITION_5_STAR;

    do {
        condition3Index = Random() % DERBY_RACER_COUNT;
    } while (condition3Index == condition4Index);  
    conditions[condition3Index] = CONDITION_4_STAR;

    do {
        condition2Index = Random() % DERBY_RACER_COUNT;
    } while (condition2Index == condition4Index || condition2Index == condition3Index);  
    conditions[condition2Index] = CONDITION_3_STAR;

    // Generate all racers with low stars by default
    for (i = DERBY_RACER_1; i < DERBY_RACER_COUNT; i++)
    {
        racerVar = sDerbyRacerVars[i].racerVar;
        VarSet(racerVar, (derbySpecies[i] * 100) + (derbyShiny[i] * 10) + conditions[i]);
    }

    FlagSet(DERBY_FLAG_RESET);
}

void InitiateRacers(void)
{
    u32 number;
    u32 i;
    u16 racerVar;

    // Generate all racers with low stars by default
    for (i = DERBY_RACER_1; i < DERBY_RACER_COUNT; i++)
    {
        racerVar = sDerbyRacerVars[i].racerVar;
        number = VarGet(racerVar);
        sDerby->racerSpecies[i] = number / 100;           // Hundreds place
        sDerby->racerShiny[i] = (number / 10) % 10;     // Tens place
        sDerby->racerCondition[i] = number % 10;            // Ones place
    }
}

static inline u32 CreatePonytaSprite(u32 shiny, u32 x, u32 y)
{
    if (shiny)
        return CreateSprite(&sSpriteTemplate_PonytaShiny, x, y, 0);
    return CreateSprite(&sSpriteTemplate_PonytaNormal, x, y, 0);
}

static inline u32 CreateRattataSprite(u32 shiny, u32 x, u32 y)
{
    if (shiny)
        return CreateSprite(&sSpriteTemplate_RattataShiny, x, y, 0);
    return CreateSprite(&sSpriteTemplate_RattataNormal, x, y, 0);
}

static inline u32 CreateRapidashSprite(u32 shiny, u32 x, u32 y)
{
    if (shiny)
        return CreateSprite(&sSpriteTemplate_RapidashShiny, x, y, 0);
    return CreateSprite(&sSpriteTemplate_RapidashNormal, x, y, 0);
}

static inline u32 CreateFeebasSprite(u32 shiny, u32 x, u32 y)
{
    if (shiny)
        return CreateSprite(&sSpriteTemplate_FeebasShiny, x, y, 0);
    return CreateSprite(&sSpriteTemplate_FeebasNormal, x, y, 0);
}

static inline u32 CreateDerbyMonSprite(u32 species, u32 shiny, u32 x)
{
    switch (species)
    {
    default:
        return CreatePonytaSprite(shiny, x, 96);
    case DERBY_SPECIES_RATTATA:
        return CreateRattataSprite(shiny, x, 100);
    case DERBY_SPECIES_RAPIDASH:
        return CreateRapidashSprite(shiny, x, 88);
    case DERBY_SPECIES_FEEBAS:
        return CreateFeebasSprite(shiny, x, 96);
    }
}

static void CreatePokemonSprites(void)
{
    s16 x;
    u32 i;

    x = 64;

    LoadCompressedSpriteSheet(&sSpriteSheet_Ponyta);
    LoadCompressedSpriteSheet(&sSpriteSheet_Rattata);
    LoadCompressedSpriteSheet(&sSpriteSheet_Rapidash);
    LoadCompressedSpriteSheet(&sSpriteSheet_Feebas);

    for (i = DERBY_RACER_1; i < DERBY_RACER_COUNT; i++)
    {
        sDerby->racerSpeciesSpriteId[i] = CreateDerbyMonSprite(sDerby->racerSpecies[i], sDerby->racerShiny[i], x);
        gSprites[sDerby->racerSpeciesSpriteId[i]].invisible = FALSE;
    }
}

static void FadeToDerbyScreen(u8 taskId)
{
    switch (gTasks[taskId].data[0])
    {
    case 0:
        BeginNormalPaletteFade(0xFFFFFFFF, 0, 0, 16, RGB_BLACK);
        gTasks[taskId].data[0]++;
        break;
    case 1:
        if (!gPaletteFade.active)
        {
            SetMainCallback2(InitDerbyScreen);
            DestroyTask(taskId);
        }
        break;
    }
}

static void UpdatePokemonSprites(void)
{
    u32 i;
    // Generate all racers with low stars by default
    for (i = DERBY_RACER_1; i < DERBY_RACER_COUNT; i++)
    {
        gSprites[sDerby->racerSpeciesSpriteId[i]].invisible = TRUE;
    }

    gSprites[sDerby->racerSpeciesSpriteId[sDerby->MenuPosition]].invisible = FALSE;
}

static void CreateMenuData(void)
{
    LoadCompressedSpriteSheet(&sSpriteSheet_Name_Ponyta);
    LoadCompressedSpriteSheet(&sSpriteSheet_Name_Rattata);
    LoadCompressedSpriteSheet(&sSpriteSheet_Name_Rapidash);
    LoadCompressedSpriteSheet(&sSpriteSheet_Name_Feebas);
    sDerby->SpeciesNameSpriteId = CreateSprite(&sSpriteTemplate_Name_Ponyta, 164, 60, 0);

    LoadCompressedSpriteSheet(&sSpriteSheet_Condition_1);
    LoadCompressedSpriteSheet(&sSpriteSheet_Condition_2);
    LoadCompressedSpriteSheet(&sSpriteSheet_Condition_3);
    LoadCompressedSpriteSheet(&sSpriteSheet_Condition_4);
    LoadCompressedSpriteSheet(&sSpriteSheet_Condition_5);
    sDerby->ConditionSpriteId = CreateSprite(&sSpriteTemplate_Condition_1, 164, 93, 0);

    LoadCompressedSpriteSheet(&sSpriteSheet_Payout_1);
    LoadCompressedSpriteSheet(&sSpriteSheet_Payout_2);
    LoadCompressedSpriteSheet(&sSpriteSheet_Payout_3);
    LoadCompressedSpriteSheet(&sSpriteSheet_Payout_4);
    LoadCompressedSpriteSheet(&sSpriteSheet_Payout_5);
    LoadCompressedSpriteSheet(&sSpriteSheet_Payout_6);
    LoadCompressedSpriteSheet(&sSpriteSheet_Payout_7);
    sDerby->PayoutSpriteId = CreateSprite(&sSpriteTemplate_Payout_1, 164, 124, 0);

    LoadCompressedSpriteSheet(&sSpriteSheet_UI_1);
    LoadCompressedSpriteSheet(&sSpriteSheet_UI_2);
    LoadCompressedSpriteSheet(&sSpriteSheet_UI_3);
    LoadCompressedSpriteSheet(&sSpriteSheet_UI_4);
    LoadCompressedSpriteSheet(&sSpriteSheet_UI_5);
    LoadCompressedSpriteSheet(&sSpriteSheet_UI_6);
    sDerby->uiSpriteId = CreateSprite(&sSpriteTemplate_UI_1, 64, 64, 0);
}

static void UpdatePokemonSpeciesNames(void)
{
    u8 species = 0;

    species = sDerby->racerSpecies[sDerby->MenuPosition];

    DestroySprite(&gSprites[sDerby->SpeciesNameSpriteId]);
    LoadSpritePalettes(sSpritePalettes);

    switch (species)
    {
    default:
        //LoadCompressedSpriteSheet(&sSpriteSheet_Name_Ponyta);
        sDerby->SpeciesNameSpriteId = CreateSprite(&sSpriteTemplate_Name_Ponyta, 164, 60, 0);
        break;
    case DERBY_SPECIES_RATTATA:
        //LoadCompressedSpriteSheet(&sSpriteSheet_Name_Rattata);
        sDerby->SpeciesNameSpriteId = CreateSprite(&sSpriteTemplate_Name_Rattata, 164, 60, 0);
        break;
    case DERBY_SPECIES_RAPIDASH:
        //LoadCompressedSpriteSheet(&sSpriteSheet_Name_Rapidash);
        sDerby->SpeciesNameSpriteId = CreateSprite(&sSpriteTemplate_Name_Rapidash, 164, 60, 0);
        break;
    case DERBY_SPECIES_FEEBAS:
        //LoadCompressedSpriteSheet(&sSpriteSheet_Name_Feebas);
        sDerby->SpeciesNameSpriteId = CreateSprite(&sSpriteTemplate_Name_Feebas, 164, 60, 0);
        break;
    }
}

static void UpdateCondition(void)
{
    u8 stars = 0;
    
    stars = sDerby->racerCondition[sDerby->MenuPosition];

    DestroySprite(&gSprites[sDerby->ConditionSpriteId]);
    LoadSpritePalettes(sSpritePalettes);

    switch (stars)
    {
    case CONDITION_1_STAR:
        //LoadCompressedSpriteSheet(&sSpriteSheet_Condition_1);
        sDerby->ConditionSpriteId = CreateSprite(&sSpriteTemplate_Condition_1, 164, 93, 0);
        break;
    case CONDITION_2_STAR:
        //LoadCompressedSpriteSheet(&sSpriteSheet_Condition_2);
        sDerby->ConditionSpriteId = CreateSprite(&sSpriteTemplate_Condition_2, 164, 93, 0);
        break;
    case CONDITION_3_STAR:
        //LoadCompressedSpriteSheet(&sSpriteSheet_Condition_3);
        sDerby->ConditionSpriteId = CreateSprite(&sSpriteTemplate_Condition_3, 164, 93, 0);
        break;
    case CONDITION_4_STAR:
        //LoadCompressedSpriteSheet(&sSpriteSheet_Condition_4);
        sDerby->ConditionSpriteId = CreateSprite(&sSpriteTemplate_Condition_4, 164, 93, 0);
        break;
    case CONDITION_5_STAR:
        //LoadCompressedSpriteSheet(&sSpriteSheet_Condition_5);
        sDerby->ConditionSpriteId = CreateSprite(&sSpriteTemplate_Condition_5, 164, 93, 0);
        break;
    }
}

static void UpdatePayout(void)
{
    u8 multi = 0;
    s16 y;
    
    y = 124;
    
    multi = sDerby->racerSpeedPay[sDerby->MenuPosition];
    
    DestroySprite(&gSprites[sDerby->PayoutSpriteId]);
    LoadSpritePalettes(sSpritePalettes);

    switch (multi)
    {
    case BET_MULTIPLIER_1_1:
        //LoadCompressedSpriteSheet(&sSpriteSheet_Payout_1);
        sDerby->PayoutSpriteId = CreateSprite(&sSpriteTemplate_Payout_1, 164, y, 0);
        break;
    case BET_MULTIPLIER_1_2:
        //LoadCompressedSpriteSheet(&sSpriteSheet_Payout_2);
        sDerby->PayoutSpriteId = CreateSprite(&sSpriteTemplate_Payout_2, 164, y, 0);
        break;
    case BET_MULTIPLIER_1_3:
        //LoadCompressedSpriteSheet(&sSpriteSheet_Payout_3);
        sDerby->PayoutSpriteId = CreateSprite(&sSpriteTemplate_Payout_3, 164, y, 0);
        break;
    case BET_MULTIPLIER_1_5:
        //LoadCompressedSpriteSheet(&sSpriteSheet_Payout_4);
        sDerby->PayoutSpriteId = CreateSprite(&sSpriteTemplate_Payout_4, 164, y, 0);
        break;
    case BET_MULTIPLIER_2_0:
        //LoadCompressedSpriteSheet(&sSpriteSheet_Payout_5);
        sDerby->PayoutSpriteId = CreateSprite(&sSpriteTemplate_Payout_5, 164, y, 0);
        break;
    case BET_MULTIPLIER_3_0:
        //LoadCompressedSpriteSheet(&sSpriteSheet_Payout_6);
        sDerby->PayoutSpriteId = CreateSprite(&sSpriteTemplate_Payout_6, 164, y, 0);
        break;
    case BET_MULTIPLIER_JACKPOT:
        //LoadCompressedSpriteSheet(&sSpriteSheet_Payout_7);
        sDerby->PayoutSpriteId = CreateSprite(&sSpriteTemplate_Payout_7, 164, y, 0);
        break;
    }
}

static void UpdateUI(void)
{
    DestroySprite(&gSprites[sDerby->uiSpriteId]);
    LoadSpritePalettes(sSpritePalettes);
    
    if (sDerby->MenuPosition == 0)
    {
        //LoadCompressedSpriteSheet(&sSpriteSheet_UI_1);
        sDerby->uiSpriteId = CreateSprite(&sSpriteTemplate_UI_1, 64, 64, 0);
    }
    else if (sDerby->MenuPosition == 1)
    {
        //LoadCompressedSpriteSheet(&sSpriteSheet_UI_2);
        sDerby->uiSpriteId = CreateSprite(&sSpriteTemplate_UI_2, 64, 64, 0);
    }
    else if (sDerby->MenuPosition == 2)
    {
        //LoadCompressedSpriteSheet(&sSpriteSheet_UI_3);
        sDerby->uiSpriteId = CreateSprite(&sSpriteTemplate_UI_3, 64, 64, 0);
    }
    else if (sDerby->MenuPosition == 3)
    {
        //LoadCompressedSpriteSheet(&sSpriteSheet_UI_4);
        sDerby->uiSpriteId = CreateSprite(&sSpriteTemplate_UI_4, 64, 64, 0);
    }
    else if (sDerby->MenuPosition == 4)
    {
        //LoadCompressedSpriteSheet(&sSpriteSheet_UI_5);
        sDerby->uiSpriteId = CreateSprite(&sSpriteTemplate_UI_5, 64, 64, 0);
    }
    else if (sDerby->MenuPosition == 5)
    {
        //LoadCompressedSpriteSheet(&sSpriteSheet_UI_6);
        sDerby->uiSpriteId = CreateSprite(&sSpriteTemplate_UI_6, 64, 64, 0);
    }
}

static void CreateP10(void)
{
    LoadSpritePalettes(sSpritePalettes);
    LoadCompressedSpriteSheet(&sSpriteSheet_P10);
    sDerby->P10SpriteId = CreateSprite(&sSpriteTemplate_P10, 172, 80, 0);
}

static void CreateCreditIcon(void)
{
    LoadSpritePalettes(sSpritePalettes);
    LoadCompressedSpriteSheet(&sSpriteSheet_Credit_Icon);
    sDerby->CreditIconSpriteId[0] = CreateSprite(&sSpriteTemplate_Credit_Icon, 28, 126, 0);
}

static void CreateCreditIconRed(void)
{
    LoadSpritePalettes(sSpritePalettes);
    LoadCompressedSpriteSheet(&sSpriteSheet_Credit_Icon_Red);
    sDerby->CreditIconSpriteId[1] = CreateSprite(&sSpriteTemplate_Credit_Icon_Red, 28, 126, 0);
}

static void CreateArrows(void)
{
    s16 x;
    s16 y;
    
    x = 32;
    y = 88;

    LoadCompressedSpriteSheet(&sSpriteSheet_Arrow_1);
    sDerby->Arrow1SpriteId = CreateSprite(&sSpriteTemplate_Arrow_1, x, y, 0);

    LoadCompressedSpriteSheet(&sSpriteSheet_Arrow_2);
    sDerby->Arrow2SpriteId = CreateSprite(&sSpriteTemplate_Arrow_2, x + 64, y, 0);
}

static void ShowName(const u8 *str)
{
    const u8 color[3] = { 0, 1, 2 };

    FillWindowPixelBuffer(DERBY_MENUS, PIXEL_FILL(0));
    AddTextPrinterParameterized3(DERBY_MENUS, 0, 2, 0, color, 0, str);
    PutWindowTilemap(DERBY_MENUS);
    CopyWindowToVram(DERBY_MENUS, 3);
}

static void UpdateNicknames(void)
{
    int i;
    u32 racerSpecies = 0;
    u16 racerNicknameVar;

    if (!GC_RAM_PTR(u8, 26)) // RAM slot 26: nickname window exists
    {
        InitWindows(sDerbyWinTemplates);
        GC_RAM_PTR(u8, 26) = TRUE;
    }
    DeactivateAllTextPrinters();
    LoadPalette(GetTextWindowPalette(2), 11 * 16, 32);

    racerSpecies = sDerby->racerSpecies[sDerby->MenuPosition];
    racerNicknameVar = sDerbyRacerVars[sDerby->MenuPosition].racerNicknameVar;

    switch (racerSpecies)
    {
    default:
        for (i = 0; i < MAX_NAMES; i++)
        {
            if (PonytaNamesValues[i].ID == (VarGet(racerNicknameVar)))
                ShowName(PonytaNamesValues[i].NameString);
        }
        break;
    case DERBY_SPECIES_RATTATA:
        for (i = 0; i < MAX_NAMES; i++)
        {
            if (RattataNamesValues[i].ID == (VarGet(racerNicknameVar)))
                ShowName(RattataNamesValues[i].NameString);
        }
        break;
    case DERBY_SPECIES_RAPIDASH:
        for (i = 0; i < MAX_NAMES; i++)
        {
            if (RapidashNamesValues[i].ID == (VarGet(racerNicknameVar)))
                ShowName(RapidashNamesValues[i].NameString);
        }
        break;
    case DERBY_SPECIES_FEEBAS:
        for (i = 0; i < MAX_NAMES; i++)
        {
            if (FeebasNamesValues[i].ID == (VarGet(racerNicknameVar)))
                ShowName(FeebasNamesValues[i].NameString);
        }
        break;
    }
}

u8 GetUniquePonytaName(u8 currentSpecies, u8 previousNames[])
{
    u8 newName;

    // Only apply uniqueness check for Ponyta (species < 5)
    if (currentSpecies < DERBY_SPECIES_PONYTA_COUNT)
    {
        do {
            newName = Random() % MAX_NAMES;  // Generate a random nickname index
        } while (previousNames[newName] != 0);  // Check if this name has already been taken
        
        // Mark this name as taken
        previousNames[newName] = 1;
    }
    else
    {
        // For non-Ponyta species, no need to check for uniqueness
        newName = Random() % MAX_NAMES;
    }
    
    return newName;
}

static void SetNicknames(void)
{
    u8 previousNames[MAX_NAMES] = {0};  // Array to track taken nicknames (0 = available, 1 = taken)
    u8 names[DERBY_RACER_COUNT];
    u32 i;
    u16 racerNicknameVar;

    // Generate all racers with low stars by default
    for (i = DERBY_RACER_1; i < DERBY_RACER_COUNT; i++)
    {
        names[i] = GetUniquePonytaName(sDerby->racerSpecies[i], previousNames);
    }

    // Generate all racers with low stars by default
    for (i = DERBY_RACER_1; i < DERBY_RACER_COUNT; i++)
    {
        racerNicknameVar = sDerbyRacerVars[i].racerNicknameVar;
        VarSet(racerNicknameVar, names[i]);
    }

    FlagSet(DERBY_FLAG_NICKNAME);
}

static void UpdatePokemonData(void)
{
    UpdatePokemonSprites();
    UpdatePokemonSpeciesNames();
    UpdateCondition();
    UpdatePayout();
    UpdateUI();
    if (!FlagGet(DERBY_FLAG_NICKNAME))
        SetNicknames();
    UpdateNicknames();
    
}

static void SetBetDigits(u16 num)
{
    u8 i;
    u16 d = 1000;  // Start with the thousands place

    for (i = 0; i < 4; i++)  // Always show 4 digits
    {
        u8 digit = num / d;

        // Show the digit (all digits are visible)
        //gSprites[sDerby->BetSpriteIds[i + SPR_BET_DIGITS]].invisible = TRUE;

        // If it's a smaller number, show 0 for the higher place values
        if (i == 0 && num < 1000) {
            digit = 0;  // Force 0 for the thousands place if the number is less than 1000
        }

        // Set the tileNum based on the current digit
        gSprites[sDerby->BetSpriteIds[i + SPR_BET_DIGITS]].oam.tileNum =
            gSprites[sDerby->BetSpriteIds[i + SPR_BET_DIGITS]].sheetTileStart + (digit * 2);

        gSprites[sDerby->BetSpriteIds[i + SPR_BET_DIGITS]].oam.priority = 0;

        // Reduce num for the next digit
        num = num % d;
        d = d / 10;
    }
    
    BuildOamBuffer();
}

static void CreateBetSprites(void)
{
    u8 i;

    LoadCompressedSpriteSheet(&sSpriteSheets_BetInterface);

    for (i = 0; i < 4; i++)
    {
        sDerby->BetSpriteIds[i + SPR_BET_DIGITS] = CreateSprite(&sSpriteTemplate_BetDigit, i * 5 + 148, 103, 2);
        gSprites[sDerby->BetSpriteIds[i + SPR_BET_DIGITS]].oam.priority = 0;
        gSprites[sDerby->BetSpriteIds[i + SPR_BET_DIGITS]].invisible = TRUE;
    }
}

static void SetPotentialDigits(u16 num)
{
    u8 i;
    u16 d = 1000;  // Start with the thousands place

    for (i = 0; i < 4; i++)  // Always show 4 digits
    {
        u8 digit = num / d;

        // Show the digit (all digits are visible)
        //gSprites[sDerby->PotentialSpriteIds[i + SPR_POTENTIAL_DIGITS]].invisible = TRUE;

        // If it's a smaller number, show 0 for the higher place values
        if (i == 0 && num < 1000) {
            digit = 0;  // Force 0 for the thousands place if the number is less than 1000
        }

        // Set the tileNum based on the current digit
        gSprites[sDerby->PotentialSpriteIds[i + SPR_POTENTIAL_DIGITS]].oam.tileNum =
            gSprites[sDerby->PotentialSpriteIds[i + SPR_POTENTIAL_DIGITS]].sheetTileStart + (digit * 2);

        gSprites[sDerby->PotentialSpriteIds[i + SPR_POTENTIAL_DIGITS]].oam.priority = 0;

        // Reduce num for the next digit
        num = num % d;
        d = d / 10;
    }
    
    BuildOamBuffer();
}

static void CreatePotentialSprites(void)
{
    u8 i;

    LoadCompressedSpriteSheet(&sSpriteSheets_PotentialInterface);

    for (i = 0; i < 4; i++)
    {
        sDerby->PotentialSpriteIds[i + SPR_POTENTIAL_DIGITS] = CreateSprite(&sSpriteTemplate_PotentialDigit, i * 6 + 186, 125, 2);
        gSprites[sDerby->PotentialSpriteIds[i + SPR_POTENTIAL_DIGITS]].oam.priority = 0;
        gSprites[sDerby->PotentialSpriteIds[i + SPR_POTENTIAL_DIGITS]].invisible = TRUE;
    }
}

static void SetCreditDigits(u16 num)
{
    u8 i;
    u16 d = 1000;  // Start with the thousands place

    for (i = 0; i < 4; i++)  // Always show 4 digits
    {
        u8 digit = num / d;

        // Show the digit (all digits are visible)
        gSprites[sDerby->CreditSpriteIds[i + SPR_CREDIT_DIGITS]].invisible = FALSE;

        // If it's a smaller number, show 0 for the higher place values
        if (i == 0 && num < 1000) {
            digit = 0;  // Force 0 for the thousands place if the number is less than 1000
        }

        // Set the tileNum based on the current digit
        gSprites[sDerby->CreditSpriteIds[i + SPR_CREDIT_DIGITS]].oam.tileNum =
            gSprites[sDerby->CreditSpriteIds[i + SPR_CREDIT_DIGITS]].sheetTileStart + (digit * 2);

        gSprites[sDerby->CreditSpriteIds[i + SPR_CREDIT_DIGITS]].oam.priority = 0;

        // Reduce num for the next digit
        num = num % d;
        d = d / 10;
    }
    
    BuildOamBuffer();
}

static void CreateCreditSprites(void)
{
    u8 i;

    for (i = 0; i < ARRAY_COUNT(sSpriteSheets_CreditsInterface) - 1; i++)  
    {
        LoadCompressedSpriteSheet(&sSpriteSheets_CreditsInterface[i]);
    }

    for (i = 0; i < 4; i++)
    {
        sDerby->CreditSpriteIds[i + SPR_CREDIT_DIGITS] = CreateSprite(&sSpriteTemplate_CreditDigit, i * 8 + 50, 136, 2);
        gSprites[sDerby->CreditSpriteIds[i + SPR_CREDIT_DIGITS]].oam.priority = 0;
    }
}

static void DerbyVBlankCallback(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
}

static void DerbyMainCallback(void)
{
    RunTasks();
    AnimateSprites();
    BuildOamBuffer();
    RunTextPrinters();
    UpdatePaletteFade();
}

static void StartExitDerby(void)
{
    BeginNormalPaletteFade(0xFFFFFFFF, 0, 0, 16, RGB_BLACK);
    sDerby->state = DERBY_STATE_EXIT;
}

static void ExitDerby(void)
{
    if (!gPaletteFade.active)
    {
        SetMainCallback2(CB2_ReturnToFieldContinueScriptPlayMapMusic);
        FREE_AND_SET_NULL(sDerby);
        FREE_AND_SET_NULL(sDerbyBgBuffer);
    }
}

static void ShiftData(u8 direction)
{
    // 1 = Right, 0 = Left
    
    if (direction == 1) // Right
    {
        PlaySE(SE_SELECT);
        if (sDerby->MenuPosition >= DERBY_RACER_6)
        {
            sDerby->MenuPosition = DERBY_RACER_1;
        }
        else
        {
            sDerby->MenuPosition++;
        }
    }
    else if (direction == 0) // Left
    {
        PlaySE(SE_SELECT);
        if (sDerby->MenuPosition <= DERBY_RACER_1)
        {
            sDerby->MenuPosition = DERBY_RACER_6;
        }
        else
        {
            sDerby->MenuPosition--;
        }
    }
    UpdatePokemonData();
}

static void HandleInput(void)
{
    if (JOY_NEW(A_BUTTON))
    {
        PlaySE(SE_SELECT);
        sDerby->state = DERBY_STATE_BET_2_START;
    }
    else if (JOY_NEW(B_BUTTON))
    {
        if (sDerby->exitToggle == 0) {
        PlaySE(SE_SELECT);
        sDerby->state = DERBY_STATE_START_EXIT;
        }
    }
    else if (JOY_NEW(DPAD_RIGHT))
    {
        ShiftData(1);
    }
    else if (JOY_NEW(DPAD_LEFT))
    {
        ShiftData(0);
    }
}

static void UpdateBetBG(void)
{
    if (sDerby->Menu == 0)
    {
        //InitBgsFromTemplates(0, sDerbyBGtemplates, ARRAY_COUNT(sDerbyBGtemplates));
        //SetBgTilemapBuffer(DERBY_BG_BASE, sDerbyBgBuffer);
        DecompressAndLoadBgGfxUsingHeap(DERBY_BG_BASE, Derby_BG_Bet_Img_2, 0x1940, 0, 0);
        CopyToBgTilemapBuffer(DERBY_BG_BASE, Derby_BG_Bet_Tilemap_2, 0, 0);
        ResetPaletteFade();
        LoadPalette(Derby_BG_Bet_Pal_2, 0, sizeof(Derby_BG_Bet_Pal_2)); // Load the second palette
        CopyBgTilemapBufferToVram(DERBY_BG_BASE);
        return;
    }
    else if (sDerby->Menu == 1)
    {
        //InitBgsFromTemplates(0, sDerbyBGtemplates, ARRAY_COUNT(sDerbyBGtemplates));
        //SetBgTilemapBuffer(DERBY_BG_BASE, sDerbyBgBuffer);
        DecompressAndLoadBgGfxUsingHeap(DERBY_BG_BASE, Derby_BG_Bet_Img, 0x1940, 0, 0);
        CopyToBgTilemapBuffer(DERBY_BG_BASE, Derby_BG_Bet_Tilemap, 0, 0);
        ResetPaletteFade();
        LoadPalette(Derby_BG_Bet_Pal, 0, sizeof(Derby_BG_Bet_Pal)); // Load the second palette
        CopyBgTilemapBufferToVram(DERBY_BG_BASE);
        return;
    }
}

static void HideBetSprites(void)
{
    if (sDerby->Menu == 0)
    {
        gSprites[sDerby->CreditIconSpriteId[0]].invisible = TRUE;
        gSprites[sDerby->P10SpriteId].invisible = FALSE;
        gSprites[sDerby->CreditIconSpriteId[1]].invisible = FALSE;
        
        gSprites[sDerby->SpeciesNameSpriteId].invisible = TRUE;
        gSprites[sDerby->ConditionSpriteId].invisible = TRUE;
        gSprites[sDerby->PayoutSpriteId].invisible = TRUE;
        gSprites[sDerby->Arrow1SpriteId].invisible = TRUE;
        gSprites[sDerby->Arrow2SpriteId].invisible = TRUE;
        gSprites[sDerby->uiSpriteId].invisible = TRUE;
        
        gSprites[sDerby->PotentialSpriteIds[0]].invisible = FALSE;
        gSprites[sDerby->PotentialSpriteIds[1]].invisible = FALSE;
        gSprites[sDerby->PotentialSpriteIds[2]].invisible = FALSE;
        gSprites[sDerby->PotentialSpriteIds[3]].invisible = FALSE;
        gSprites[sDerby->BetSpriteIds[0]].invisible = FALSE;
        gSprites[sDerby->BetSpriteIds[1]].invisible = FALSE;
        gSprites[sDerby->BetSpriteIds[2]].invisible = FALSE;
        gSprites[sDerby->BetSpriteIds[3]].invisible = FALSE;
    }
    else if (sDerby->Menu == 1)
    {
        gSprites[sDerby->CreditIconSpriteId[0]].invisible = FALSE;
        gSprites[sDerby->P10SpriteId].invisible = TRUE;
        gSprites[sDerby->CreditIconSpriteId[1]].invisible = TRUE;
        
        gSprites[sDerby->PotentialSpriteIds[0]].invisible = TRUE;
        gSprites[sDerby->PotentialSpriteIds[1]].invisible = TRUE;
        gSprites[sDerby->PotentialSpriteIds[2]].invisible = TRUE;
        gSprites[sDerby->PotentialSpriteIds[3]].invisible = TRUE;
        gSprites[sDerby->BetSpriteIds[0]].invisible = TRUE;
        gSprites[sDerby->BetSpriteIds[1]].invisible = TRUE;
        gSprites[sDerby->BetSpriteIds[2]].invisible = TRUE;
        gSprites[sDerby->BetSpriteIds[3]].invisible = TRUE;
        
        gSprites[sDerby->SpeciesNameSpriteId].invisible = FALSE;
        gSprites[sDerby->ConditionSpriteId].invisible = FALSE;
        gSprites[sDerby->PayoutSpriteId].invisible = FALSE;
        gSprites[sDerby->Arrow1SpriteId].invisible = FALSE;
        gSprites[sDerby->Arrow2SpriteId].invisible = FALSE;
        gSprites[sDerby->uiSpriteId].invisible = FALSE;
    }
}

static void AddBet(void)
{
    u8 PayoutId;
    
    PayoutId = sDerby->racerSpeedPay[sDerby->MenuPosition];
    
    if ((sDerby->Bet + 10) <= GetCoins())
    {
        PlaySE(SE_BALL_TRAY_BALL);
        sDerby->Bet = (sDerby->Bet + 10);
        SetBetDigits(sDerby->Bet);

        switch (PayoutId)
        {
        case BET_MULTIPLIER_1_1:
            sDerby->PotentialWin = (sDerby->Bet * 11 / 10);
            break;
        case BET_MULTIPLIER_1_2:
            sDerby->PotentialWin = (sDerby->Bet * 12 / 10);
            break;
        case BET_MULTIPLIER_1_3:
            sDerby->PotentialWin = (sDerby->Bet * 13 / 10);
            break;
        case BET_MULTIPLIER_1_5:
            sDerby->PotentialWin = (sDerby->Bet * 15 / 10);
            break;
        case BET_MULTIPLIER_2_0:
            sDerby->PotentialWin = (sDerby->Bet * 2);
            break;
        case BET_MULTIPLIER_3_0:
            sDerby->PotentialWin = (sDerby->Bet * 3);
            break;
        case BET_MULTIPLIER_JACKPOT:
            sDerby->PotentialWin = 9999;
            break;
        }

        if (sDerby->PotentialWin > 9999)
        {
            sDerby->PotentialWin = 9999;
        }
        SetPotentialDigits(sDerby->PotentialWin);
    }
    else
    {
        PlaySE(SE_FAILURE);
    }
}

static void SubBet(void)
{
    u8 PayoutId = 0;
    
    PayoutId = sDerby->racerSpeedPay[sDerby->MenuPosition];
    
    if (sDerby->Bet > 0)
    {
        PlaySE(SE_BALL_TRAY_BALL);
        sDerby->Bet = (sDerby->Bet - 10);
        SetBetDigits(sDerby->Bet);

        switch (PayoutId)
        {
        case BET_MULTIPLIER_1_1:
            sDerby->PotentialWin = (sDerby->Bet * 11 / 10);
            break;
        case BET_MULTIPLIER_1_2:
            sDerby->PotentialWin = (sDerby->Bet * 12 / 10);
            break;
        case BET_MULTIPLIER_1_3:
            sDerby->PotentialWin = (sDerby->Bet * 13 / 10);
            break;
        case BET_MULTIPLIER_1_5:
            sDerby->PotentialWin = (sDerby->Bet * 15 / 10);
            break;
        case BET_MULTIPLIER_2_0:
            sDerby->PotentialWin = (sDerby->Bet * 2);
            break;
        case BET_MULTIPLIER_3_0:
            sDerby->PotentialWin = (sDerby->Bet * 3);
            break;
        case BET_MULTIPLIER_JACKPOT:
            if (sDerby->Bet > 0)
                sDerby->PotentialWin = 9999;
            else
                sDerby->PotentialWin = 0;
            break;
        }

        SetPotentialDigits(sDerby->PotentialWin);
    }
    else
    {
        PlaySE(SE_FAILURE);
    }    
}

static void AdjustByRandom(void)
{
    int i;
    u8 chance;
    
    for (i = DERBY_RACER_1; i < DERBY_RACER_COUNT; i++)
    {
        chance = Random() % 55;  
        
        if (chance < 50)
        {
            s32 randomAdjustment = Random() % 251; 
            
            if (Random() % 2 == 0)
            {
                // Add the random value
                sDerby->racerSpeedRace[i] += randomAdjustment;
            }
            else
            {
                // Subtract the random value
                sDerby->racerSpeedRace[i] -= randomAdjustment;
            }
        }
    }

    for (i = DERBY_RACER_1; i < DERBY_RACER_COUNT; i++)
    {
        chance = Random() % 65;  

        if (chance < 50)
        {
            s32 randomAdjustment = Random() % 51; 
            
            if (Random() % 2 == 0)
            {
                // Add the random value
                sDerby->racerSpeedStart[i] += randomAdjustment;
            }
            else
            {
                // Subtract the random value
                sDerby->racerSpeedStart[i] -= randomAdjustment;
            }
        }
    }
}

static void HandleInput2(void)
{
    if (JOY_NEW(A_BUTTON))
    {
        if (sDerby->Bet > 0)
        {
            PlaySE(SE_SHOP);
            DestroySpriteAndFreeResources(&gSprites[sDerby->P10SpriteId]);
            PlayBGM(MUS_NONE);
            SetCoins((GetCoins() - sDerby->Bet));
            SetCreditDigits(GetCoins());
            sDerby->delay = 30;
            AdjustByRandom();
            sDerby->state = DERBY_STATE_RACE_DELAY;
        }
        else
        {
            PlaySE(SE_FAILURE);
        }
    }
    else if (JOY_NEW(B_BUTTON))
    {
        if (sDerby->exitToggle == 0) {
        PlaySE(SE_SELECT);
        sDerby->Bet = 0;
        sDerby->PotentialWin = 0;
        SetBetDigits(0);
        SetPotentialDigits(0);
        HideBetSprites();
        UpdateBetBG();
        sDerby->Menu = 0;
        sDerby->state = DERBY_STATE_PROCESS_INPUT;
        }
    }
    else if (JOY_NEW(DPAD_UP))
    {
        AddBet();
    }
    else if (JOY_NEW(DPAD_DOWN))
    {
        SubBet();
    }
}

static inline u32 CreatePonytaOWSprite(u32 shiny, u32 x, u32 y, u32 position)
{
    if (shiny)
        return CreateSprite(&sSpriteTemplate_Ponyta_OW_Shiny, x, y, position);
    return CreateSprite(&sSpriteTemplate_Ponyta_OW_Normal, x, y, position);
}

static inline u32 CreateRattataOWSprite(u32 shiny, u32 x, u32 y, u32 position)
{
    if (shiny)
        return CreateSprite(&sSpriteTemplate_Rattata_OW_Shiny, x, y, position);
    return CreateSprite(&sSpriteTemplate_Rattata_OW_Normal, x, y, position);
}

static inline u32 CreateRapidashOWSprite(u32 shiny, u32 x, u32 y, u32 position)
{
    if (shiny)
        return CreateSprite(&sSpriteTemplate_Rapidash_OW_Shiny, x, y, position);
    return CreateSprite(&sSpriteTemplate_Rapidash_OW_Normal, x, y, position);
}

static inline u32 CreateFeebasOWSprite(u32 shiny, u32 x, u32 y, u32 position)
{
    if (shiny)
        return CreateSprite(&sSpriteTemplate_Feebas_OW_Shiny, x, y, position);
    return CreateSprite(&sSpriteTemplate_Feebas_OW_Normal, x, y, position);
}

static inline u32 CreateDerbyMonOWSprite(u32 species, u32 shiny, u32 x, u32 yAdd, u32 position)
{
    u32 speciesY = 48;
    switch (species)
    {
    default:
        return CreatePonytaOWSprite(shiny, x, speciesY + yAdd, position);
    case DERBY_SPECIES_RATTATA:
        speciesY = 56;
        return CreateRattataOWSprite(shiny, x, speciesY + yAdd, position);
    case DERBY_SPECIES_RAPIDASH:
        return CreateRapidashOWSprite(shiny, x, speciesY + yAdd, position);
    case DERBY_SPECIES_FEEBAS:
        speciesY = 56;
        return CreateFeebasOWSprite(shiny, x, speciesY + yAdd, position);
    }
}

static void CreateRacers(void)
{
    u8 position = 11;
    u32 yAdd = 0;

    LoadSpritePalettes(sSpritePalettesRace);

    LoadCompressedSpriteSheet(&sSpriteSheet_Ponyta_OW);
    LoadCompressedSpriteSheet(&sSpriteSheet_Rattata_OW);
    LoadCompressedSpriteSheet(&sSpriteSheet_Rapidash_OW);
    LoadCompressedSpriteSheet(&sSpriteSheet_Feebas_OW);

    sDerby->RacerSprite1 = CreateDerbyMonOWSprite(sDerby->racerSpecies[DERBY_RACER_1], sDerby->racerShiny[DERBY_RACER_1], 224, yAdd, position);

    yAdd = yAdd + 16;
    position = position - 2;
    sDerby->RacerSprite2 = CreateDerbyMonOWSprite(sDerby->racerSpecies[DERBY_RACER_2], sDerby->racerShiny[DERBY_RACER_2], 224, yAdd, position);

    yAdd = yAdd + 16;
    position = position - 2;
    sDerby->RacerSprite3 = CreateDerbyMonOWSprite(sDerby->racerSpecies[DERBY_RACER_3], sDerby->racerShiny[DERBY_RACER_3], 224, yAdd, position);

    yAdd = yAdd + 16;
    position = position - 2;
    sDerby->RacerSprite4 = CreateDerbyMonOWSprite(sDerby->racerSpecies[DERBY_RACER_4], sDerby->racerShiny[DERBY_RACER_4], 224, yAdd, position);

    yAdd = yAdd + 16;
    position = position - 2;
    sDerby->RacerSprite5 = CreateDerbyMonOWSprite(sDerby->racerSpecies[DERBY_RACER_5], sDerby->racerShiny[DERBY_RACER_5], 224, yAdd, position);

    yAdd = yAdd + 16;
    position = position - 2;
    sDerby->RacerSprite6 = CreateDerbyMonOWSprite(sDerby->racerSpecies[DERBY_RACER_6], sDerby->racerShiny[DERBY_RACER_6], 224, yAdd, position);
}

static void CreateCursor(void)
{
    u8 y = 0;
    u8 position = 0;
    
    LoadSpritePalettes(sSpritePalettesRace);
    
    if (sDerby->RacerSelected == 1)
    {
        position = 10;
        y = 40;
    }
    else if (sDerby->RacerSelected == 2)
    {
        position = 8;
        y = 40 + 16;
    }
    else if (sDerby->RacerSelected == 3)
    {
        position = 6;
        y = 40 + 16 + 16;
    }
    else if (sDerby->RacerSelected == 4)
    {
        position = 4;
        y = 40 + 16 + 16 + 16;
    }
    else if (sDerby->RacerSelected == 5)
    {
        position = 2;
        y = 40 + 16 + 16 + 16 + 16;
    }
    else if (sDerby->RacerSelected == 6)
    {
        position = 0;
        y = 40 + 16 + 16 + 16 + 16 + 16;
    }
    LoadCompressedSpriteSheet(&sSpriteSheet_Cursor);
            
    sDerby->CursorSpriteId = CreateSprite(&sSpriteTemplate_Cursor, 224, y, position);
}

static void InitRacetrack(void)
{
    ResetVramOamAndBgCntRegs();
    ResetBgsAndClearDma3BusyFlags(0);
    GC_RAM_PTR(u8, 26) = FALSE;
    ResetTempTileDataBuffers();
    InitBgsFromTemplates(0, sDerbyBGtemplates, ARRAY_COUNT(sDerbyBGtemplates));
    SetBgTilemapBuffer(DERBY_BG_BASE, sDerbyBgBuffer);
    DecompressAndLoadBgGfxUsingHeap(DERBY_BG_BASE, Derby_Race_Img, 0x1940, 0, 0);
    CopyToBgTilemapBuffer(DERBY_BG_BASE, Derby_Race_Tilemap, 0, 0);
    ResetPaletteFade();
    LoadPalette(Derby_Race_Pal, 0, sizeof(Derby_Race_Pal));
    ResetSpriteData();
    FreeAllSpritePalettes();
    LoadSpritePalettes(sSpritePalettesRace);
    
    CreateRacers();
    CreateCursor();
    
    CopyBgTilemapBufferToVram(DERBY_BG_BASE);
    CopyBgTilemapBufferToVram(DERBY_MENUS);
    SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_MODE_0 | DISPCNT_OBJ_1D_MAP | DISPCNT_OBJ_ON | DISPCNT_BG2_ON);
    ShowBg(DERBY_BG_BASE);
    ShowBg(DERBY_MENUS);
}

// speed is in hundredths
int ScaleSpeedToInt(s32 speed)
{
    return (speed + 330) / 220;
}

void AssignRacerPlacements(void)
{
    struct Racer {
        int xValue;
        int index;
    };
    
    struct Racer racers[6] = {
        {gSprites[sDerby->RacerSprite1].pos1.x, 1},
        {gSprites[sDerby->RacerSprite2].pos1.x, 2},
        {gSprites[sDerby->RacerSprite3].pos1.x, 3},
        {gSprites[sDerby->RacerSprite4].pos1.x, 4},
        {gSprites[sDerby->RacerSprite5].pos1.x, 5},
        {gSprites[sDerby->RacerSprite6].pos1.x, 6}
    };
    
    int i;
    int j;
    struct Racer temp;
    u8 places[DERBY_RACER_COUNT] = {0, 0, 0, 0, 0, 0};

    for (i = 0; i < 5; i++)
    {
        for (j = i + 1; j < 6; j++)
        {
            if (racers[i].xValue > racers[j].xValue)
            {
                temp = racers[i];
                racers[i] = racers[j];
                racers[j] = temp;
            }
        }
    }

    for (i = DERBY_RACER_1; i < DERBY_RACER_COUNT; i++)
    {
        if (i > 0 && racers[i].xValue == racers[i - 1].xValue)
            places[racers[i].index - 1] = places[racers[i - 1].index - 1];
        else
            places[racers[i].index - 1] = i == 0 ? 2 : (i == 1 ? 1 : 0);
    }

    sDerby->place1 = places[0];  
    sDerby->place2 = places[1];  
    sDerby->place3 = places[2];  
    sDerby->place4 = places[3];  
    sDerby->place5 = places[4];  
    sDerby->place6 = places[5];  
}

static void DerbyMain(u8 taskId)
{
    switch (sDerby->state)
    {
    case DERBY_STATE_INIT:
        if (!gPaletteFade.active)
            sDerby->state = DERBY_STATE_PROCESS_INPUT;
        break;
    case DERBY_STATE_PROCESS_INPUT:
        HandleInput();
        break;
    case DERBY_STATE_BET_2_START:
        UpdateBetBG();
        HideBetSprites();
        sDerby->Menu = 1;
        sDerby->RacerSelected = sDerby->MenuPosition + 1;
        sDerby->state = DERBY_STATE_BET_2;
        break;
    case DERBY_STATE_BET_2:
        HandleInput2();
        break;
    case DERBY_STATE_RACE_DELAY:
        if (sDerby->delay != 0)
        {
            sDerby->delay--;
        }
        else
        {
            BeginNormalPaletteFade(0xFFFFFFFF, 0, 0, 16, RGB_BLACK);
            sDerby->state = DERBY_STATE_START_FADE;
        }
        break;
    case DERBY_STATE_START_FADE:
        if (!gPaletteFade.active)
        {
            PlayBGM(MUS_RG_CYCLING);
            InitRacetrack();
            BeginNormalPaletteFade(0xFFFFFFFF, 0, 16, 0, RGB_BLACK);
            sDerby->state = DERBY_STATE_FADEIN;
        }
        break;
    case DERBY_STATE_FADEIN:    
        if (!gPaletteFade.active)
        {
            sDerby->delay = 30;
            sDerby->state = DERBY_STATE_DELAY_2;
        }
        break;
    case DERBY_STATE_DELAY_2:    
        if (sDerby->delay != 0)
        {
            sDerby->delay--;
        }
        else
        {
            sDerby->delay = 60;
            sDerby->Timer = 3;
            sDerby->Swap1 = 1;
            sDerby->Swap2 = 0;
            sDerby->CountdownX = 120;
            sDerby->CountdownY = 76;
            PlaySE(SE_CONTEST_PLACE); // 3

            LoadCompressedSpriteSheet(&sSpriteSheet_Countdown_3);
            sDerby->CountdownSpriteId = CreateSprite(&sSpriteTemplate_Countdown_3, sDerby->CountdownX, sDerby->CountdownY, 0);

            sDerby->state = DERBY_STATE_COUNTDOWN;
        }
        break;
    case DERBY_STATE_COUNTDOWN:
        if ((sDerby->Timer > 0) && (sDerby->Swap1 == 1) && (sDerby->Swap2 == 0))
        {
            if (sDerby->delay > 0)
            {
                sDerby->delay--;
            }
            else if (sDerby->delay == 0)
            {
                sDerby->Timer--; // 2
                sDerby->Swap2 = 1;
            }
        }
        else if ((sDerby->Timer > 0) && (sDerby->Swap1 > 0) && (sDerby->Swap2 > 0))
        {
            PlaySE(SE_CONTEST_PLACE); // 2

            DestroySpriteAndFreeResources(&gSprites[sDerby->CountdownSpriteId]);
            LoadSpritePalettes(sSpritePalettes);
            LoadCompressedSpriteSheet(&sSpriteSheet_Countdown_2);

            sDerby->CountdownSpriteId = CreateSprite(&sSpriteTemplate_Countdown_2, sDerby->CountdownX, sDerby->CountdownY, 0);

            sDerby->delay = 60;
            sDerby->Swap1 = 0;
            sDerby->Swap2 = 0;
        }
        else if ((sDerby->Timer > 0) && (sDerby->Swap1 == 0) && (sDerby->Swap2 == 0))
        {
            if (sDerby->delay > 0)
            {
                sDerby->delay--;
            }
            else if (sDerby->delay == 0)
            {
                sDerby->Timer--; // 1
                sDerby->Swap2 = 1;
            }
        }
        else if ((sDerby->Timer > 0) && (sDerby->Swap1 == 0) && (sDerby->Swap2 == 1))
        {
            PlaySE(SE_CONTEST_PLACE); // 1

            DestroySpriteAndFreeResources(&gSprites[sDerby->CountdownSpriteId]);
            LoadSpritePalettes(sSpritePalettes);
            LoadCompressedSpriteSheet(&sSpriteSheet_Countdown_1);

            sDerby->CountdownSpriteId = CreateSprite(&sSpriteTemplate_Countdown_1, sDerby->CountdownX, sDerby->CountdownY, 0);

            sDerby->delay = 60;
            sDerby->Swap1 = 2;
            sDerby->Swap2 = 0;
        }
        else if ((sDerby->Timer > 0) && (sDerby->Swap1 == 2) && (sDerby->Swap2 == 0))
        {
            if (sDerby->delay > 0)
            {
                sDerby->delay--;
            }
            else if (sDerby->delay == 0)
            {
                sDerby->Timer--; // 1
                sDerby->Swap2 = 3;
            }
        }
        else if (sDerby->Timer == 0)
        {
            if ((sDerby->Swap2 == 3) && (sDerby->delay == 0))
            {
                PlaySE(SE_EXP_MAX);
                
                DestroySpriteAndFreeResources(&gSprites[sDerby->CountdownSpriteId]);
                LoadSpritePalettes(sSpritePalettes);
                LoadCompressedSpriteSheet(&sSpriteSheet_Go);
                
                sDerby->CountdownSpriteId = CreateSprite(&sSpriteTemplate_Go, sDerby->CountdownX, sDerby->CountdownY, 0);
                
                sDerby->Swap2 = 4;
                sDerby->delay = 60;
                
            }
            else if (sDerby->delay > 0)
            {
                sDerby->delay--;
            }
            else if (sDerby->delay == 0)
            {
                DestroySpriteAndFreeResources(&gSprites[sDerby->CountdownSpriteId]);
                if (sDerby->racerSpecies[DERBY_RACER_1] != DERBY_SPECIES_FEEBAS)
                {
                    gSprites[sDerby->RacerSprite1].animNum = 1;
                }
                if (sDerby->racerSpecies[DERBY_RACER_2] != DERBY_SPECIES_FEEBAS)
                {
                    gSprites[sDerby->RacerSprite2].animNum = 1;
                }
                if (sDerby->racerSpecies[DERBY_RACER_3] != DERBY_SPECIES_FEEBAS)
                {
                    gSprites[sDerby->RacerSprite3].animNum = 1;
                }
                if (sDerby->racerSpecies[DERBY_RACER_4] != DERBY_SPECIES_FEEBAS)
                {
                    gSprites[sDerby->RacerSprite4].animNum = 1;
                }
                if (sDerby->racerSpecies[DERBY_RACER_5] != DERBY_SPECIES_FEEBAS)
                {
                    gSprites[sDerby->RacerSprite5].animNum = 1;
                }
                if (sDerby->racerSpecies[DERBY_RACER_6] != DERBY_SPECIES_FEEBAS)
                {
                    gSprites[sDerby->RacerSprite6].animNum = 1;
                }
                sDerby->frames = 3;
                sDerby->delay = 15;
                sDerby->state = DERBY_STATE_RACE_START;
            }
        }
        break;
    case DERBY_STATE_RACE_START:
        if (sDerby->frames == 0)
        {
            if (sDerby->racerSpecies[DERBY_RACER_1] != DERBY_SPECIES_FEEBAS)
            {
                gSprites[sDerby->RacerSprite1].pos1.x = (gSprites[sDerby->RacerSprite1].pos1.x * 200 - sDerby->racerSpeedStart[DERBY_RACER_1]) / 200;
            }
            if (sDerby->racerSpecies[DERBY_RACER_2] != DERBY_SPECIES_FEEBAS)
            {
                gSprites[sDerby->RacerSprite2].pos1.x = (gSprites[sDerby->RacerSprite2].pos1.x * 200 - sDerby->racerSpeedStart[DERBY_RACER_2]) / 200;
            }
            if (sDerby->racerSpecies[DERBY_RACER_3] != DERBY_SPECIES_FEEBAS)
            {
                gSprites[sDerby->RacerSprite3].pos1.x = (gSprites[sDerby->RacerSprite3].pos1.x * 200 - sDerby->racerSpeedStart[DERBY_RACER_3]) / 200;
            }
            if (sDerby->racerSpecies[DERBY_RACER_4] != DERBY_SPECIES_FEEBAS)
            {
                gSprites[sDerby->RacerSprite4].pos1.x = (gSprites[sDerby->RacerSprite4].pos1.x * 200 - sDerby->racerSpeedStart[DERBY_RACER_4]) / 200;
            }
            if (sDerby->racerSpecies[DERBY_RACER_5] != DERBY_SPECIES_FEEBAS)
            {
                gSprites[sDerby->RacerSprite5].pos1.x = (gSprites[sDerby->RacerSprite5].pos1.x * 200 - sDerby->racerSpeedStart[DERBY_RACER_5]) / 200;
            }
            if (sDerby->racerSpecies[DERBY_RACER_6] != DERBY_SPECIES_FEEBAS)
            {
                gSprites[sDerby->RacerSprite6].pos1.x = (gSprites[sDerby->RacerSprite6].pos1.x * 200 - sDerby->racerSpeedStart[DERBY_RACER_6]) / 200;
            }
            
            if (sDerby->RacerSelected == 1)
            {
                gSprites[sDerby->CursorSpriteId].pos1.x = gSprites[sDerby->RacerSprite1].pos1.x;
            }
            else if (sDerby->RacerSelected == 2)
            {
                gSprites[sDerby->CursorSpriteId].pos1.x = gSprites[sDerby->RacerSprite2].pos1.x;
            }
            else if (sDerby->RacerSelected == 3)
            {
                gSprites[sDerby->CursorSpriteId].pos1.x = gSprites[sDerby->RacerSprite3].pos1.x;
            }
            else if (sDerby->RacerSelected == 4)
            {
                gSprites[sDerby->CursorSpriteId].pos1.x = gSprites[sDerby->RacerSprite4].pos1.x;
            }
            else if (sDerby->RacerSelected == 5)
            {
                gSprites[sDerby->CursorSpriteId].pos1.x = gSprites[sDerby->RacerSprite5].pos1.x;
            }
            else if (sDerby->RacerSelected == 6)
            {
                gSprites[sDerby->CursorSpriteId].pos1.x = gSprites[sDerby->RacerSprite6].pos1.x;
            }
            
            sDerby->frames = 3;
            sDerby->delay--;
        }
        else if (sDerby->delay == 0)
        {
            sDerby->state = DERBY_STATE_RACE_MID;
        }
        sDerby->frames--;
        break;
    case DERBY_STATE_RACE_MID:
        if ((gSprites[sDerby->RacerSprite1].pos1.x > 16) &&
            (gSprites[sDerby->RacerSprite2].pos1.x > 16) &&
            (gSprites[sDerby->RacerSprite3].pos1.x > 16) &&
            (gSprites[sDerby->RacerSprite4].pos1.x > 16) &&
            (gSprites[sDerby->RacerSprite5].pos1.x > 16) &&
            (gSprites[sDerby->RacerSprite6].pos1.x > 16))
            {
                if (sDerby->frames == 0)
                {
                    if (sDerby->racerSpecies[DERBY_RACER_1] != DERBY_SPECIES_FEEBAS)
                    {
                        gSprites[sDerby->RacerSprite1].pos1.x = (gSprites[sDerby->RacerSprite1].pos1.x * 200 - sDerby->racerSpeedRace[DERBY_RACER_1]) / 200;
                    }
                    if (sDerby->racerSpecies[DERBY_RACER_2] != DERBY_SPECIES_FEEBAS)
                    {
                        gSprites[sDerby->RacerSprite2].pos1.x = (gSprites[sDerby->RacerSprite2].pos1.x * 200 - sDerby->racerSpeedRace[DERBY_RACER_2]) / 200;
                    }
                    if (sDerby->racerSpecies[DERBY_RACER_3] != DERBY_SPECIES_FEEBAS)
                    {
                        gSprites[sDerby->RacerSprite3].pos1.x = (gSprites[sDerby->RacerSprite3].pos1.x * 200 - sDerby->racerSpeedRace[DERBY_RACER_3]) / 200;
                    }
                    if (sDerby->racerSpecies[DERBY_RACER_4] != DERBY_SPECIES_FEEBAS)
                    {
                        gSprites[sDerby->RacerSprite4].pos1.x = (gSprites[sDerby->RacerSprite4].pos1.x * 200 - sDerby->racerSpeedRace[DERBY_RACER_4]) / 200;
                    }
                    if (sDerby->racerSpecies[DERBY_RACER_5] != DERBY_SPECIES_FEEBAS)
                    {
                        gSprites[sDerby->RacerSprite5].pos1.x = (gSprites[sDerby->RacerSprite5].pos1.x * 200 - sDerby->racerSpeedRace[DERBY_RACER_5]) / 200;
                    }
                    if (sDerby->racerSpecies[DERBY_RACER_6] != DERBY_SPECIES_FEEBAS)
                    {
                        gSprites[sDerby->RacerSprite6].pos1.x = (gSprites[sDerby->RacerSprite6].pos1.x * 200 - sDerby->racerSpeedRace[DERBY_RACER_6]) / 200;
                    }
                    
                    if (sDerby->RacerSelected == 1)
                    {
                        gSprites[sDerby->CursorSpriteId].pos1.x = gSprites[sDerby->RacerSprite1].pos1.x;
                    }
                    else if (sDerby->RacerSelected == 2)
                    {
                        gSprites[sDerby->CursorSpriteId].pos1.x = gSprites[sDerby->RacerSprite2].pos1.x;
                    }
                    else if (sDerby->RacerSelected == 3)
                    {
                        gSprites[sDerby->CursorSpriteId].pos1.x = gSprites[sDerby->RacerSprite3].pos1.x;
                    }
                    else if (sDerby->RacerSelected == 4)
                    {
                        gSprites[sDerby->CursorSpriteId].pos1.x = gSprites[sDerby->RacerSprite4].pos1.x;
                    }
                    else if (sDerby->RacerSelected == 5)
                    {
                        gSprites[sDerby->CursorSpriteId].pos1.x = gSprites[sDerby->RacerSprite5].pos1.x;
                    }
                    else if (sDerby->RacerSelected == 6)
                    {
                        gSprites[sDerby->CursorSpriteId].pos1.x = gSprites[sDerby->RacerSprite6].pos1.x;
                    }
                    
                    sDerby->frames = 3;
                }
                sDerby->frames--;
            }
            else
            {
                PlayBGM(MUS_NONE);
                AssignRacerPlacements();
                if (sDerby->RacerSelected == 1)
                {
                    if (sDerby->place1 == 2) // Win
                        VarSet(GAME_CORNER_VAR_WINNINGS, sDerby->PotentialWin);
                    else
                        VarSet(GAME_CORNER_VAR_WINNINGS, 0);
                }
                else if (sDerby->RacerSelected == 2)
                {
                    if (sDerby->place2 == 2) // Win
                        VarSet(GAME_CORNER_VAR_WINNINGS, sDerby->PotentialWin);
                    else
                        VarSet(GAME_CORNER_VAR_WINNINGS, 0);
                }
                else if (sDerby->RacerSelected == 3)
                {
                    if (sDerby->place3 == 2) // Win
                        VarSet(GAME_CORNER_VAR_WINNINGS, sDerby->PotentialWin);
                    else
                        VarSet(GAME_CORNER_VAR_WINNINGS, 0);
                }
                else if (sDerby->RacerSelected == 4)
                {
                    if (sDerby->place4 == 2) // Win
                        VarSet(GAME_CORNER_VAR_WINNINGS, sDerby->PotentialWin);
                    else
                        VarSet(GAME_CORNER_VAR_WINNINGS, 0);
                }
                else if (sDerby->RacerSelected == 5)
                {
                    if (sDerby->place5 == 2) // Win
                        VarSet(GAME_CORNER_VAR_WINNINGS, sDerby->PotentialWin);
                    else
                        VarSet(GAME_CORNER_VAR_WINNINGS, 0);
                }
                else if (sDerby->RacerSelected == 6)
                {
                    if (sDerby->place6 == 2) // Win
                        VarSet(GAME_CORNER_VAR_WINNINGS, sDerby->PotentialWin);
                    else
                        VarSet(GAME_CORNER_VAR_WINNINGS, 0);
                }
                PlaySE(SE_APPLAUSE);
                
                LoadSpritePalettes(sSpritePalettes2);
                LoadCompressedSpriteSheet(&sSpriteSheet_Clefairy);
                
                sDerby->ClefSpriteId = CreateSprite(&sSpriteTemplate_Clefairy, sDerby->CountdownX, sDerby->CountdownY, 0);
                FlagClear(DERBY_FLAG_RESET);
                FlagClear(DERBY_FLAG_NICKNAME);
                sDerby->delay = 120;
                sDerby->state = DERBY_STATE_FINAL_DELAY;
            }
        break;
    case DERBY_STATE_FINAL_DELAY:
        if (sDerby->delay == 0)
        {
            sDerby->state = DERBY_STATE_START_EXIT;
        }
        else
        {
            sDerby->delay--;
        }
        break;
    case DERBY_STATE_START_EXIT:
        StartExitDerby();
        break;
    case DERBY_STATE_EXIT:
        ExitDerby();
        break;
    }
}

static void InitDerbyScreen(void)
{    
    int i;

    SetVBlankCallback(NULL);
    ResetAllBgsCoordinates();
    ResetVramOamAndBgCntRegs();
    ResetBgsAndClearDma3BusyFlags(0);
    GC_RAM_PTR(u8, 26) = FALSE;
    ResetTempTileDataBuffers();
    InitBgsFromTemplates(0, sDerbyBGtemplates, ARRAY_COUNT(sDerbyBGtemplates));
    SetBgTilemapBuffer(DERBY_BG_BASE, sDerbyBgBuffer);
    DecompressAndLoadBgGfxUsingHeap(DERBY_BG_BASE, Derby_BG_Bet_Img, 0x1940, 0, 0);
    CopyToBgTilemapBuffer(DERBY_BG_BASE, Derby_BG_Bet_Tilemap, 0, 0);
    ResetPaletteFade();
    LoadPalette(Derby_BG_Bet_Pal, 0, sizeof(Derby_BG_Bet_Pal));
    ResetSpriteData();
    FreeAllSpritePalettes();
    
    if (!FlagGet(DERBY_FLAG_RESET))
    {
        GetNewDerby();
    }
    InitiateRacers();
    for (i = DERBY_RACER_1; i < DERBY_RACER_COUNT; i++)
    {
        GetRacerSpeeds(sDerby->racerSpecies[i], i);
    }
    
    LoadSpritePalettes(sSpritePalettes);
    CreatePokemonSprites();
    CreateMenuData();
    CreateArrows();
    CreateCreditIcon();
    CreateCreditIconRed();
    CreateP10();
    gSprites[sDerby->P10SpriteId].invisible = TRUE;
    gSprites[sDerby->CreditIconSpriteId[1]].invisible = TRUE;
    CreateCreditSprites();
    SetCreditDigits(GetCoins());
    CreateBetSprites();
    SetBetDigits(0);
    CreatePotentialSprites();
    SetPotentialDigits(0);
    
    UpdatePokemonData();
    
    CopyBgTilemapBufferToVram(DERBY_BG_BASE);
    CopyBgTilemapBufferToVram(DERBY_MENUS);
    SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_MODE_0 | DISPCNT_OBJ_1D_MAP | DISPCNT_OBJ_ON | DISPCNT_BG2_ON);
    ShowBg(DERBY_BG_BASE);
    ShowBg(DERBY_MENUS);
    BeginNormalPaletteFade(0xFFFFFFFF, 0, 16, 0, RGB_BLACK);
    SetVBlankCallback(DerbyVBlankCallback);
    SetMainCallback2(DerbyMainCallback);
    CreateTask(DerbyMain, 1);
}

