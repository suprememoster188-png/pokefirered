Route19_MapScripts::
	.byte 0

Route19_EventScript_RouteSign::
	msgbox Route19_Text_RouteSign, MSGBOX_SIGN
	end

Route19_EventScript_Caudrake::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_FEEBAS, CRY_MODE_NORMAL
	msgbox Route19_Text_Caudrake
	waitmoncry
	release
	end

Route19_EventScript_SittingFisher::
	msgbox Route19_Text_SittingFisher, MSGBOX_NPC
	end

