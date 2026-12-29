SunriseIsland_PokemonCenter_1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, SunriseIsland_PokemonCenter_1F_OnTransition
	.byte 0

SunriseIsland_PokemonCenter_1F_OnTransition::
	setrespawn HEAL_LOCATION_SUNRISE
	end

SunriseIsland_PokemonCenter_1F_EventScript_Nurse::
	lock
	faceplayer
	call EventScript_PkmnCenterNurse
	release
	end

SunriseIsland_PokemonCenter_1F_EventScript_Gentleman::
	msgbox SunriseIsland_PokemonCenter_1F_Text_Gentleman, MSGBOX_NPC
	end

