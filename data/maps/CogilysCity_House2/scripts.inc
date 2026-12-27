CogilysCity_House2_MapScripts::
	.byte 0

CogilysCity_House2_EventScript_Clerk::
	lock
	faceplayer
	msgbox CogilysCity_House2_Text_Welcome
	goto CogilysCity_House2_EventScript_Kind

CogilysCity_House2_EventScript_Kind::
	message CogilysCity_House2_Text_WhatKind
	waitmessage
	multichoice 0, 0, MULTICHOICE_OUTFIT_KIND, FALSE
	switch VAR_RESULT
	case 0, CogilysCity_House2_EventScript_Hats
	case 1, CogilysCity_House2_EventScript_Shirts1
	msgbox CogilysCity_House2_Text_Bye
	release
	end

CogilysCity_House2_EventScript_Hats::
	setvar VAR_0x8004, 0
	message CogilysCity_House2_Text_WhichHat
	waitmessage
	multichoice 0, 0, MULTICHOICE_OUTFIT_HATS, FALSE
	goto_if_eq VAR_RESULT, SCR_MENU_CANCEL, CogilysCity_House2_EventScript_Kind
	goto_if_eq VAR_RESULT, 6, CogilysCity_House2_EventScript_Usual
	copyvar VAR_0x8005, VAR_RESULT
	addvar VAR_0x8005, 1
	setvar VAR_0x8006, 2000
	goto CogilysCity_House2_EventScript_Choose

CogilysCity_House2_EventScript_Shirts1::
	setvar VAR_0x8004, 1
	message CogilysCity_House2_Text_WhichShirt
	waitmessage
	multichoice 0, 0, MULTICHOICE_OUTFIT_SHIRTS_1, FALSE
	goto_if_eq VAR_RESULT, SCR_MENU_CANCEL, CogilysCity_House2_EventScript_Kind
	goto_if_eq VAR_RESULT, 5, CogilysCity_House2_EventScript_Shirts2
	goto_if_eq VAR_RESULT, 6, CogilysCity_House2_EventScript_Usual
	copyvar VAR_0x8005, VAR_RESULT
	addvar VAR_0x8005, 1
	goto CogilysCity_House2_EventScript_Choose

CogilysCity_House2_EventScript_Shirts2::
	message CogilysCity_House2_Text_WhichShirt
	waitmessage
	multichoice 0, 0, MULTICHOICE_OUTFIT_SHIRTS_2, FALSE
	goto_if_eq VAR_RESULT, SCR_MENU_CANCEL, CogilysCity_House2_EventScript_Kind
	goto_if_eq VAR_RESULT, 5, CogilysCity_House2_EventScript_Shirts1
	goto_if_eq VAR_RESULT, 6, CogilysCity_House2_EventScript_Usual
	copyvar VAR_0x8005, VAR_RESULT
	addvar VAR_0x8005, 6
	goto CogilysCity_House2_EventScript_Choose

CogilysCity_House2_EventScript_Choose::
	special Outfit_CheckOwned
	goto_if_eq VAR_RESULT, TRUE, CogilysCity_House2_EventScript_Wear
	showmoneybox 0, 0
	special Outfit_CheckOwned @ The money box uses the same string buffer as the name
	goto_if_eq VAR_0x8004, 1, CogilysCity_House2_EventScript_BuyShirt
	msgbox CogilysCity_House2_Text_PriceHat, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CogilysCity_House2_EventScript_NoSale
	checkmoney 2000
	goto_if_eq VAR_RESULT, FALSE, CogilysCity_House2_EventScript_NoMoney
	removemoney 2000
	goto CogilysCity_House2_EventScript_Sold

CogilysCity_House2_EventScript_BuyShirt::
	msgbox CogilysCity_House2_Text_PriceShirt, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CogilysCity_House2_EventScript_NoSale
	checkmoney 3000
	goto_if_eq VAR_RESULT, FALSE, CogilysCity_House2_EventScript_NoMoney
	removemoney 3000
	goto CogilysCity_House2_EventScript_Sold

CogilysCity_House2_EventScript_Sold::
	updatemoneybox
	playse SE_SHOP
	waitse
	special Outfit_Buy
	hidemoneybox
	goto CogilysCity_House2_EventScript_Wear

CogilysCity_House2_EventScript_Wear::
	closemessage
	fadescreen FADE_TO_BLACK
	special Outfit_Wear
	playse SE_USE_ITEM
	delay 30
	fadescreen FADE_FROM_BLACK
	msgbox CogilysCity_House2_Text_LooksGood
	goto CogilysCity_House2_EventScript_Kind

CogilysCity_House2_EventScript_Usual::
	setvar VAR_0x8005, 0
	goto CogilysCity_House2_EventScript_Wear

CogilysCity_House2_EventScript_NoSale::
	hidemoneybox
	goto CogilysCity_House2_EventScript_Kind

CogilysCity_House2_EventScript_NoMoney::
	hidemoneybox
	msgbox CogilysCity_House2_Text_NoMoney
	goto CogilysCity_House2_EventScript_Kind

CogilysCity_House2_EventScript_Lass::
	msgbox CogilysCity_House2_Text_Lass, MSGBOX_NPC
	end

CogilysCity_House2_EventScript_Boy::
	msgbox CogilysCity_House2_Text_Boy, MSGBOX_NPC
	end

