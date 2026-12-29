Route3_MapScripts::
	.byte 0

Route3_EventScript_Youngster::
	msgbox Route3_Text_TunnelFromCeruleanTiring, MSGBOX_NPC
	end

Route3_EventScript_RouteSign::
	msgbox Route3_Text_RouteSign, MSGBOX_SIGN
	end

Route3_EventScript_BilpopoSign::
	msgbox Route3_Text_BilpopoSign, MSGBOX_SIGN
	end

Route3_EventScript_LooseOrvalhiny::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_BULBASAUR, CRY_MODE_NORMAL
	msgbox Route3_Text_LooseOrvalhiny
	waitmoncry
	release
	end

