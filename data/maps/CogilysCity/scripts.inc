CogilysCity_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, CogilysCity_OnTransition
	.byte 0

CogilysCity_OnTransition::
	setflag FLAG_WORLD_MAP_COGILYS_CITY
	end

CogilysCity_EventScript_ClothesSign::
	msgbox CogilysCity_Text_ClothesSign, MSGBOX_SIGN
	end

CogilysCity_EventScript_CitySign::
	msgbox CogilysCity_Text_CitySign, MSGBOX_SIGN
	end

CogilysCity_EventScript_TowerSign::
	msgbox CogilysCity_Text_TowerSign, MSGBOX_SIGN
	end

CogilysCity_EventScript_RestaurantSign::
	msgbox CogilysCity_Text_RestaurantSign, MSGBOX_SIGN
	end

CogilysCity_EventScript_OldMan::
	msgbox CogilysCity_Text_OldMan, MSGBOX_NPC
	end

CogilysCity_EventScript_Woman::
	msgbox CogilysCity_Text_Woman, MSGBOX_NPC
	end

CogilysCity_EventScript_Man::
	msgbox CogilysCity_Text_Man, MSGBOX_NPC
	end

CogilysCity_EventScript_Girl::
	msgbox CogilysCity_Text_Girl, MSGBOX_NPC
	end

CogilysCity_EventScript_Worker::
	msgbox CogilysCity_Text_Worker, MSGBOX_NPC
	end

CogilysCity_EventScript_Fan::
	msgbox CogilysCity_Text_Fan, MSGBOX_NPC
	end

CogilysCity_EventScript_Cooltrainer::
	msgbox CogilysCity_Text_Cooltrainer, MSGBOX_NPC
	end

CogilysCity_EventScript_Boy::
	msgbox CogilysCity_Text_Boy, MSGBOX_NPC
	end

CogilysCity_EventScript_Beauty::
	msgbox CogilysCity_Text_Beauty, MSGBOX_NPC
	end

CogilysCity_EventScript_FatMan::
	msgbox CogilysCity_Text_FatMan, MSGBOX_NPC
	end

CogilysCity_EventScript_Lass::
	msgbox CogilysCity_Text_Lass, MSGBOX_NPC
	end

CogilysCity_EventScript_Clefairy::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_CLEFAIRY, CRY_MODE_NORMAL
	msgbox CogilysCity_Text_Clefairy
	waitmoncry
	release
	end

CogilysCity_EventScript_Machop::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_MACHOP, CRY_MODE_NORMAL
	msgbox CogilysCity_Text_Machop
	waitmoncry
	release
	end

CogilysCity_EventScript_Meowth::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_MEOWTH, CRY_MODE_NORMAL
	msgbox CogilysCity_Text_Meowth
	waitmoncry
	release
	end

CogilysCity_EventScript_Snorlax::
	lock
	waitse
	playmoncry SPECIES_SNORLAX, CRY_MODE_NORMAL
	msgbox CogilysCity_Text_Snorlax
	waitmoncry
	release
	end

CogilysCity_EventScript_Psyduck::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_PSYDUCK, CRY_MODE_NORMAL
	msgbox CogilysCity_Text_Psyduck
	waitmoncry
	release
	end

CogilysCity_EventScript_Hoppiel::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_FARFETCHD, CRY_MODE_NORMAL
	msgbox CogilysCity_Text_Hoppiel
	waitmoncry
	release
	end

CogilysCity_EventScript_Nectol::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_VENONAT, CRY_MODE_NORMAL
	msgbox CogilysCity_Text_Nectol
	waitmoncry
	release
	end

CogilysCity_EventScript_SittingLass::
	msgbox CogilysCity_Text_SittingLass, MSGBOX_NPC
	end

