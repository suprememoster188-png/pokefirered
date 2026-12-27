CogilysCity_Restaurant_MapScripts::
	.byte 0

CogilysCity_Restaurant_EventScript_Chef::
	msgbox CogilysCity_Restaurant_Text_Chef, MSGBOX_NPC
	end

CogilysCity_Restaurant_EventScript_Woman::
	msgbox CogilysCity_Restaurant_Text_Woman, MSGBOX_NPC
	end

CogilysCity_Restaurant_EventScript_FatMan::
	msgbox CogilysCity_Restaurant_Text_FatMan, MSGBOX_NPC
	end

CogilysCity_Restaurant_EventScript_Psychic::
	msgbox CogilysCity_Restaurant_Text_Psychic, MSGBOX_NPC
	end

CogilysCity_Restaurant_EventScript_Waitress::
	goto_if_questlog EventScript_ReleaseEnd
	lock
	faceplayer
	message CogilysCity_Restaurant_Text_Menu
	waitmessage
	pokemart CogilysCity_Restaurant_Waitress_Items
	msgbox Text_PleaseComeAgain
	release
	end

	.align 2
CogilysCity_Restaurant_Waitress_Items::
	.2byte ITEM_FRESH_WATER
	.2byte ITEM_SODA_POP
	.2byte ITEM_LEMONADE
	.2byte ITEM_MOOMOO_MILK
	.2byte ITEM_ORAN_BERRY
	.2byte ITEM_SITRUS_BERRY
	.2byte ITEM_NONE
	release
	end

CogilysCity_Restaurant_EventScript_Clerk::
	goto_if_questlog EventScript_ReleaseEnd
	lock
	faceplayer
	message Text_MayIHelpYou
	waitmessage
	pokemart CogilysCity_Restaurant_Clerk_Items
	msgbox Text_PleaseComeAgain
	release
	end

	.align 2
CogilysCity_Restaurant_Clerk_Items::
	.2byte ITEM_ULTRA_BALL
	.2byte ITEM_GREAT_BALL
	.2byte ITEM_HYPER_POTION
	.2byte ITEM_SUPER_POTION
	.2byte ITEM_REVIVE
	.2byte ITEM_FULL_HEAL
	.2byte ITEM_MAX_REPEL
	.2byte ITEM_NONE
	release
	end

