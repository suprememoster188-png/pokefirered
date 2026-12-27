Route7_MapScripts::
	.byte 0

Route7_EventScript_UndergroundPathSign::
	msgbox Route7_Text_UndergroundPathSign, MSGBOX_SIGN
	end

Route7_EventScript_CogilysGuard::
	lock
	faceplayer
	goto_if_eq VAR_COGILYS_GATE, 1, Route7_EventScript_CogilysOpen
	special Cogilys_CountBadges
	goto_if_ge VAR_RESULT, 5, Route7_EventScript_CogilysWelcome
	msgbox Route7_Text_CogilysClosed
	release
	end

Route7_EventScript_CogilysOpen::
	msgbox Route7_Text_CogilysOpen
	release
	end

Route7_EventScript_CogilysGate::
	lockall
	special Cogilys_CountBadges
	goto_if_ge VAR_RESULT, 5, Route7_EventScript_CogilysWelcome
	playse SE_PIN
	msgbox Route7_Text_CogilysClosed
	closemessage
	applymovement LOCALID_PLAYER, Route7_Movement_StepBack
	waitmovement 0
	releaseall
	end

Route7_EventScript_CogilysWelcome::
	msgbox Route7_Text_CogilysWelcome
	setvar VAR_COGILYS_GATE, 1
	releaseall
	end

Route7_Movement_StepBack::
	walk_down
	step_end
