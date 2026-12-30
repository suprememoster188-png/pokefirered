CeladonCity_DepartmentStore_4F_MapScripts::
	.byte 0

CeladonCity_DepartmentStore_4F_EventScript_Man::
	msgbox CeladonCity_DepartmentStore_4F_Text_GettingPokeDollAsPresent, MSGBOX_NPC
	end

CeladonCity_DepartmentStore_4F_EventScript_Youngster::
	msgbox CeladonCity_DepartmentStore_4F_Text_CanRunAwayWithPokeDoll, MSGBOX_NPC
	end

CeladonCity_DepartmentStore_4F_EventScript_FloorSign::
	msgbox CeladonCity_DepartmentStore_4F_Text_FloorSign, MSGBOX_SIGN
	end

CeladonCity_DepartmentStore_4F_EventScript_Clerk::
	goto_if_questlog EventScript_ReleaseEnd
	lock
	faceplayer
	message Text_MayIHelpYou
	waitmessage
	pokemart CeladonCity_DepartmentStore_4F_Items
	msgbox Text_PleaseComeAgain
	release
	end

	.align 2
CeladonCity_DepartmentStore_4F_Items::
	.2byte ITEM_POKE_DOLL
	.2byte ITEM_RETRO_MAIL
	.2byte ITEM_FIRE_STONE
	.2byte ITEM_THUNDER_STONE
	.2byte ITEM_WATER_STONE
	.2byte ITEM_LEAF_STONE
	.2byte ITEM_NONE
	release
	end

@ Sells every TM that the player has already used
CeladonCity_DepartmentStore_4F_EventScript_ClerkUsedTMs::
	goto_if_questlog EventScript_ReleaseEnd
	lock
	faceplayer
	special BuildUsedTMShopList
	goto_if_eq VAR_RESULT, 0, CeladonCity_DepartmentStore_4F_EventScript_NoUsedTMs
	message CeladonCity_DepartmentStore_4F_Text_UsedTMsForSale
	waitmessage
	pokemart gUsedTMShopItems
	msgbox CeladonCity_DepartmentStore_4F_Text_UsedTMsBye
	release
	end

CeladonCity_DepartmentStore_4F_EventScript_NoUsedTMs::
	msgbox CeladonCity_DepartmentStore_4F_Text_NoUsedTMs
	release
	end
