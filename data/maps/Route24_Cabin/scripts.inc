Route24_Cabin_MapScripts::
	.byte 0

Route24_Cabin_EventScript_Cerverosteel::
	lock
	waitse
	playmoncry SPECIES_EXEGGUTOR, CRY_MODE_NORMAL
	goto_if_set FLAG_TEMP_2, Route24_Cabin_EventScript_CerverosteelAgain
	setflag FLAG_TEMP_2
	msgbox Route24_Cabin_Text_NeverSeenThis
	waitmoncry
	release
	end

Route24_Cabin_EventScript_CerverosteelAgain::
	msgbox Route24_Cabin_Text_StillHere
	waitmoncry
	release
	end

Route24_Cabin_EventScript_Table::
	msgbox Route24_Cabin_Text_Table, MSGBOX_SIGN
	end

Route24_Cabin_EventScript_Frame::
	msgbox Route24_Cabin_Text_Frame, MSGBOX_SIGN
	end

Route24_Cabin_EventScript_Shigirai::
	lock
	waitse
	playmoncry SPECIES_PRIMEAPE, CRY_MODE_NORMAL
	msgbox Route24_Cabin_Text_Shigirai
	waitmoncry
	release
	end

Route24_Cabin_EventScript_Ordocomm::
	lock
	waitse
	playmoncry SPECIES_KANGASKHAN, CRY_MODE_NORMAL
	msgbox Route24_Cabin_Text_Ordocomm
	waitmoncry
	release
	end

Route24_Cabin_EventScript_Volcardilo::
	lock
	waitse
	playmoncry SPECIES_CHARIZARD, CRY_MODE_NORMAL
	msgbox Route24_Cabin_Text_Volcardilo
	waitmoncry
	release
	end

