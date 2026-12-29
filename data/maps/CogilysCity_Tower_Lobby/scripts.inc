CogilysCity_Tower_Lobby_MapScripts::
	map_script MAP_SCRIPT_ON_FRAME_TABLE, CogilysCity_Tower_Lobby_OnFrame
	.byte 0

CogilysCity_Tower_Lobby_OnFrame::
	map_script_2 VAR_COGILYS_TOURNAMENT, 3, CogilysCity_Tower_Lobby_EventScript_Champion
	map_script_2 VAR_COGILYS_TOURNAMENT, 4, CogilysCity_Tower_Lobby_EventScript_Eliminated
	.2byte 0

CogilysCity_Tower_Lobby_EventScript_Receptionist::
	lock
	faceplayer
	msgbox CogilysCity_Tower_Lobby_Text_Welcome
	goto CogilysCity_Tower_Lobby_EventScript_Menu

CogilysCity_Tower_Lobby_EventScript_Computer::
	lockall
	playse SE_PC_LOGIN
	msgbox CogilysCity_Tower_Lobby_Text_ComputerOn
	goto CogilysCity_Tower_Lobby_EventScript_Menu

CogilysCity_Tower_Lobby_EventScript_Menu::
	msgbox CogilysCity_Tower_Lobby_Text_WantToJoin, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CogilysCity_Tower_Lobby_EventScript_Bye
CogilysCity_Tower_Lobby_EventScript_ChooseMode::
	message CogilysCity_Tower_Lobby_Text_WhichMode
	waitmessage
	multichoice 0, 0, MULTICHOICE_COGILYS_TOURNAMENT, FALSE
	goto_if_ge VAR_RESULT, 3, CogilysCity_Tower_Lobby_EventScript_Bye
	copyvar VAR_0x8004, VAR_RESULT
	setvar VAR_0x8005, TRUE
	call_if_eq VAR_0x8004, 0, CogilysCity_Tower_Lobby_EventScript_ExplainSingle
	call_if_eq VAR_0x8004, 1, CogilysCity_Tower_Lobby_EventScript_ExplainDouble
	call_if_eq VAR_0x8004, 2, CogilysCity_Tower_Lobby_EventScript_ExplainPartner
	special Cogilys_CheckEntry
	goto_if_eq VAR_RESULT, 1, CogilysCity_Tower_Lobby_EventScript_NeedTwo
	goto_if_eq VAR_RESULT, 2, CogilysCity_Tower_Lobby_EventScript_NoRoom
	showmoneybox 0, 0
	msgbox CogilysCity_Tower_Lobby_Text_ConfirmPrice, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CogilysCity_Tower_Lobby_EventScript_CancelMoney
	checkmoney 1000
	goto_if_eq VAR_RESULT, FALSE, CogilysCity_Tower_Lobby_EventScript_NoMoney
	removemoney 1000
	updatemoneybox
	playse SE_SHOP
	waitse
	msgbox CogilysCity_Tower_Lobby_Text_GoIn
	hidemoneybox
	closemessage
	copyvar VAR_COGILYS_MODE, VAR_0x8004
	special Cogilys_BeginTournament
	setvar VAR_COGILYS_TOURNAMENT, 1
	goto_if_eq VAR_COGILYS_MODE, 2, CogilysCity_Tower_Lobby_EventScript_WarpWithPartner
	warp MAP_COGILYS_CITY_TOWER_ARENA, 2, 3
	waitstate
	end

CogilysCity_Tower_Lobby_EventScript_WarpWithPartner::
	warp MAP_COGILYS_CITY_TOWER_ARENA, 2, 3
	waitstate
	end

CogilysCity_Tower_Lobby_EventScript_ExplainSingle::
	msgbox CogilysCity_Tower_Lobby_Text_ExplainSingle
	return

CogilysCity_Tower_Lobby_EventScript_ExplainDouble::
	msgbox CogilysCity_Tower_Lobby_Text_ExplainDouble
	return

CogilysCity_Tower_Lobby_EventScript_ExplainPartner::
	msgbox CogilysCity_Tower_Lobby_Text_ExplainPartner
	return

CogilysCity_Tower_Lobby_EventScript_NeedTwo::
	msgbox CogilysCity_Tower_Lobby_Text_NeedTwo
	goto CogilysCity_Tower_Lobby_EventScript_ChooseMode

CogilysCity_Tower_Lobby_EventScript_NoRoom::
	msgbox CogilysCity_Tower_Lobby_Text_NoRoom
	releaseall
	end

CogilysCity_Tower_Lobby_EventScript_NoMoney::
	msgbox CogilysCity_Tower_Lobby_Text_NoMoney
	hidemoneybox
	releaseall
	end

CogilysCity_Tower_Lobby_EventScript_CancelMoney::
	hidemoneybox
CogilysCity_Tower_Lobby_EventScript_Bye::
	msgbox CogilysCity_Tower_Lobby_Text_Bye
	releaseall
	end

CogilysCity_Tower_Lobby_EventScript_Champion::
	lockall
	setvar VAR_COGILYS_TOURNAMENT, 0
	applymovement LOCALID_PLAYER, CogilysCity_Tower_Lobby_Movement_FaceUp
	waitmovement 0
	msgbox CogilysCity_Tower_Lobby_Text_Champion
	special Cogilys_GivePrize
	copyvar VAR_TEMP_1, VAR_RESULT
	playfanfare MUS_OBTAIN_KEY_ITEM
	message CogilysCity_Tower_Lobby_Text_GotPrize
	waitmessage
	waitfanfare
	call_if_eq VAR_TEMP_1, 1, CogilysCity_Tower_Lobby_EventScript_SentToPC
	msgbox CogilysCity_Tower_Lobby_Text_PrizeMoney
	addmoney 3000
	msgbox CogilysCity_Tower_Lobby_Text_ComeBack
	releaseall
	end

CogilysCity_Tower_Lobby_EventScript_SentToPC::
	msgbox CogilysCity_Tower_Lobby_Text_SentToPC
	return

CogilysCity_Tower_Lobby_EventScript_Eliminated::
	lockall
	setvar VAR_COGILYS_TOURNAMENT, 0
	applymovement LOCALID_PLAYER, CogilysCity_Tower_Lobby_Movement_FaceUp
	waitmovement 0
	msgbox CogilysCity_Tower_Lobby_Text_Eliminated
	releaseall
	end

CogilysCity_Tower_Lobby_Movement_FaceUp::
	walk_in_place_faster_up
	step_end

CogilysCity_Tower_Lobby_EventScript_Guard::
	msgbox CogilysCity_Tower_Lobby_Text_Guard, MSGBOX_NPC
	end

CogilysCity_Tower_Lobby_EventScript_Gentleman::
	msgbox CogilysCity_Tower_Lobby_Text_Gentleman, MSGBOX_NPC
	end

CogilysCity_Tower_Lobby_EventScript_Lass::
	msgbox CogilysCity_Tower_Lobby_Text_Lass, MSGBOX_NPC
	end

CogilysCity_Tower_Lobby_EventScript_Hiker::
	msgbox CogilysCity_Tower_Lobby_Text_Hiker, MSGBOX_NPC
	end

CogilysCity_Tower_Lobby_EventScript_LooseKenedy::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_RAICHU, CRY_MODE_NORMAL
	msgbox CogilysCity_Tower_Lobby_Text_LooseKenedy
	waitmoncry
	release
	end

