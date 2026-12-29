PokemonMansion_B1F_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, PokemonMansion_B1F_OnLoad
	map_script MAP_SCRIPT_ON_TRANSITION, PokemonMansion_B1F_OnTransition
	.byte 0

PokemonMansion_B1F_OnLoad::
	call_if_set FLAG_POKEMON_MANSION_SWITCH_STATE, PokemonMansion_EventScript_PressSwitch_B1F
	end

PokemonMansion_B1F_EventScript_Statue::
	lockall
	setvar VAR_0x8004, 3
	call PokemonMansion_EventScript_SecretSwitch
	playse SE_UNLOCK
	special DrawWholeMapView
	waitse
	releaseall
	end

PokemonMansion_B1F_EventScript_DiarySep1st::
	msgbox PokemonMansion_B1F_Text_MewtwoIsFarTooPowerful, MSGBOX_SIGN
	end

PokemonMansion_B1F_EventScript_Lewis::
	trainerbattle_single TRAINER_BURGLAR_LEWIS, PokemonMansion_B1F_Text_LewisIntro, PokemonMansion_B1F_Text_LewisDefeat
	msgbox PokemonMansion_B1F_Text_LewisPostBattle, MSGBOX_AUTOCLOSE
	end

PokemonMansion_B1F_EventScript_Ivan::
	trainerbattle_single TRAINER_SCIENTIST_IVAN, PokemonMansion_B1F_Text_IvanIntro, PokemonMansion_B1F_Text_IvanDefeat
	msgbox PokemonMansion_B1F_Text_IvanPostBattle, MSGBOX_AUTOCLOSE
	end

PokemonMansion_B1F_OnTransition::
	call_if_unset FLAG_FOUGHT_URUMA, PokemonMansion_B1F_EventScript_ShowUruma
	end

PokemonMansion_B1F_EventScript_ShowUruma::
	clearflag FLAG_HIDE_URUMA
	return

PokemonMansion_B1F_EventScript_Uruma::
	goto_if_questlog EventScript_ReleaseEnd
	special QuestLog_CutRecording
	lock
	faceplayer
	msgbox PokemonMansion_B1F_Text_UrumaWakes, MSGBOX_DEFAULT
	setwildbattle SPECIES_MASQUERAIN, 50
	waitse
	playmoncry SPECIES_MASQUERAIN, CRY_MODE_ENCOUNTER
	message PokemonMansion_B1F_Text_Uruma
	waitmessage
	waitmoncry
	delay 10
	playbgm MUS_ENCOUNTER_GYM_LEADER, 0
	waitbuttonpress
	setflag FLAG_SYS_SPECIAL_WILD_BATTLE
	special StartLegendaryBattle
	waitstate
	clearflag FLAG_SYS_SPECIAL_WILD_BATTLE
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, PokemonMansion_B1F_EventScript_DefeatedUruma
	goto_if_eq VAR_RESULT, B_OUTCOME_RAN, PokemonMansion_B1F_EventScript_RanFromUruma
	goto_if_eq VAR_RESULT, B_OUTCOME_PLAYER_TELEPORTED, PokemonMansion_B1F_EventScript_RanFromUruma
	setflag FLAG_FOUGHT_URUMA
	release
	end

PokemonMansion_B1F_EventScript_DefeatedUruma::
	setflag FLAG_FOUGHT_URUMA
	goto EventScript_RemoveStaticMon
	end

PokemonMansion_B1F_EventScript_RanFromUruma::
	setvar VAR_0x8004, SPECIES_MASQUERAIN
	goto EventScript_MonFlewAway
	end
