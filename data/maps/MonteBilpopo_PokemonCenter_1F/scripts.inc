MonteBilpopo_PokemonCenter_1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, MonteBilpopo_PokemonCenter_1F_OnTransition
	.byte 0

MonteBilpopo_PokemonCenter_1F_OnTransition::
	setrespawn HEAL_LOCATION_MONTE_BILPOPO
	end

MonteBilpopo_PokemonCenter_1F_EventScript_Nurse::
	lock
	faceplayer
	call EventScript_PkmnCenterNurse
	release
	end
