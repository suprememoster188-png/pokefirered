SunriseIsland_House1_MapScripts::
	.byte 0

SunriseIsland_House1_EventScript_Granny::
	lock
	faceplayer
	msgbox SunriseIsland_House1_Text_Granny
	closemessage
	call EventScript_OutOfCenterPartyHeal
	msgbox SunriseIsland_House1_Text_GrannyAfter
	release
	end

SunriseIsland_House1_EventScript_Man::
	msgbox SunriseIsland_House1_Text_Man, MSGBOX_NPC
	end

