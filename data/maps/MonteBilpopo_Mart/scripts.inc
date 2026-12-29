MonteBilpopo_Mart_MapScripts::
	.byte 0

MonteBilpopo_Mart_EventScript_Clerk::
	goto_if_questlog EventScript_ReleaseEnd
	lock
	faceplayer
	message Text_MayIHelpYou
	waitmessage
	pokemart MonteBilpopo_Mart_Items
	msgbox Text_PleaseComeAgain
	release
	end

	.align 2
MonteBilpopo_Mart_Items::
	.2byte ITEM_POKE_BALL
	.2byte ITEM_GREAT_BALL
	.2byte ITEM_POTION
	.2byte ITEM_SUPER_POTION
	.2byte ITEM_REVIVE
	.2byte ITEM_ANTIDOTE
	.2byte ITEM_PARALYZE_HEAL
	.2byte ITEM_AWAKENING
	.2byte ITEM_ESCAPE_ROPE
	.2byte ITEM_REPEL
	.2byte ITEM_NONE
	release
	end

MonteBilpopo_Mart_EventScript_Ivete::
	lock
	faceplayer
	goto_if_set FLAG_TEMP_2, MonteBilpopo_Mart_EventScript_IveteMore
	setflag FLAG_TEMP_2
	msgbox MonteBilpopo_Mart_Text_Ivete
	release
	end

MonteBilpopo_Mart_EventScript_IveteMore::
	random 3
	switch VAR_RESULT
	case 0, MonteBilpopo_Mart_EventScript_Ivete1
	case 1, MonteBilpopo_Mart_EventScript_Ivete2
	case 2, MonteBilpopo_Mart_EventScript_Ivete3
	release
	end

MonteBilpopo_Mart_EventScript_Ivete1::
	msgbox MonteBilpopo_Mart_Text_Ivete1
	release
	end

MonteBilpopo_Mart_EventScript_Ivete2::
	msgbox MonteBilpopo_Mart_Text_Ivete2
	release
	end

MonteBilpopo_Mart_EventScript_Ivete3::
	msgbox MonteBilpopo_Mart_Text_Ivete3
	release
	end

