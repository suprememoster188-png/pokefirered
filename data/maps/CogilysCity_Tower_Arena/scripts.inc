CogilysCity_Tower_Arena_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, CogilysCity_Tower_Arena_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, CogilysCity_Tower_Arena_OnFrame
	.byte 0

CogilysCity_Tower_Arena_OnTransition::
	setflag FLAG_TEMP_2
	setflag FLAG_TEMP_3
	setflag FLAG_TEMP_4
	call_if_eq VAR_COGILYS_MODE, 2, CogilysCity_Tower_Arena_EventScript_ShowPartner
	end

CogilysCity_Tower_Arena_EventScript_ShowPartner::
	clearflag FLAG_TEMP_4
	return

CogilysCity_Tower_Arena_OnFrame::
	map_script_2 VAR_COGILYS_TOURNAMENT, 1, CogilysCity_Tower_Arena_EventScript_Tournament
	.2byte 0

CogilysCity_Tower_Arena_EventScript_Tournament::
	lockall
	setvar VAR_COGILYS_TOURNAMENT, 2
	setvar VAR_TEMP_1, 0
	applymovement LOCALID_PLAYER, CogilysCity_Tower_Arena_Movement_FaceUp
	waitmovement 0
	msgbox CogilysCity_Tower_Arena_Text_Open
	goto CogilysCity_Tower_Arena_EventScript_NextRound

CogilysCity_Tower_Arena_EventScript_NextRound::
	addvar VAR_TEMP_1, 1
	special Cogilys_NextOpponent
	playse SE_DING_DONG
	waitse
	call_if_eq VAR_TEMP_1, 6, CogilysCity_Tower_Arena_EventScript_Final
	call_if_eq VAR_COGILYS_MODE, 2, CogilysCity_Tower_Arena_EventScript_EnterPair
	call_if_ne VAR_COGILYS_MODE, 2, CogilysCity_Tower_Arena_EventScript_EnterSingle
	closemessage
	special Cogilys_StartBattle
	waitstate
	special Cogilys_FinishBattle
	goto_if_eq VAR_RESULT, FALSE, CogilysCity_Tower_Arena_EventScript_Lost
	call_if_eq VAR_COGILYS_MODE, 2, CogilysCity_Tower_Arena_EventScript_LeavePair
	call_if_ne VAR_COGILYS_MODE, 2, CogilysCity_Tower_Arena_EventScript_LeaveSingle
	goto_if_ge VAR_TEMP_1, 6, CogilysCity_Tower_Arena_EventScript_Won
	addmoney 500
	playse SE_SHOP
	msgbox CogilysCity_Tower_Arena_Text_RoundWon
	goto CogilysCity_Tower_Arena_EventScript_NextRound

CogilysCity_Tower_Arena_EventScript_Final::
	msgbox CogilysCity_Tower_Arena_Text_Final
	return

CogilysCity_Tower_Arena_EventScript_EnterSingle::
	addobject LOCALID_COGILYS_OPPONENT
	msgbox CogilysCity_Tower_Arena_Text_Enter
	closemessage
	applymovement LOCALID_COGILYS_OPPONENT, CogilysCity_Tower_Arena_Movement_Enter
	waitmovement 0
	call CogilysCity_Tower_Arena_EventScript_Taunt
	return

CogilysCity_Tower_Arena_EventScript_LeaveSingle::
	applymovement LOCALID_COGILYS_OPPONENT, CogilysCity_Tower_Arena_Movement_Leave
	waitmovement 0
	removeobject LOCALID_COGILYS_OPPONENT
	return

CogilysCity_Tower_Arena_EventScript_EnterPair::
	addobject LOCALID_COGILYS_OPPONENT_A
	addobject LOCALID_COGILYS_OPPONENT_B
	call_if_eq VAR_TEMP_1, 1, CogilysCity_Tower_Arena_EventScript_PresentPartner
	msgbox CogilysCity_Tower_Arena_Text_EnterPair
	closemessage
	applymovement LOCALID_COGILYS_OPPONENT_A, CogilysCity_Tower_Arena_Movement_Enter
	applymovement LOCALID_COGILYS_OPPONENT_B, CogilysCity_Tower_Arena_Movement_Enter
	waitmovement 0
	call CogilysCity_Tower_Arena_EventScript_Taunt
	return

CogilysCity_Tower_Arena_EventScript_LeavePair::
	applymovement LOCALID_COGILYS_OPPONENT_A, CogilysCity_Tower_Arena_Movement_Leave
	applymovement LOCALID_COGILYS_OPPONENT_B, CogilysCity_Tower_Arena_Movement_Leave
	waitmovement 0
	removeobject LOCALID_COGILYS_OPPONENT_A
	removeobject LOCALID_COGILYS_OPPONENT_B
	return

CogilysCity_Tower_Arena_EventScript_PresentPartner::
	msgbox CogilysCity_Tower_Arena_Text_Partner
	return

CogilysCity_Tower_Arena_EventScript_Taunt::
	random 4
	switch VAR_RESULT
	case 0, CogilysCity_Tower_Arena_EventScript_Taunt1
	case 1, CogilysCity_Tower_Arena_EventScript_Taunt2
	case 2, CogilysCity_Tower_Arena_EventScript_Taunt3
	msgbox CogilysCity_Tower_Arena_Text_Taunt4
	return

CogilysCity_Tower_Arena_EventScript_Taunt1::
	msgbox CogilysCity_Tower_Arena_Text_Taunt1
	return

CogilysCity_Tower_Arena_EventScript_Taunt2::
	msgbox CogilysCity_Tower_Arena_Text_Taunt2
	return

CogilysCity_Tower_Arena_EventScript_Taunt3::
	msgbox CogilysCity_Tower_Arena_Text_Taunt3
	return

CogilysCity_Tower_Arena_EventScript_Won::
	addmoney 500
	msgbox CogilysCity_Tower_Arena_Text_TournamentWon
	closemessage
	setvar VAR_COGILYS_TOURNAMENT, 3
	warp MAP_COGILYS_CITY_TOWER_LOBBY, 4, 11
	waitstate
	end

CogilysCity_Tower_Arena_EventScript_Lost::
	msgbox CogilysCity_Tower_Arena_Text_Lost
	closemessage
	setvar VAR_COGILYS_TOURNAMENT, 4
	warp MAP_COGILYS_CITY_TOWER_LOBBY, 4, 11
	waitstate
	end

CogilysCity_Tower_Arena_Movement_FaceUp::
	walk_in_place_faster_up
	step_end

CogilysCity_Tower_Arena_Movement_Enter::
	walk_down
	walk_down
	walk_down
	walk_down
	step_end

CogilysCity_Tower_Arena_Movement_Leave::
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

CogilysCity_Tower_Arena_EventScript_Fan1::
	msgbox CogilysCity_Tower_Arena_Text_Fan1, MSGBOX_NPC
	end

CogilysCity_Tower_Arena_EventScript_Fan2::
	msgbox CogilysCity_Tower_Arena_Text_Fan2, MSGBOX_NPC
	end

CogilysCity_Tower_Arena_EventScript_Fan3::
	msgbox CogilysCity_Tower_Arena_Text_Fan3, MSGBOX_NPC
	end

CogilysCity_Tower_Arena_EventScript_Fan4::
	msgbox CogilysCity_Tower_Arena_Text_Fan4, MSGBOX_NPC
	end

