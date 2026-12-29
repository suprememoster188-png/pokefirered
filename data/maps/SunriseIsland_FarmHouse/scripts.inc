SunriseIsland_FarmHouse_MapScripts::
	.byte 0

SunriseIsland_FarmHouse_EventScript_Farmer::
	lock
	faceplayer
	goto_if_set FLAG_GOT_SUNRISE_BERRIES, SunriseIsland_FarmHouse_EventScript_FarmerAfter
	msgbox SunriseIsland_FarmHouse_Text_Farmer
	giveitem ITEM_SITRUS_BERRY, 5
	goto_if_eq VAR_RESULT, FALSE, EventScript_BagIsFull
	setflag FLAG_GOT_SUNRISE_BERRIES
	msgbox SunriseIsland_FarmHouse_Text_FarmerAfter
	release
	end

SunriseIsland_FarmHouse_EventScript_FarmerAfter::
	msgbox SunriseIsland_FarmHouse_Text_FarmerAfter
	release
	end

SunriseIsland_FarmHouse_EventScript_Boy::
	msgbox SunriseIsland_FarmHouse_Text_Boy, MSGBOX_NPC
	end

