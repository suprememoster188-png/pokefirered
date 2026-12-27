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

