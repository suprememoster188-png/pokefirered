Route2_MapScripts::
	.byte 0

Route2_EventScript_RouteSign::
	msgbox Route2_Text_RouteSign, MSGBOX_SIGN
	end

Route2_EventScript_DiglettsCaveSign::
	msgbox Route2_Text_DiglettsCave, MSGBOX_SIGN
	end

Route2_EventScript_LooseGrecash::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_CATERPIE, CRY_MODE_NORMAL
	msgbox Route2_Text_LooseGrecash
	waitmoncry
	release
	end

