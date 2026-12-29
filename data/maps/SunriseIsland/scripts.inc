SunriseIsland_MapScripts::
	.byte 0

SunriseIsland_EventScript_Boatman::
	lock
	faceplayer
	msgbox SunriseIsland_Text_BoatmanBack, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SunriseIsland_EventScript_BoatmanStay
	msgbox SunriseIsland_Text_BoatmanLeaving
	closemessage
	playse SE_SHIP
	warp MAP_VERMILION_CITY, 23, 30
	waitstate
	release
	end

SunriseIsland_EventScript_BoatmanStay::
	msgbox SunriseIsland_Text_BoatmanStay
	release
	end

SunriseIsland_EventScript_Stall::
	goto_if_questlog EventScript_ReleaseEnd
	lock
	faceplayer
	message SunriseIsland_Text_Stall
	waitmessage
	pokemart SunriseIsland_StallItems
	msgbox Text_PleaseComeAgain
	release
	end

	.align 2
SunriseIsland_StallItems::
	.2byte ITEM_FRESH_WATER
	.2byte ITEM_SODA_POP
	.2byte ITEM_LEMONADE
	.2byte ITEM_MOOMOO_MILK
	.2byte ITEM_LAVA_COOKIE
	.2byte ITEM_BERRY_JUICE
	.2byte ITEM_NONE
	release
	end

SunriseIsland_EventScript_BeachItem::
	finditem ITEM_BIG_PEARL
	end

SunriseIsland_EventScript_SignDock::
	msgbox SunriseIsland_Text_SignDock, MSGBOX_SIGN
	end

SunriseIsland_EventScript_SignCenter::
	msgbox SunriseIsland_Text_SignCenter, MSGBOX_SIGN
	end

SunriseIsland_EventScript_SignCaveL::
	msgbox SunriseIsland_Text_SignCaveL, MSGBOX_SIGN
	end

SunriseIsland_EventScript_SignCaveR::
	msgbox SunriseIsland_Text_SignCaveR, MSGBOX_SIGN
	end

SunriseIsland_EventScript_SignHall::
	msgbox SunriseIsland_Text_SignHall, MSGBOX_SIGN
	end

SunriseIsland_EventScript_SignHouse::
	msgbox SunriseIsland_Text_SignHouse, MSGBOX_SIGN
	end

SunriseIsland_EventScript_SignFarm::
	msgbox SunriseIsland_Text_SignFarm, MSGBOX_SIGN
	end

SunriseIsland_EventScript_OldMan::
	msgbox SunriseIsland_Text_OldMan, MSGBOX_NPC
	end

SunriseIsland_EventScript_Fisherman::
	msgbox SunriseIsland_Text_Fisherman, MSGBOX_NPC
	end

SunriseIsland_EventScript_Woman::
	msgbox SunriseIsland_Text_Woman, MSGBOX_NPC
	end

SunriseIsland_EventScript_Girl::
	msgbox SunriseIsland_Text_Girl, MSGBOX_NPC
	end

