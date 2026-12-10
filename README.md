# Game Corner Expansion for BPRE 1.0

Port of [Code here](https://github.com/agsmgmaster64/worldlinkdeluxe-ame/tree/gacha-expansion)
Adds Derby, Pinball, Voltorb flip, Blackjack, Flappy bird, gacha, snake, block stacker as mini games :)



https://github.com/user-attachments/assets/ab7cf210-d3f9-4c88-9d02-455dd0f12be1



## Install
- same build as CFRU. 
(Run python scripts//make.py if already set up tools.)

## Using the games in your own scripts
(Just check which offset to callasm from offsets.ini by refering assembly/overworld_scripts/game_corner_scripts.s . I'm too lazy to say anything else, below info is about the custom macros if you don't wanna go callasm way.)
Every game has a ready-made subroutine in assembly/overworld_scripts/game_corner_scripts.s - fee, yes/no prompt, music, launch, payout:
    call GC_Play_Snake            @ then: release / end
Available: GC_Play_VoltorbFlip, Snake, FlappyBird, BlockStacker, BlackJack, Derby, Pachinko,
GC_Play_PinballMeowth / Diglett / Seel / Gengar, GC_Play_GachaBasic / Great / Ultra / Master.
Or launch a game directly:   callnative StartSnake  /  waitstate
(Pinball: PlayMeowthPinballGame etc.; Pachinko: PlayPachinko; Gacha: setvar VAR_0x8004, 1-4 first.)
Winnings of fee-based games come back in VAR_TEMP_4 (GAME_CORNER_VAR_WINNINGS).
Text is in strings/gc_text.string. The menu is GC_ShowGameMenu (setvar VAR_0x8004, page).

## Settings - include/new/game_corner_expansion.h
- Saved vars/flags: Flappy high score var 0x4029; Derby flags 0x4A7/0x4A8
  and vars 0x408C-0x4097. Set FLAPPY_VAR_HIGH_SCORE to 0 to disable saving.
- Gacha's won species is left in VAR_TEMP_5 for the script (VAR_TEMP_TRANSFERRED_SPECIES).

# CREDITS
- Shiny Miner (Ported to binary)
- AGSMGMaster64 (added additional configurations)
- Chris Piche (Original code)
