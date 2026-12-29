Route8_MapScripts::
	.byte 0

Route8_EventScript_UndergroundPathSign::
	msgbox Route8_Text_UndergroundPathSign, MSGBOX_SIGN
	end

Route8_EventScript_Doraki::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_GROWLITHE, CRY_MODE_NORMAL
	msgbox Route8_Text_Doraki
	waitmoncry
	release
	end

Route8_EventScript_SittingCamper::
	msgbox Route8_Text_SittingCamper, MSGBOX_NPC
	end

