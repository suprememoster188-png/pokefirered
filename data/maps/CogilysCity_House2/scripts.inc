CogilysCity_House2_MapScripts::
	.byte 0

CogilysCity_House2_EventScript_Man::
	msgbox CogilysCity_House2_Text_Man, MSGBOX_NPC
	end

CogilysCity_House2_EventScript_Slowpoke::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_SLOWPOKE, CRY_MODE_NORMAL
	msgbox CogilysCity_House2_Text_Slowpoke
	waitmoncry
	release
	end

