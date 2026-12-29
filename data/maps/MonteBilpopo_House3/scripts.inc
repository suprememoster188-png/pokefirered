MonteBilpopo_House3_MapScripts::
	.byte 0

@ He only looks away from the TV for a moment.
MonteBilpopo_House3_EventScript_Kia::
	lock
	msgbox MonteBilpopo_House3_Text_KiaWatching
	closemessage
	delay 20
	faceplayer
	applymovement LOCALID_BILPOPO_KIA, MonteBilpopo_House3_Movement_KiaNotices
	waitmovement 0
	goto_if_set FLAG_TEMP_2, MonteBilpopo_House3_EventScript_KiaAgain
	setflag FLAG_TEMP_2
	msgbox MonteBilpopo_House3_Text_KiaPeace
	goto MonteBilpopo_House3_EventScript_KiaBackToTV

MonteBilpopo_House3_EventScript_KiaAgain::
	msgbox MonteBilpopo_House3_Text_KiaAgain
	goto MonteBilpopo_House3_EventScript_KiaBackToTV

MonteBilpopo_House3_EventScript_KiaBackToTV::
	closemessage
	applymovement LOCALID_BILPOPO_KIA, MonteBilpopo_House3_Movement_KiaBackToTV
	waitmovement 0
	msgbox MonteBilpopo_House3_Text_KiaEpisode
	release
	end

MonteBilpopo_House3_Movement_KiaNotices::
	emote_exclamation_mark
	delay_16
	delay_16
	step_end

MonteBilpopo_House3_Movement_KiaBackToTV::
	delay_16
	face_up
	delay_16
	step_end

@ Never takes his eyes off Kia.
MonteBilpopo_House3_EventScript_Guard::
	lock
	goto_if_set FLAG_TEMP_3, MonteBilpopo_House3_EventScript_GuardAgain
	setflag FLAG_TEMP_3
	msgbox MonteBilpopo_House3_Text_Guard
	release
	end

MonteBilpopo_House3_EventScript_GuardAgain::
	msgbox MonteBilpopo_House3_Text_GuardAgain
	release
	end

MonteBilpopo_House3_EventScript_TV::
	msgbox MonteBilpopo_House3_Text_TV, MSGBOX_SIGN
	end

MonteBilpopo_House3_EventScript_Bed::
	msgbox MonteBilpopo_House3_Text_Bed, MSGBOX_SIGN
	end

MonteBilpopo_House3_EventScript_Bucket::
	msgbox MonteBilpopo_House3_Text_Bucket, MSGBOX_SIGN
	end

MonteBilpopo_House3_EventScript_Marks::
	msgbox MonteBilpopo_House3_Text_Marks, MSGBOX_SIGN
	end

MonteBilpopo_House3_EventScript_Rocks::
	msgbox MonteBilpopo_House3_Text_Rocks, MSGBOX_SIGN
	end

