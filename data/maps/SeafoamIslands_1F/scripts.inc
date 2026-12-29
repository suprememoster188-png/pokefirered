SeafoamIslands_1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, SeafoamIslands_1F_OnTransition
	.byte 0

SeafoamIslands_1F_OnTransition::
	setworldmapflag FLAG_WORLD_MAP_SEAFOAM_ISLANDS_1F
	end

SeafoamIslands_1F_EventScript_LooseEseelk::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_SEEL, CRY_MODE_NORMAL
	msgbox SeafoamIslands_1F_Text_LooseEseelk
	waitmoncry
	release
	end

