MonteBilpopo_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, MonteBilpopo_OnTransition
	.byte 0

MonteBilpopo_OnTransition::
	setflag FLAG_WORLD_MAP_MONTE_BILPOPO
	setflag FLAG_TEMP_3
	setflag FLAG_TEMP_4
	end

MonteBilpopo_EventScript_Hooded::
	lock
	goto_if_set FLAG_BILPOPO_MET_HOODED, MonteBilpopo_EventScript_HoodedAgain
	msgbox MonteBilpopo_Text_Zzz
	closemessage
	playse SE_PIN
	applymovement LOCALID_BILPOPO_HOODED, MonteBilpopo_Movement_WakeUp
	waitmovement 0
	faceplayer
	msgbox MonteBilpopo_Text_WokeMeUp
	closemessage
	applymovement LOCALID_BILPOPO_HOODED, MonteBilpopo_Movement_LookCloser
	waitmovement 0
	playbgm MUS_ENCOUNTER_ROCKET, 0
	msgbox MonteBilpopo_Text_IKnowYou
	special Bilpopo_JudgePlayer
	call_if_eq VAR_0x8004, TRUE, MonteBilpopo_EventScript_SayBox
	call_if_eq VAR_0x8004, FALSE, MonteBilpopo_EventScript_SayBoxAny
	call_if_eq VAR_0x8005, TRUE, MonteBilpopo_EventScript_SayStarter
	call_if_eq VAR_0x8005, FALSE, MonteBilpopo_EventScript_SayStarterAny
	call_if_eq VAR_0x8006, TRUE, MonteBilpopo_EventScript_SayPotion
	call_if_eq VAR_0x8006, FALSE, MonteBilpopo_EventScript_SayPotionAny
	msgbox MonteBilpopo_Text_Journey
	closemessage
	playbgm MUS_ENCOUNTER_RIVAL, 0
	msgbox MonteBilpopo_Text_RivalFar
	closemessage
	call MonteBilpopo_EventScript_PlacePlayer
	call MonteBilpopo_EventScript_RivalArrives
	msgbox MonteBilpopo_Text_RivalArgues
	closemessage
	applymovement LOCALID_BILPOPO_RIVAL, MonteBilpopo_Movement_FaceLeft
	applymovement LOCALID_PLAYER, MonteBilpopo_Movement_FaceRight
	waitmovement 0
	msgbox MonteBilpopo_Text_RivalDefends
	closemessage
	applymovement LOCALID_BILPOPO_RIVAL, MonteBilpopo_Movement_FaceUp
	applymovement LOCALID_PLAYER, MonteBilpopo_Movement_FaceUp
	waitmovement 0
	setflag FLAG_BILPOPO_MET_HOODED
	goto MonteBilpopo_EventScript_Challenge

MonteBilpopo_EventScript_HoodedAgain::
	faceplayer
	msgbox MonteBilpopo_Text_TryAgain, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, MonteBilpopo_EventScript_NotNow
	closemessage
	playbgm MUS_ENCOUNTER_RIVAL, 0
	msgbox MonteBilpopo_Text_RivalWait
	closemessage
	call MonteBilpopo_EventScript_PlacePlayer
	call MonteBilpopo_EventScript_RivalArrives
	goto MonteBilpopo_EventScript_Challenge

MonteBilpopo_EventScript_NotNow::
	msgbox MonteBilpopo_Text_NotNow
	release
	end

MonteBilpopo_EventScript_SayBox::
	msgbox MonteBilpopo_Text_Box
	return

MonteBilpopo_EventScript_SayBoxAny::
	msgbox MonteBilpopo_Text_BoxAny
	return

MonteBilpopo_EventScript_SayStarter::
	msgbox MonteBilpopo_Text_Starter
	return

MonteBilpopo_EventScript_SayStarterAny::
	msgbox MonteBilpopo_Text_StarterAny
	return

MonteBilpopo_EventScript_SayPotion::
	msgbox MonteBilpopo_Text_Potion
	return

MonteBilpopo_EventScript_SayPotionAny::
	msgbox MonteBilpopo_Text_PotionAny
	return

MonteBilpopo_EventScript_RivalArrives::
	clearflag FLAG_TEMP_3
	addobject LOCALID_BILPOPO_RIVAL
	applymovement LOCALID_BILPOPO_RIVAL, MonteBilpopo_Movement_RivalArrives
	waitmovement 0
	return

MonteBilpopo_EventScript_PlacePlayer::
	getplayerxy VAR_TEMP_1, VAR_TEMP_2
	call_if_eq VAR_TEMP_1, 13, MonteBilpopo_EventScript_FromLeft
	call_if_eq VAR_TEMP_1, 15, MonteBilpopo_EventScript_FromRight
	call_if_eq VAR_TEMP_2, 17, MonteBilpopo_EventScript_FromBehind
	applymovement LOCALID_BILPOPO_HOODED, MonteBilpopo_Movement_FaceDown
	waitmovement 0
	return

MonteBilpopo_EventScript_FromLeft::
	applymovement LOCALID_PLAYER, MonteBilpopo_Movement_FromLeft
	waitmovement 0
	return

MonteBilpopo_EventScript_FromRight::
	applymovement LOCALID_PLAYER, MonteBilpopo_Movement_FromRight
	waitmovement 0
	return

MonteBilpopo_EventScript_FromBehind::
	applymovement LOCALID_PLAYER, MonteBilpopo_Movement_FromBehind
	waitmovement 0
	return

MonteBilpopo_EventScript_Challenge::
	playbgm MUS_ENCOUNTER_ROCKET, 0
	msgbox MonteBilpopo_Text_LearnNothing
	closemessage
	msgbox MonteBilpopo_Text_Challenge
	closemessage
	applymovement LOCALID_BILPOPO_HOODED, MonteBilpopo_Movement_HoodedToPost
	waitmovement 0
	msgbox MonteBilpopo_Text_RivalReady
	closemessage
	applymovement LOCALID_PLAYER, MonteBilpopo_Movement_PlayerToPost
	applymovement LOCALID_BILPOPO_RIVAL, MonteBilpopo_Movement_RivalToPost
	waitmovement 0
	waitmovement LOCALID_BILPOPO_RIVAL
	special SpawnCameraObject
	applymovement LOCALID_CAMERA, MonteBilpopo_Movement_CameraRight
	waitmovement 0
	msgbox MonteBilpopo_Text_Posts
	closemessage
	playse SE_PIN
	applymovement LOCALID_BILPOPO_HOODED, MonteBilpopo_Movement_Ready
	waitmovement 0
	applymovement LOCALID_CAMERA, MonteBilpopo_Movement_CameraBack
	waitmovement 0
	special RemoveCameraObject
	special Bilpopo_StartBattle
	waitstate
	special Cogilys_FinishBattle
	goto_if_eq VAR_RESULT, FALSE, MonteBilpopo_EventScript_Lost
	applymovement LOCALID_BILPOPO_HOODED, MonteBilpopo_Movement_HoodedComes
	waitmovement 0
	msgbox MonteBilpopo_Text_Won
	closemessage
	delay 30
	fadescreen FADE_TO_BLACK
	setflag FLAG_BILPOPO_OAK_REVEALED
	removeobject LOCALID_BILPOPO_HOODED
	clearflag FLAG_TEMP_4
	addobject LOCALID_BILPOPO_OAK
	special DoHoodScene
	waitstate
	delay 20
	applymovement LOCALID_BILPOPO_RIVAL, MonteBilpopo_Movement_Shock
	waitmovement 0
	msgbox MonteBilpopo_Text_RivalShock
	closemessage
	applymovement LOCALID_BILPOPO_OAK, MonteBilpopo_Movement_OakComes
	waitmovement 0
	msgbox MonteBilpopo_Text_OakReveal
	closemessage
	applymovement LOCALID_BILPOPO_OAK, MonteBilpopo_Movement_OakLeaves
	waitmovement 0
	removeobject LOCALID_BILPOPO_OAK
	delay 30
	playbgm MUS_RIVAL_EXIT, 0
	applymovement LOCALID_BILPOPO_RIVAL, MonteBilpopo_Movement_RivalTurns
	applymovement LOCALID_PLAYER, MonteBilpopo_Movement_WatchRival
	waitmovement 0
	msgbox MonteBilpopo_Text_RivalLastWord
	closemessage
	applymovement LOCALID_BILPOPO_RIVAL, MonteBilpopo_Movement_RivalLeaves
	waitmovement 0
	removeobject LOCALID_BILPOPO_RIVAL
	fadedefaultbgm
	release
	end

MonteBilpopo_EventScript_Lost::
	msgbox MonteBilpopo_Text_Lost
	msgbox MonteBilpopo_Text_RivalLost
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_BILPOPO_RIVAL
	applymovement LOCALID_BILPOPO_HOODED, MonteBilpopo_Movement_StepForward
	waitmovement 0
	fadedefaultbgm
	fadescreen FADE_FROM_BLACK
	release
	end

MonteBilpopo_EventScript_Boy::
	lock
	faceplayer
	goto_if_set FLAG_BILPOPO_OAK_REVEALED, MonteBilpopo_EventScript_BoyAfter
	msgbox MonteBilpopo_Text_Boy
	release
	end

MonteBilpopo_EventScript_BoyAfter::
	msgbox MonteBilpopo_Text_BoyAfter
	release
	end

MonteBilpopo_EventScript_TownSign::
	msgbox MonteBilpopo_Text_TownSign, MSGBOX_SIGN
	end

MonteBilpopo_EventScript_ArenaSign::
	msgbox MonteBilpopo_Text_ArenaSign, MSGBOX_SIGN
	end

MonteBilpopo_EventScript_OldMan::
	msgbox MonteBilpopo_Text_OldMan, MSGBOX_NPC
	end

MonteBilpopo_EventScript_Girl::
	msgbox MonteBilpopo_Text_Girl, MSGBOX_NPC
	end

MonteBilpopo_EventScript_Nevil::
	lock
	faceplayer
	goto_if_set FLAG_DID_SNOALEM_TRADE, MonteBilpopo_EventScript_NevilAfter
	special Cogilys_CountBadges
	goto_if_lt VAR_RESULT, 6, MonteBilpopo_EventScript_NevilTooEarly
	setvar VAR_0x8008, INGAME_TRADE_SNOALEM
	call EventScript_GetInGameTradeSpeciesInfo
	msgbox MonteBilpopo_Text_NevilOffer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, MonteBilpopo_EventScript_NevilDecline
	call EventScript_ChooseMonForInGameTrade
	goto_if_ge VAR_0x8004, PARTY_SIZE, MonteBilpopo_EventScript_NevilDecline
	call EventScript_GetInGameTradeSpecies
	goto_if_ne VAR_RESULT, VAR_0x8009, MonteBilpopo_EventScript_NevilWrongMon
	removeobject LOCALID_BILPOPO_SNOALEM
	call EventScript_DoInGameTrade
	msgbox MonteBilpopo_Text_NevilThanks
	setflag FLAG_DID_SNOALEM_TRADE
	release
	end

MonteBilpopo_EventScript_NevilTooEarly::
	msgbox MonteBilpopo_Text_NevilTooEarly
	release
	end

MonteBilpopo_EventScript_NevilDecline::
	msgbox MonteBilpopo_Text_NevilDecline
	release
	end

MonteBilpopo_EventScript_NevilWrongMon::
	msgbox MonteBilpopo_Text_NevilWrongMon
	release
	end

MonteBilpopo_EventScript_NevilAfter::
	msgbox MonteBilpopo_Text_NevilAfter
	release
	end

MonteBilpopo_EventScript_Snoalem::
	msgbox MonteBilpopo_Text_Snoalem, MSGBOX_NPC
	end

MonteBilpopo_EventScript_Hiker::
	msgbox MonteBilpopo_Text_Hiker, MSGBOX_NPC
	end

MonteBilpopo_Movement_WakeUp::
	jump_in_place_down
	emote_double_exclamation_mark
	delay_16
	delay_16
	step_end

MonteBilpopo_Movement_LookCloser::
	delay_16
	emote_question_mark
	delay_16
	delay_16
	delay_16
	step_end

MonteBilpopo_Movement_RivalArrives::
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	delay_16
	step_end

MonteBilpopo_Movement_FaceLeft::
	face_left
	delay_16
	step_end

MonteBilpopo_Movement_FaceRight::
	face_right
	delay_16
	step_end

MonteBilpopo_Movement_FaceUp::
	face_up
	delay_16
	step_end

MonteBilpopo_Movement_FaceDown::
	face_down
	step_end

MonteBilpopo_Movement_FromLeft::
	walk_down
	walk_right
	face_up
	step_end

MonteBilpopo_Movement_FromRight::
	walk_down
	walk_left
	face_up
	step_end

MonteBilpopo_Movement_FromBehind::
	walk_right
	walk_down
	walk_down
	walk_left
	face_up
	step_end

MonteBilpopo_Movement_HoodedToPost::
	walk_right
	walk_right
	walk_right
	face_left
	delay_16
	delay_16
	step_end

MonteBilpopo_Movement_StepForward::
	walk_left
	walk_left
	walk_left
	face_down
	step_end

MonteBilpopo_Movement_PlayerToPost::
	walk_left
	walk_left
	walk_left
	walk_left
	face_right
	delay_16
	step_end

MonteBilpopo_Movement_RivalToPost::
	delay_16
	walk_left
	walk_left
	walk_left
	walk_left
	walk_up
	walk_left
	face_right
	delay_16
	step_end

MonteBilpopo_Movement_Ready::
	emote_exclamation_mark
	delay_16
	delay_16
	step_end

MonteBilpopo_Movement_Shock::
	emote_double_exclamation_mark
	delay_16
	delay_16
	delay_16
	step_end

MonteBilpopo_Movement_OakLeaves::
	walk_right
	walk_right
	walk_right
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	step_end

MonteBilpopo_Movement_OakComes::
	walk_left
	walk_left
	step_end

MonteBilpopo_Movement_HoodedComes::
	walk_left
	walk_left
	walk_left
	step_end

MonteBilpopo_Movement_CameraRight::
	walk_right
	walk_right
	walk_right
	walk_right
	step_end

MonteBilpopo_Movement_CameraBack::
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	step_end

MonteBilpopo_Movement_RivalTurns::
	walk_right
	walk_right
	walk_right
	delay_16
	delay_16
	face_left
	delay_16
	step_end

MonteBilpopo_Movement_WatchRival::
	delay_16
	delay_16
	delay_16
	walk_in_place_fast_right
	step_end

MonteBilpopo_Movement_RivalLeaves::
	walk_right
	walk_right
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	step_end

MonteBilpopo_EventScript_Zafo1::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_WHISMUR, CRY_MODE_NORMAL
	msgbox MonteBilpopo_Text_Zafo1
	waitmoncry
	release
	end

MonteBilpopo_EventScript_Zafo2::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_WHISMUR, CRY_MODE_NORMAL
	msgbox MonteBilpopo_Text_Zafo2
	waitmoncry
	release
	end

MonteBilpopo_EventScript_Zingalero::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_TYPHLOSION, CRY_MODE_NORMAL
	msgbox MonteBilpopo_Text_Zingalero
	waitmoncry
	release
	end

MonteBilpopo_EventScript_SittingHiker::
	msgbox MonteBilpopo_Text_SittingHiker, MSGBOX_NPC
	end

