# Game Corner Expansion for BPRE 1.0

Port of [Code here](https://github.com/agsmgmaster64/worldlinkdeluxe-ame/tree/gacha-expansion)
Adds Derby, Pinball, Voltorb flip, Blackjack, Flappy bird, gacha, snake, block stacker as mini games :)

https://private-user-images.githubusercontent.com/67435611/443478712-97bcd307-57d8-4b43-889d-12fd8c752ebf.gif?jwt=eyJ0eXAiOiJKV1QiLCJhbGciOiJIUzI1NiJ9.eyJpc3MiOiJnaXRodWIuY29tIiwiYXVkIjoicmF3LmdpdGh1YnVzZXJjb250ZW50LmNvbSIsImtleSI6ImtleTUiLCJleHAiOjE3OTY5MDQ4MzIsIm5iZiI6MTc5NjkwNDUzMiwicGF0aCI6Ii82NzQzNTYxMS80NDM0Nzg3MTItOTdiY2QzMDctNTdkOC00YjQzLTg4OWQtMTJmZDhjNzUyZWJmLmdpZj9YLUFtei1BbGdvcml0aG09QVdTNC1ITUFDLVNIQTI1NiZYLUFtei1DcmVkZW50aWFsPUFLSUFWQ09EWUxTQTUzUFFLNFpBJTJGMjAyNjEyMTAlMkZ1cy1lYXN0LTElMkZzMyUyRmF3czRfcmVxdWVzdCZYLUFtei1EYXRlPTIwMjYxMjEwVDEyMDg1MlomWC1BbXotRXhwaXJlcz0zMDAmWC1BbXotU2lnbmF0dXJlPWNkODg3Y2Q5NWU2ZWNiYTRkN2IzNGNhZmNiNjk3OGZmMTU4YzJlNGFlOWMzMTdmZjVkYzBkNGNjNjRhNjQ4OTImWC1BbXotU2lnbmVkSGVhZGVycz1ob3N0JnJlc3BvbnNlLWNvbnRlbnQtdHlwZT1pbWFnZSUyRmdpZiJ9.Heq3wAJ7C9QTSzwYbA-WGoqVjMjRIEZWWD1LO6I8vAY


## Install
- same build as CFRU. 
(Run python scripts//make.py if already set up tools.)

## Using the games in your own scripts
Every game has a ready-made subroutine in assembly/overworld_scripts/game_corner_scripts.s - fee, yes/no prompt, music, launch, payout:
    call GC_Play_Snake            @ then: release / end
Available: GC_Play_VoltorbFlip, Snake, FlappyBird, BlockStacker, BlackJack, Derby, Pachinko,
GC_Play_PinballMeowth / Diglett / Seel / Gengar, GC_Play_GachaBasic / Great / Ultra / Master.
Or launch a game directly:   callnative StartSnake  /  waitstate
(Pinball: PlayMeowthPinballGame etc.; Pachinko: PlayPachinko; Gacha: setvar VAR_0x8004, 1-4 first.)
Winnings of fee-based games come back in VAR_TEMP_4 (GAME_CORNER_VAR_WINNINGS).
Text is in strings/gc_text.string. The menu is GC_ShowGameMenu (setvar VAR_0x8004, page).

## Settings - include/game_corner_expansion.h
- Saved vars/flags: Flappy high score var 0x4029; Derby flags 0x4A7/0x4A8
  and vars 0x408C-0x4097. Set FLAPPY_VAR_HIGH_SCORE to 0 to disable saving.
- Gacha's won species is left in VAR_TEMP_5 for the script (VAR_TEMP_TRANSFERRED_SPECIES).

# CREDITS
- Shiny Miner (Ported to binary)
- AGSMGMaster64 (added additional configurations)
- Chris Piche (Original code)
