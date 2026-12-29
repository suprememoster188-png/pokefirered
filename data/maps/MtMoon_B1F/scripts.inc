MtMoon_B1F_MapScripts::
	.byte 0

MtMoon_B1F_EventScript_LooseXungus::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_PARASECT, CRY_MODE_NORMAL
	msgbox MtMoon_B1F_Text_LooseXungus
	waitmoncry
	release
	end

