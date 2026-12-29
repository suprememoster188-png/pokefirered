CogilysCity_Hotel_MapScripts::
	.byte 0

CogilysCity_Hotel_EventScript_Receptionist::
	msgbox CogilysCity_Hotel_Text_Receptionist, MSGBOX_NPC
	end

CogilysCity_Hotel_EventScript_Tamer::
	msgbox CogilysCity_Hotel_Text_Tamer, MSGBOX_NPC
	end

CogilysCity_Hotel_EventScript_OldWoman::
	msgbox CogilysCity_Hotel_Text_OldWoman, MSGBOX_NPC
	end

CogilysCity_Hotel_EventScript_Jigglypuff::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_JIGGLYPUFF, CRY_MODE_NORMAL
	msgbox CogilysCity_Hotel_Text_Jigglypuff
	waitmoncry
	release
	end

CogilysCity_Hotel_EventScript_George::
	lock
	faceplayer
	goto_if_set FLAG_TEMP_2, CogilysCity_Hotel_EventScript_GeorgeMore
	setflag FLAG_TEMP_2
	msgbox CogilysCity_Hotel_Text_George
	release
	end

CogilysCity_Hotel_EventScript_GeorgeMore::
	random 4
	switch VAR_RESULT
	case 0, CogilysCity_Hotel_EventScript_George1
	case 1, CogilysCity_Hotel_EventScript_George2
	case 2, CogilysCity_Hotel_EventScript_George3
	case 3, CogilysCity_Hotel_EventScript_George4
	release
	end

CogilysCity_Hotel_EventScript_George1::
	msgbox CogilysCity_Hotel_Text_George1
	release
	end

CogilysCity_Hotel_EventScript_George2::
	msgbox CogilysCity_Hotel_Text_George2
	release
	end

CogilysCity_Hotel_EventScript_George3::
	msgbox CogilysCity_Hotel_Text_George3
	release
	end

CogilysCity_Hotel_EventScript_George4::
	msgbox CogilysCity_Hotel_Text_George4
	release
	end

