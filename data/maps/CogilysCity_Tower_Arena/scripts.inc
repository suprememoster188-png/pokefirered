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
	call CogilysCity_Tower_Arena_EventScript_CameraToMat
	msgbox CogilysCity_Tower_Arena_Text_Open
	goto CogilysCity_Tower_Arena_EventScript_FirstRound

@ Every battle: the camera shows the whole mat, the two sides walk in from
@ opposite ends, stop on their marks and the battle begins.
CogilysCity_Tower_Arena_EventScript_NextRound::
	call CogilysCity_Tower_Arena_EventScript_CameraToMat
CogilysCity_Tower_Arena_EventScript_FirstRound::
	addvar VAR_TEMP_1, 1
	special Cogilys_NextOpponent
	playse SE_DING_DONG
	waitse
	call_if_eq VAR_TEMP_1, 6, CogilysCity_Tower_Arena_EventScript_Final
	call_if_eq VAR_COGILYS_MODE, 2, CogilysCity_Tower_Arena_EventScript_EnterPair
	call_if_ne VAR_COGILYS_MODE, 2, CogilysCity_Tower_Arena_EventScript_EnterSingle
	call CogilysCity_Tower_Arena_EventScript_Taunt
	msgbox CogilysCity_Tower_Arena_Text_Begin
	closemessage
	applymovement LOCALID_CAMERA, CogilysCity_Tower_Arena_Movement_CameraBack
	waitmovement 0
	special RemoveCameraObject
	special Cogilys_StartBattle
	waitstate
	special Cogilys_FinishBattle
	goto_if_eq VAR_RESULT, FALSE, CogilysCity_Tower_Arena_EventScript_Lost
	goto_if_ge VAR_TEMP_1, 6, CogilysCity_Tower_Arena_EventScript_Won
	addmoney 500
	playse SE_SHOP
	msgbox CogilysCity_Tower_Arena_Text_RoundWon
	closemessage
	call_if_eq VAR_COGILYS_MODE, 2, CogilysCity_Tower_Arena_EventScript_LeavePair
	call_if_ne VAR_COGILYS_MODE, 2, CogilysCity_Tower_Arena_EventScript_LeaveSingle
	goto CogilysCity_Tower_Arena_EventScript_NextRound

CogilysCity_Tower_Arena_EventScript_CameraToMat::
	special SpawnCameraObject
	applymovement LOCALID_CAMERA, CogilysCity_Tower_Arena_Movement_CameraToMat
	waitmovement 0
	return

CogilysCity_Tower_Arena_EventScript_Final::
	playbgm MUS_ENCOUNTER_RIVAL, 0
	msgbox CogilysCity_Tower_Arena_Text_Final
	return

CogilysCity_Tower_Arena_EventScript_EnterSingle::
	msgbox CogilysCity_Tower_Arena_Text_Enter
	closemessage
	addobject LOCALID_COGILYS_OPPONENT
	applymovement LOCALID_PLAYER, CogilysCity_Tower_Arena_Movement_EnterLeft
	applymovement LOCALID_COGILYS_OPPONENT, CogilysCity_Tower_Arena_Movement_EnterRight
	waitmovement 0
	waitmovement LOCALID_PLAYER
	delay 15
	playse SE_PIN
	applymovement LOCALID_COGILYS_OPPONENT, CogilysCity_Tower_Arena_Movement_Ready
	waitmovement 0
	return

CogilysCity_Tower_Arena_EventScript_LeaveSingle::
	applymovement LOCALID_COGILYS_OPPONENT, CogilysCity_Tower_Arena_Movement_LeaveRight
	applymovement LOCALID_PLAYER, CogilysCity_Tower_Arena_Movement_LeaveLeft
	waitmovement 0
	waitmovement LOCALID_COGILYS_OPPONENT
	removeobject LOCALID_COGILYS_OPPONENT
	return

CogilysCity_Tower_Arena_EventScript_EnterPair::
	call_if_eq VAR_TEMP_1, 1, CogilysCity_Tower_Arena_EventScript_PresentPartner
	msgbox CogilysCity_Tower_Arena_Text_EnterPair
	closemessage
	addobject LOCALID_COGILYS_OPPONENT_A
	addobject LOCALID_COGILYS_OPPONENT_B
	applymovement LOCALID_COGILYS_PARTNER, CogilysCity_Tower_Arena_Movement_EnterLeft
	applymovement LOCALID_PLAYER, CogilysCity_Tower_Arena_Movement_EnterLeft
	applymovement LOCALID_COGILYS_OPPONENT_A, CogilysCity_Tower_Arena_Movement_EnterRight
	applymovement LOCALID_COGILYS_OPPONENT_B, CogilysCity_Tower_Arena_Movement_EnterRight
	waitmovement 0
	waitmovement LOCALID_PLAYER
	delay 15
	playse SE_PIN
	applymovement LOCALID_COGILYS_OPPONENT_A, CogilysCity_Tower_Arena_Movement_Ready
	applymovement LOCALID_COGILYS_OPPONENT_B, CogilysCity_Tower_Arena_Movement_Ready
	waitmovement 0
	return

CogilysCity_Tower_Arena_EventScript_LeavePair::
	applymovement LOCALID_COGILYS_OPPONENT_A, CogilysCity_Tower_Arena_Movement_LeaveRight
	applymovement LOCALID_COGILYS_OPPONENT_B, CogilysCity_Tower_Arena_Movement_LeaveRightB
	applymovement LOCALID_COGILYS_PARTNER, CogilysCity_Tower_Arena_Movement_LeaveLeftB
	applymovement LOCALID_PLAYER, CogilysCity_Tower_Arena_Movement_LeaveLeft
	waitmovement 0
	waitmovement LOCALID_COGILYS_PARTNER
	waitmovement LOCALID_COGILYS_OPPONENT_B
	removeobject LOCALID_COGILYS_OPPONENT_A
	removeobject LOCALID_COGILYS_OPPONENT_B
	return

CogilysCity_Tower_Arena_EventScript_PresentPartner::
	msgbox CogilysCity_Tower_Arena_Text_Partner
	return

CogilysCity_Tower_Arena_EventScript_Taunt::
	special Cogilys_PickTaunt
	switch VAR_RESULT
	case 0, CogilysCity_Tower_Arena_EventScript_Taunt1
	case 1, CogilysCity_Tower_Arena_EventScript_Taunt2
	case 2, CogilysCity_Tower_Arena_EventScript_Taunt3
	case 3, CogilysCity_Tower_Arena_EventScript_Taunt4
	case 4, CogilysCity_Tower_Arena_EventScript_Taunt5
	case 5, CogilysCity_Tower_Arena_EventScript_Taunt6
	case 6, CogilysCity_Tower_Arena_EventScript_Taunt7
	case 7, CogilysCity_Tower_Arena_EventScript_Taunt8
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

CogilysCity_Tower_Arena_EventScript_Taunt4::
	msgbox CogilysCity_Tower_Arena_Text_Taunt4
	return

CogilysCity_Tower_Arena_EventScript_Taunt5::
	msgbox CogilysCity_Tower_Arena_Text_Taunt5
	return

CogilysCity_Tower_Arena_EventScript_Taunt6::
	msgbox CogilysCity_Tower_Arena_Text_Taunt6
	return

CogilysCity_Tower_Arena_EventScript_Taunt7::
	msgbox CogilysCity_Tower_Arena_Text_Taunt7
	return

CogilysCity_Tower_Arena_EventScript_Taunt8::
	msgbox CogilysCity_Tower_Arena_Text_Taunt8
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

CogilysCity_Tower_Arena_Movement_CameraToMat::
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	step_end

CogilysCity_Tower_Arena_Movement_CameraBack::
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_down
	step_end

CogilysCity_Tower_Arena_Movement_EnterLeft::
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_right
	delay_16
	step_end

CogilysCity_Tower_Arena_Movement_EnterRight::
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_left
	delay_16
	step_end

CogilysCity_Tower_Arena_Movement_Ready::
	emote_exclamation_mark
	delay_16
	delay_16
	step_end

CogilysCity_Tower_Arena_Movement_LeaveLeft::
	walk_fast_left
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	face_down
	step_end

CogilysCity_Tower_Arena_Movement_LeaveRight::
	walk_fast_right
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	face_down
	step_end

CogilysCity_Tower_Arena_Movement_LeaveLeftB::
	delay_16
	delay_16
	walk_fast_left
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	face_down
	step_end

CogilysCity_Tower_Arena_Movement_LeaveRightB::
	delay_16
	delay_16
	walk_fast_right
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	face_down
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

