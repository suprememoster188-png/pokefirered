CogilysRoute_MapScripts::
	.byte 0

CogilysRoute_EventScript_WestSign::
	msgbox CogilysRoute_Text_WestSign, MSGBOX_SIGN
	end

CogilysRoute_EventScript_EastSign::
	msgbox CogilysRoute_Text_EastSign, MSGBOX_SIGN
	end

CogilysRoute_EventScript_ItemRareCandy::
	finditem ITEM_RARE_CANDY
	end

CogilysRoute_EventScript_ItemUltraBall::
	finditem ITEM_ULTRA_BALL, 3
	end

CogilysRoute_EventScript_Guard::
	lock
	faceplayer
	goto_if_eq VAR_COGILYS_GATE, 1, Route7_EventScript_CogilysOpenSide
	special Cogilys_CountBadges
	goto_if_ge VAR_RESULT, 5, Route7_EventScript_CogilysWelcome
	msgbox Route7_Text_CogilysClosed
	release
	end

Route7_EventScript_CogilysOpenSide::
	msgbox CogilysRoute_Text_Open
	release
	end

CogilysRoute_EventScript_Gate::
	lockall
	special Cogilys_CountBadges
	goto_if_ge VAR_RESULT, 5, Route7_EventScript_CogilysWelcome
	playse SE_PIN
	msgbox Route7_Text_CogilysClosed
	closemessage
	applymovement LOCALID_PLAYER, CogilysRoute_Movement_StepBack
	waitmovement 0
	releaseall
	end

CogilysRoute_Movement_StepBack::
	walk_right
	step_end

CogilysRoute_EventScript_Hiker::
	msgbox CogilysRoute_Text_Hiker, MSGBOX_NPC
	end

CogilysRoute_EventScript_Lass::
	msgbox CogilysRoute_Text_Lass, MSGBOX_NPC
	end

CogilysRoute_EventScript_Camper::
	msgbox CogilysRoute_Text_Camper, MSGBOX_NPC
	end

CogilysRoute_EventScript_Veneco::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_GRIMER, CRY_MODE_NORMAL
	msgbox CogilysRoute_Text_Veneco
	waitmoncry
	release
	end

