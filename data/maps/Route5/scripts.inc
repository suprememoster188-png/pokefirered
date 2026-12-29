Route5_MapScripts::
	.byte 0

Route5_EventScript_UndergroundPathSign::
	msgbox Route5_Text_UndergroundPathSign, MSGBOX_SIGN
	end

Route5_EventScript_LooseSeedent::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_RATICATE, CRY_MODE_NORMAL
	msgbox Route5_Text_LooseSeedent
	waitmoncry
	release
	end

