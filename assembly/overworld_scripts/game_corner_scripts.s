@ GC_Play_<Game>: subroutines for your own scripts (`call GC_Play_Snake`, then release/end). All need the COIN CASE.
@ GC_EventScript_PalletTestNPC: the Pallet Town test NPC (see `eventscripts`).

@ Minimal FireRed script macros (opcodes from pokefirered event.inc).

	.set FALSE, 0
	.set TRUE,  1
	.set NO,    0
	.set YES,   1
	.set VAR_RESULT,        0x800D
	.set VAR_0x8000,        0x8000
	.set VAR_0x8001,        0x8001
	.set VAR_0x8004,        0x8004
	.set VAR_TEMP_2,        0x4002
	.set VAR_TEMP_4,        0x4004
	.set ITEM_COIN_CASE,    260
	.set STR_VAR_1,         0
	.set STD_OBTAIN_ITEM,   0
	.set MSGBOX_DEFAULT,    4
	.set MSGBOX_YESNO,      5
	.set FADE_TO_BLACK,     1
	.set SE_SHOP,           248
	.set VAR_TEMP_3,        0x4003
	.set VAR_TEMP_5,        0x4005
	.set MUS_DUMMY,         0
	.set MUS_NONE,          0xFFFF
	.set MUS_GAME_CORNER,   273
	.set MUS_PEWTER,        314
	.set MUS_ROUTE1,        291
	.set MUS_POKE_CENTER,   303
	.set MUS_CINNABAR,      279
	.set MUS_OAK,           302
	.set MUS_POKE_JUMP,     326
	.set MUS_POKE_TOWER,    306
	.set MUS_SS_ANNE,       304

	.macro end
	.byte 0x02
	.endm
	.macro goto destination:req
	.byte 0x05
	.4byte \destination
	.endm
	.macro goto_if condition:req, destination:req
	.byte 0x06
	.byte \condition
	.4byte \destination
	.endm
	.macro callstd function:req
	.byte 0x09
	.byte \function
	.endm
	.macro loadword destIndex:req, value:req
	.byte 0x0f
	.byte \destIndex
	.4byte \value
	.endm
	.macro setvar destination:req, value:req
	.byte 0x16
	.2byte \destination
	.2byte \value
	.endm
	.macro setorcopyvar destination:req, source:req
	.byte 0x1a
	.2byte \destination
	.2byte \source
	.endm
	.macro compare var:req, value:req
	.byte 0x21
	.2byte \var
	.2byte \value
	.endm
	.macro callnative func:req
	.byte 0x23
	.4byte \func
	.endm
	.macro waitstate
	.byte 0x27
	.endm
	.macro delay frames:req
	.byte 0x28
	.2byte \frames
	.endm
	.macro playse song:req
	.byte 0x2f
	.2byte \song
	.endm
	.macro checkitem itemId:req, quantity=1
	.byte 0x47
	.2byte \itemId
	.2byte \quantity
	.endm
	.macro faceplayer
	.byte 0x5a
	.endm
	.macro closemessage
	.byte 0x68
	.endm
	.macro lockall
	.byte 0x69
	.endm
	.macro lock
	.byte 0x6a
	.endm
	.macro releaseall
	.byte 0x6b
	.endm
	.macro release
	.byte 0x6c
	.endm
	.macro buffernumberstring idx:req, input:req
	.byte 0x83
	.byte \idx
	.2byte \input
	.endm
	.macro fadescreen mode:req
	.byte 0x97
	.byte \mode
	.endm
	.macro checkcoins out:req
	.byte 0xb3
	.2byte \out
	.endm
	.macro addcoins count:req
	.byte 0xb4
	.2byte \count
	.endm
	.macro removecoins count:req
	.byte 0xb5
	.2byte \count
	.endm
	.macro showcoinsbox x:req, y:req
	.byte 0xc0
	.byte \x
	.byte \y
	.endm
	.macro hidecoinsbox x:req, y:req
	.byte 0xc1
	.byte \x
	.byte \y
	.endm
	.macro updatecoinsbox x:req, y:req
	.byte 0xc2
	.byte \x
	.byte \y
	.endm

	.macro msgbox text:req, type=MSGBOX_DEFAULT
	loadword 0, \text
	callstd \type
	.endm
	.macro giveitem item:req, amount=1
	setorcopyvar VAR_0x8000, \item
	setorcopyvar VAR_0x8001, \amount
	callstd STD_OBTAIN_ITEM
	.endm
	.macro goto_if_eq var:req, value:req, dest:req
	compare \var, \value
	goto_if 1, \dest
	.endm
	.macro goto_if_lt var:req, value:req, dest:req
	compare \var, \value
	goto_if 0, \dest
	.endm

	.macro return
	.byte 0x03
	.endm
	.macro call destination:req
	.byte 0x04
	.4byte \destination
	.endm
	.macro addvar destination:req, value:req
	.byte 0x17
	.2byte \destination
	.2byte \value
	.endm
	.macro subvar destination:req, value:req
	.byte 0x18
	.2byte \destination
	.2byte \value
	.endm
	.macro copyvar destination:req, source:req
	.byte 0x19
	.2byte \destination
	.2byte \source
	.endm
	.macro playbgm song:req, save:req
	.byte 0x33
	.2byte \song
	.byte \save
	.endm
	.macro savebgm song:req
	.byte 0x34
	.2byte \song
	.endm
	.macro fadedefaultbgm
	.byte 0x35
	.endm
	.macro waitmessage
	.byte 0x66
	.endm
	.macro bufferspeciesname idx:req, species:req
	.byte 0x7d
	.byte \idx
	.2byte \species
	.endm

@ Fixed fee charged in the script; winnings paid out from VAR_TEMP_4 afterwards
	.macro gc_paid_game name:req, cost:req, prompt:req, bgm:req, native:req
	.global \name
\name:
	checkitem ITEM_COIN_CASE, 1
	goto_if_eq VAR_RESULT, FALSE, GC_Common_NoCase
	checkcoins VAR_TEMP_2
	goto_if_lt VAR_TEMP_2, \cost, GC_Common_NotEnough
	showcoinsbox 1, 1
	msgbox \prompt, MSGBOX_YESNO
	closemessage
	goto_if_eq VAR_RESULT, NO, GC_Common_Cancel
	removecoins \cost
	updatecoinsbox 1, 1
	playse SE_SHOP
	delay 40
	hidecoinsbox 0, 5
	playbgm \bgm, FALSE
	callnative \native
	waitstate
	savebgm MUS_DUMMY
	fadedefaultbgm
	goto GC_Common_Payout
	.endm

@ Game that handles its own coins (Blackjack, Derby, Pachinko)
	.macro gc_free_game name:req, prompt:req, bgm:req, native:req
	.global \name
\name:
	checkitem ITEM_COIN_CASE, 1
	goto_if_eq VAR_RESULT, FALSE, GC_Common_NoCase
	msgbox \prompt, MSGBOX_YESNO
	closemessage
	goto_if_eq VAR_RESULT, NO, GC_Common_CancelNoBox
	playbgm \bgm, FALSE
	callnative \native
	waitstate
	savebgm MUS_DUMMY
	fadedefaultbgm
	return
	.endm

@ Gacha tiers: VAR_0x8004 = tier (1 basic, 2 great, 3 ultra, 4 master)
	.macro gc_gacha name:req, tier:req
	.global \name
\name:
	checkitem ITEM_COIN_CASE, 1
	goto_if_eq VAR_RESULT, FALSE, GC_Common_NoCase
	setvar VAR_0x8004, \tier
	setvar VAR_RESULT, 255
	playbgm MUS_CINNABAR, FALSE
	callnative StartGacha
	waitstate
	savebgm MUS_DUMMY
	fadedefaultbgm
	goto GC_Common_GachaResult
	.endm

	.text
	.align 2

	gc_paid_game GC_Play_Snake,            25,  GC_Text_PromptSnake,   MUS_NONE,        StartSnake
	gc_paid_game GC_Play_FlappyBird,       25,  GC_Text_PromptFlappy,  MUS_NONE,        StartFlappyBird
	gc_paid_game GC_Play_BlockStacker,     25,  GC_Text_PromptBlocks,  MUS_GAME_CORNER, StartBlockStacker
	gc_paid_game GC_Play_PinballMeowth,    25,  GC_Text_PromptMeowth,  MUS_POKE_CENTER, PlayMeowthPinballGame
	gc_paid_game GC_Play_PinballDiglett,   50,  GC_Text_PromptDiglett, MUS_POKE_JUMP,   PlayDiglettPinballGame
	gc_paid_game GC_Play_PinballSeel,      25,  GC_Text_PromptSeel,    MUS_SS_ANNE,     PlaySeelPinballGame
	gc_paid_game GC_Play_PinballGengar,    100, GC_Text_PromptGengar,  MUS_POKE_TOWER,  PlayGengarPinballGame

	gc_free_game GC_Play_BlackJack,  GC_Text_PromptBlackjack, MUS_GAME_CORNER, StartBlackJack
	gc_free_game GC_Play_Derby,      GC_Text_PromptDerby,     MUS_PEWTER,      StartDerby
	gc_free_game GC_Play_Pachinko,   GC_Text_PromptPachinko,  MUS_ROUTE1,      PlayPachinko

	gc_gacha GC_Play_GachaBasic,  1
	gc_gacha GC_Play_GachaGreat,  2
	gc_gacha GC_Play_GachaUltra,  3
	gc_gacha GC_Play_GachaMaster, 4

	.global GC_Play_VoltorbFlip
GC_Play_VoltorbFlip:
	checkitem ITEM_COIN_CASE, 1
	goto_if_eq VAR_RESULT, FALSE, GC_Common_NoCase
	checkcoins VAR_TEMP_2
	goto_if_lt VAR_TEMP_2, 50, GC_Common_NotEnough
	showcoinsbox 1, 1
	msgbox GC_Text_AskPlay, MSGBOX_YESNO
	closemessage
	goto_if_eq VAR_RESULT, NO, GC_Common_Cancel
	removecoins 50
	updatecoinsbox 1, 1
	playse SE_SHOP
	delay 40
	hidecoinsbox 0, 5
	setvar VAR_TEMP_4, 0
GC_VF_Launch:
	playbgm MUS_OAK, FALSE
	fadescreen FADE_TO_BLACK
	callnative GC_StartVoltorbFlip
	waitstate
	savebgm MUS_DUMMY
	fadedefaultbgm
	goto_if_eq VAR_RESULT, FALSE, GC_VF_Lost
	showcoinsbox 1, 1
	buffernumberstring STR_VAR_1, VAR_TEMP_4
	msgbox GC_Text_KeepGoing, MSGBOX_YESNO
	closemessage
	goto_if_eq VAR_RESULT, NO, GC_VF_CashOut
	hidecoinsbox 0, 5
	goto GC_VF_Launch
GC_VF_CashOut:
	goto GC_Common_Payout
GC_VF_Lost:
	setvar VAR_TEMP_4, 0
	msgbox GC_Text_ComeAgain, MSGBOX_DEFAULT
	return

GC_Common_Payout:
	goto_if_eq VAR_TEMP_4, 0, GC_Common_NoWinnings
	showcoinsbox 1, 1
	buffernumberstring STR_VAR_1, VAR_TEMP_4
	msgbox GC_Text_YouWon, MSGBOX_DEFAULT
	waitmessage
	addcoins VAR_TEMP_4
	setvar VAR_TEMP_4, 0
	updatecoinsbox 1, 1
	playse SE_SHOP
	delay 40
	hidecoinsbox 0, 5
	closemessage
	return
GC_Common_NoWinnings:
	hidecoinsbox 0, 5
	closemessage
	return

GC_Common_NoCase:
	msgbox GC_Text_NoCoinCase, MSGBOX_DEFAULT
	return

GC_Common_NotEnough:
	msgbox GC_Text_NotEnough, MSGBOX_DEFAULT
	return

GC_Common_Cancel:
	hidecoinsbox 0, 5
GC_Common_CancelNoBox:
	msgbox GC_Text_Declined, MSGBOX_DEFAULT
	return

GC_Common_GachaResult:
	goto_if_eq VAR_RESULT, 0, GC_Gacha_Party
	goto_if_eq VAR_RESULT, 1, GC_Gacha_PC
	return
GC_Gacha_Party:
	bufferspeciesname STR_VAR_1, VAR_TEMP_5
	msgbox GC_Text_GachaParty, MSGBOX_DEFAULT
	return
GC_Gacha_PC:
	bufferspeciesname STR_VAR_1, VAR_TEMP_5
	msgbox GC_Text_GachaPC, MSGBOX_DEFAULT
	return

	.global GC_EventScript_PalletTestNPC
GC_EventScript_PalletTestNPC:
	lock
	faceplayer
	checkitem ITEM_COIN_CASE, 1
	goto_if_eq VAR_RESULT, TRUE, GC_Pallet_HasCase
	msgbox GC_Text_GiveCase, MSGBOX_DEFAULT
	giveitem ITEM_COIN_CASE
	addcoins 500
	msgbox GC_Text_GaveCoins, MSGBOX_DEFAULT
	goto GC_Pallet_AskPlay

GC_Pallet_HasCase:
	checkcoins VAR_TEMP_2
	goto_if_lt VAR_TEMP_2, 100, GC_Pallet_TopUp
	goto GC_Pallet_AskPlay

GC_Pallet_TopUp:
	addcoins 500
	msgbox GC_Text_TopUp, MSGBOX_DEFAULT
	goto GC_Pallet_AskPlay

GC_Pallet_AskPlay:
	msgbox GC_Text_WhichGame, MSGBOX_YESNO
	closemessage
	goto_if_eq VAR_RESULT, NO, GC_Pallet_Bye
	setvar VAR_TEMP_3, 0

GC_Pallet_ShowMenu:
	copyvar VAR_0x8004, VAR_TEMP_3
	callnative GC_ShowGameMenu
	waitstate
	goto_if_eq VAR_RESULT, 255, GC_Pallet_Bye
	goto_if_eq VAR_RESULT, 100, GC_Pallet_NextPage
	goto_if_eq VAR_RESULT, 101, GC_Pallet_PrevPage
	goto_if_eq VAR_RESULT, 0, GC_Pallet_RunVoltorb
	goto_if_eq VAR_RESULT, 1, GC_Pallet_RunSnake
	goto_if_eq VAR_RESULT, 2, GC_Pallet_RunFlappy
	goto_if_eq VAR_RESULT, 3, GC_Pallet_RunBlocks
	goto_if_eq VAR_RESULT, 4, GC_Pallet_RunBlackjack
	goto_if_eq VAR_RESULT, 5, GC_Pallet_RunDerby
	goto_if_eq VAR_RESULT, 6, GC_Pallet_RunMeowth
	goto_if_eq VAR_RESULT, 7, GC_Pallet_RunDiglett
	goto_if_eq VAR_RESULT, 8, GC_Pallet_RunSeel
	goto_if_eq VAR_RESULT, 9, GC_Pallet_RunGengar
	goto_if_eq VAR_RESULT, 10, GC_Pallet_RunPachinko
	goto_if_eq VAR_RESULT, 11, GC_Pallet_RunGachaBasic
	goto_if_eq VAR_RESULT, 12, GC_Pallet_RunGachaGreat
	goto_if_eq VAR_RESULT, 13, GC_Pallet_RunGachaUltra
	goto_if_eq VAR_RESULT, 14, GC_Pallet_RunGachaMaster
	goto GC_Pallet_ShowMenu

GC_Pallet_NextPage:
	addvar VAR_TEMP_3, 1
	goto GC_Pallet_ShowMenu
GC_Pallet_PrevPage:
	subvar VAR_TEMP_3, 1
	goto GC_Pallet_ShowMenu

GC_Pallet_RunVoltorb:
	call GC_Play_VoltorbFlip
	goto GC_Pallet_ShowMenu
GC_Pallet_RunSnake:
	call GC_Play_Snake
	goto GC_Pallet_ShowMenu
GC_Pallet_RunFlappy:
	call GC_Play_FlappyBird
	goto GC_Pallet_ShowMenu
GC_Pallet_RunBlocks:
	call GC_Play_BlockStacker
	goto GC_Pallet_ShowMenu
GC_Pallet_RunBlackjack:
	call GC_Play_BlackJack
	goto GC_Pallet_ShowMenu
GC_Pallet_RunDerby:
	call GC_Play_Derby
	goto GC_Pallet_ShowMenu
GC_Pallet_RunMeowth:
	call GC_Play_PinballMeowth
	goto GC_Pallet_ShowMenu
GC_Pallet_RunDiglett:
	call GC_Play_PinballDiglett
	goto GC_Pallet_ShowMenu
GC_Pallet_RunSeel:
	call GC_Play_PinballSeel
	goto GC_Pallet_ShowMenu
GC_Pallet_RunGengar:
	call GC_Play_PinballGengar
	goto GC_Pallet_ShowMenu
GC_Pallet_RunPachinko:
	call GC_Play_Pachinko
	goto GC_Pallet_ShowMenu
GC_Pallet_RunGachaBasic:
	call GC_Play_GachaBasic
	goto GC_Pallet_ShowMenu
GC_Pallet_RunGachaGreat:
	call GC_Play_GachaGreat
	goto GC_Pallet_ShowMenu
GC_Pallet_RunGachaUltra:
	call GC_Play_GachaUltra
	goto GC_Pallet_ShowMenu
GC_Pallet_RunGachaMaster:
	call GC_Play_GachaMaster
	goto GC_Pallet_ShowMenu

GC_Pallet_Bye:
	msgbox GC_Text_Declined, MSGBOX_DEFAULT
	release
	end
