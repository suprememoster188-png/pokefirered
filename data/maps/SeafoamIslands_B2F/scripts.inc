SeafoamIslands_B2F_MapScripts::
	.byte 0

SeafoamIslands_B2F_EventScript_LooseDewbok::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_DEWGONG, CRY_MODE_NORMAL
	msgbox SeafoamIslands_B2F_Text_LooseDewbok
	waitmoncry
	release
	end

