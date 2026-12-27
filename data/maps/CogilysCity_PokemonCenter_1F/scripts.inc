CogilysCity_PokemonCenter_1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, CogilysCity_PokemonCenter_1F_OnTransition
	.byte 0

CogilysCity_PokemonCenter_1F_OnTransition::
	setrespawn HEAL_LOCATION_COGILYS_CITY
	end

CogilysCity_PokemonCenter_1F_EventScript_Nurse::
	lock
	faceplayer
	call EventScript_PkmnCenterNurse
	release
	end

CogilysCity_PokemonCenter_1F_EventScript_Man::
	msgbox CogilysCity_PokemonCenter_1F_Text_Man, MSGBOX_NPC
	end

CogilysCity_PokemonCenter_1F_EventScript_Girl::
	msgbox CogilysCity_PokemonCenter_1F_Text_Girl, MSGBOX_NPC
	end

CogilysCity_PokemonCenter_1F_EventScript_Chansey::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_CHANSEY, CRY_MODE_NORMAL
	msgbox CogilysCity_PokemonCenter_1F_Text_Chansey
	waitmoncry
	release
	end

