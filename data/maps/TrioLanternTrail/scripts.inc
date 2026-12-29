






@ Independent first Rift chapter. All progression is saved; no on-frame battles.
TrioLanternTrail_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, TrioLantern_Load
	map_script MAP_SCRIPT_ON_TRANSITION, TrioLantern_Lights
	.byte 0
TrioLantern_Load:
	call TrioLantern_Paths
	end
TrioLantern_Paths:
	call_if_ge VAR_TRIO_RIFT_PENNY_STATE, 1, TrioLantern_Open1
	call_if_ge VAR_TRIO_RIFT_PENNY_STATE, 2, TrioLantern_Open2
	call_if_ge VAR_TRIO_RIFT_PENNY_STATE, 3, TrioLantern_Open3
	return
TrioLantern_Entrance::
	lockall
	faceplayer
	goto_if_unset FLAG_TRIO_RIFT_FIRE_RECEIVED, TrioLantern_NotReady
	call TrioSisters_CheckAll
	goto_if_eq VAR_RESULT, FALSE, TrioLantern_Missing
	msgbox TrioLantern_OfferText, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, TrioLantern_End
	closemessage
	call_if_eq VAR_TRIO_RIFT_PENNY_STATE, 0, TrioLantern_Curtain
	warp MAP_TRIO_LANTERN_TRAIL, 12, 27
	waitstate
	goto TrioLantern_End
TrioLantern_NotReady:
	msgbox TrioLantern_NotReadyText, MSGBOX_DEFAULT
	goto TrioLantern_End
TrioLantern_Missing:
	msgbox TrioLantern_MissingText, MSGBOX_DEFAULT
	goto TrioLantern_End
TrioLantern_Exit::
	lockall
	faceplayer
	msgbox TrioLantern_ExitText, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, TrioLantern_End
	closemessage
	setflashlevel 0
	warp MAP_GOLDENROD_CITY_POKEMON_CENTER, 7, 6
	waitstate
	goto TrioLantern_End
TrioLantern_Riko::
	lockall
	faceplayer
	checkspecies SPECIES_RIKO_ECHO
	goto_if_eq VAR_RESULT, TRUE, TrioLantern_EchoForm
	checkspecies SPECIES_RIKO_WING
	goto_if_eq VAR_RESULT, TRUE, TrioLantern_Wing
	msgbox TrioLantern_RikoText, MSGBOX_DEFAULT
	goto TrioLantern_End
TrioLantern_Wing:
	msgbox TrioLantern_WingText, MSGBOX_DEFAULT
	goto TrioLantern_End
TrioLantern_Bijuu::
	lockall
	faceplayer
	checkspecies SPECIES_BIJUU_EMBER
	goto_if_eq VAR_RESULT, TRUE, TrioLantern_Ember
	checkspecies SPECIES_BIJUU_PSYCHIC
	goto_if_eq VAR_RESULT, TRUE, TrioLantern_Psychic
	msgbox TrioLantern_BijuuText, MSGBOX_DEFAULT
	goto TrioLantern_End
TrioLantern_Psychic:
	msgbox TrioLantern_PsychicText, MSGBOX_DEFAULT
	goto TrioLantern_End
TrioLantern_Penny::
	lockall
	faceplayer
	checkspecies SPECIES_PENNY_BRAVE
	goto_if_eq VAR_RESULT, TRUE, TrioLantern_BravePenny
	checkspecies SPECIES_PENNY_GUARDIAN
	goto_if_eq VAR_RESULT, TRUE, TrioLantern_Armor
	msgbox TrioLantern_PennyText, MSGBOX_DEFAULT
	goto TrioLantern_End
TrioLantern_Armor:
	msgbox TrioLantern_ArmorText, MSGBOX_DEFAULT
	goto TrioLantern_End
TrioLantern_Light1::
	lockall
	faceplayer
	goto_if_ge VAR_TRIO_RIFT_PENNY_STATE, 1, TrioLantern_Already
	goto_if_ne VAR_TRIO_RIFT_PENNY_STATE, 0, TrioLantern_Order
	call TrioSisters_CheckAll
	goto_if_eq VAR_RESULT, FALSE, TrioLantern_Missing
	msgbox TrioLantern_Light1Text, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, TrioLantern_End
	playmoncry SPECIES_RIKO, CRY_MODE_NORMAL
	waitmoncry
	msgbox TrioLantern_Answer1Text, MSGBOX_DEFAULT
	setvar VAR_TRIO_RIFT_PENNY_STATE, 1
	playse SE_M_HEAL_BELL
	call TrioLantern_Open1
	special DrawWholeMapView
	animateflash 3
	setflashlevel 3
	goto TrioLantern_End
TrioLantern_Light2::
	lockall
	faceplayer
	goto_if_ge VAR_TRIO_RIFT_PENNY_STATE, 2, TrioLantern_Already
	goto_if_ne VAR_TRIO_RIFT_PENNY_STATE, 1, TrioLantern_Order
	call TrioSisters_CheckAll
	goto_if_eq VAR_RESULT, FALSE, TrioLantern_Missing
	msgbox TrioLantern_Light2Text, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, TrioLantern_End
	playmoncry SPECIES_BIJUU, CRY_MODE_NORMAL
	waitmoncry
	msgbox TrioLantern_Answer2Text, MSGBOX_DEFAULT
	setvar VAR_TRIO_RIFT_PENNY_STATE, 2
	playse SE_M_HEAL_BELL
	call TrioLantern_Open2
	special DrawWholeMapView
	animateflash 2
	setflashlevel 2
	goto TrioLantern_End
TrioLantern_Light3::
	lockall
	faceplayer
	goto_if_ge VAR_TRIO_RIFT_PENNY_STATE, 3, TrioLantern_Already
	goto_if_ne VAR_TRIO_RIFT_PENNY_STATE, 2, TrioLantern_Order
	call TrioSisters_CheckAll
	goto_if_eq VAR_RESULT, FALSE, TrioLantern_Missing
	msgbox TrioLantern_Light3Text, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, TrioLantern_End
	playmoncry SPECIES_FIDOUGH, CRY_MODE_NORMAL
	waitmoncry
	msgbox TrioLantern_Answer3Text, MSGBOX_DEFAULT
	setvar VAR_TRIO_RIFT_PENNY_STATE, 3
	playse SE_M_HEAL_BELL
	call TrioLantern_Open3
	special DrawWholeMapView
	animateflash 0
	setflashlevel 0
	goto TrioLantern_End
TrioLantern_Open1:
	setmetatile 11, 24, 0x40C, FALSE
	setmetatile 12, 24, 0x40C, FALSE
	setmetatile 11, 25, 0x40C, FALSE
	setmetatile 12, 25, 0x40C, FALSE
	return
TrioLantern_Open2:
	setmetatile 11, 16, 0x40C, FALSE
	setmetatile 12, 16, 0x40C, FALSE
	setmetatile 11, 17, 0x40C, FALSE
	setmetatile 12, 17, 0x40C, FALSE
	return
TrioLantern_Open3:
	call TrioLantern_Restore
	setmetatile 11, 8, 0x40C, FALSE
	setmetatile 12, 8, 0x40C, FALSE
	setmetatile 11, 9, 0x40C, FALSE
	setmetatile 12, 9, 0x40C, FALSE
	return
TrioLantern_Already:
	msgbox TrioLantern_AlreadyText, MSGBOX_DEFAULT
	goto TrioLantern_End
TrioLantern_Order:
	msgbox TrioLantern_OrderText, MSGBOX_DEFAULT
	goto TrioLantern_End
TrioLantern_Guardian::
	lockall
	faceplayer
	goto_if_set FLAG_TRIO_RIFT_BRAVERY_RECEIVED, TrioLantern_Reunion
	goto_if_ge VAR_TRIO_RIFT_PENNY_STATE, 4, TrioLantern_Victory
	goto_if_ne VAR_TRIO_RIFT_PENNY_STATE, 3, TrioLantern_Order
	call TrioSisters_CheckAll
	goto_if_eq VAR_RESULT, FALSE, TrioLantern_Missing
	msgbox TrioLantern_GuardianText, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, TrioLantern_End
TrioLantern_Fight:
	call_if_eq VAR_TRIO_RIFT_PENNY_STATE, 3, TrioLantern_Ceremony
	setvar VAR_0x8004, SPECIES_PENNY_BRAVE
	specialvar VAR_RESULT, PrepareTrioSpiritTrial
	goto_if_eq VAR_RESULT, FALSE, TrioLantern_Missing
	closemessage
	playmoncry SPECIES_PENNY_BRAVE, CRY_MODE_ENCOUNTER
	waitmoncry
	special BattleSetup_StartTrioSpiritTrial
	waitstate
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_set FLAG_TRIO_RIFT_BRAVERY_RECEIVED, TrioLantern_PracticeEnd
	goto_if_ne VAR_RESULT, B_OUTCOME_WON, TrioLantern_Retry
	setvar VAR_TRIO_RIFT_PENNY_STATE, 4
	playse SE_SHINY
	msgbox TrioLantern_FinaleText, MSGBOX_DEFAULT
TrioLantern_Victory:
	msgbox TrioLantern_VictoryText, MSGBOX_DEFAULT
	goto_if_set FLAG_TRIO_RIFT_BRAVERY_RECEIVED, TrioLantern_End
	giveitem ITEM_PENNYS_BRAVERY
	goto_if_eq VAR_RESULT, FALSE, TrioLantern_Pending
	setflag FLAG_TRIO_RIFT_BRAVERY_RECEIVED
	setvar VAR_TRIO_RIFT_PENNY_STATE, 5
	msgbox TrioLantern_GiftText, MSGBOX_DEFAULT
	goto TrioLantern_End
TrioLantern_Pending:
	msgbox TrioLantern_PendingText, MSGBOX_DEFAULT
	goto TrioLantern_End
TrioLantern_Retry:
	msgbox TrioLantern_RetryText, MSGBOX_DEFAULT
TrioLantern_End:
	releaseall
	end
TrioLantern_OfferText:
	.string "Penny's lanterns are\nwaiting. Visit the Lantern\pTrail? You can return any\ntime.$"
TrioLantern_NotReadyText:
	.string "Earn Bijuu's Fire in the\nMirror House first. A\plittle light goes a long\nway.$"
TrioLantern_MissingText:
	.string "Bring Riko, Bijuu and\nPenny to explore together.$"
TrioLantern_ExitText:
	.string "Back to the Center? Your\npath stays open.$"
TrioLantern_RikoText:
	.string "Riko stays beside Penny. A\nbark can find a path.\pTaking a step is Penny's\nchoice.$"
TrioLantern_WingText:
	.string "Riko folds her wings. She\nwill walk with Penny. No\psister gets left behind.$"
TrioLantern_BijuuText:
	.string "Bijuu waits by the next\nlight. She will not rush\pPenny. The trail is safe\ntogether.$"
TrioLantern_PsychicText:
	.string "Bijuu feels Penny's worry.\nShe settles beside her.\pBeing afraid does not mean\nbeing alone.$"
TrioLantern_PennyText:
	.string "Penny sees a little\nlantern. She takes one\psmall step. Her sisters\ntake it too.$"
TrioLantern_ArmorText:
	.string "Penny lowers her shield\nso Riko can nuzzle her.\pBeing brave means keeping\nyour family close.$"
TrioLantern_Light1Text:
	.string "Rain on the old roof. Let\nRiko light the porch?$"
TrioLantern_Answer1Text:
	.string "Penny steadies Riko with\na long shoulder. The next\plight is to the left.$"
TrioLantern_Light2Text:
	.string "The bridge creaks. Let\nBijuu carry the light?$"
TrioLantern_Answer2Text:
	.string "Bijuu hops over a puddle\nand misses. Penny snorts.\pA light flickers to the\nright.$"
TrioLantern_Light3Text:
	.string "Penny takes the handle in\nher mouth. Let her lead?$"
TrioLantern_Answer3Text:
	.string "The trail bends uphill.\pPenny looks back. Riko\nand Bijuu are still\pthere.\pThis time she takes the\nnext step first.$"
TrioLantern_AlreadyText:
	.string "This lantern is already\nlit. Penny pauses for a\pcuddle.$"
TrioLantern_OrderText:
	.string "A nearer lantern is\nwaiting. One small step at\pa time.$"
TrioLantern_GuardianText:
	.string "A little house glows on\nthe hill. A familiar\pshape waits at the gate.\pWalk beside Penny into\nher trial?$"
TrioLantern_VictoryText:
	.string "Penny sets her lantern on\nthe front step.\pRiko goes in. Bijuu goes\nin. Penny waits.\pShe is holding the door\nfor you.$"
TrioLantern_GiftText:
	.string "Keep Penny's Bravery. Use\nit from Key Items for her\plightly armored Brave\nform. Use again to return.\pThree sisters, three\nsparks.$"
TrioLantern_PendingText:
	.string "Your Bag has no room.\nPenny's Bravery waits\phere. Return whenever you\nlike. No new battle is\pneeded.$"
TrioLantern_RetryText:
	.string "The guardian waits softly.\nAll the girls are healed.\pEvery lit lantern stays\nlit. Try again whenever\pyou want.$"

TrioLantern_ReadMemory::
	msgbox TrioLantern_VictoryText, MSGBOX_DEFAULT
	return

TrioLantern_EchoForm:
	msgbox TrioLantern_EchoFormText, MSGBOX_DEFAULT
	goto TrioLantern_End
TrioLantern_EchoFormText:
	.string "Two Riko heads hum softly.\nOne listens ahead. One\plistens to Penny. Both\nwalk at her pace.$"

@ Reconstruct light radius on entry/save reload; normal destinations reset darkness.
TrioLantern_Lights:
	goto_if_ge VAR_TRIO_RIFT_PENNY_STATE, 3, TrioLantern_Bright
	goto_if_eq VAR_TRIO_RIFT_PENNY_STATE, 2, TrioLantern_LightRadius2
	goto_if_eq VAR_TRIO_RIFT_PENNY_STATE, 1, TrioLantern_LightRadius3
	setflashlevel 4
	end
TrioLantern_LightRadius3:
	setflashlevel 3
	end
TrioLantern_LightRadius2:
	setflashlevel 2
	end
TrioLantern_Bright:
	setflashlevel 0
	end

TrioLantern_Ember:
	msgbox TrioLantern_EmberText, MSGBOX_DEFAULT
	goto TrioLantern_End
TrioLantern_EmberText:
	.string "Bijuu's tail flame glows.\nShe holds it low for\pPenny. Her spark is for\nkeeping a sister warm, not\pshowing off.$"

TrioLantern_BravePenny:
	msgbox TrioLantern_BravePennyText, MSGBOX_DEFAULT
	goto TrioLantern_End
TrioLantern_BravePennyText:
	.string "Penny taps her armor.\nHer sisters nuzzle her.\pNo shield is needed yet.\nSafe with both her girls.$"

TrioLantern_Reunion:
	msgbox TrioLantern_PeaceText, MSGBOX_DEFAULT
	call TrioSisters_CheckAll
	goto_if_eq VAR_RESULT, FALSE, TrioLantern_End
	msgbox TrioLantern_PracticeText, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, TrioLantern_Fight
	goto TrioLantern_End
TrioLantern_PracticeEnd:
	msgbox TrioLantern_AfterText, MSGBOX_DEFAULT
	goto TrioLantern_End

TrioLantern_PeaceText:
	.string "Penny trots ahead. Every\nfew steps she stops so\pyou can catch up.$"

TrioLantern_PracticeText:
	.string "Friendly rematch? All\nhealed after. No prize.$"

TrioLantern_AfterText:
	.string "Penny brings you the\nlantern. Time to walk\phome together.$"

TrioLanternTrail_SecretRail::
	lockall
	msgbox TrioLanternTrail_SecretRailText, MSGBOX_DEFAULT
	releaseall
	end

TrioLanternTrail_SecretRailText:
	.string "Three sets of muddy\nprints. One set goes back\pto wait for the others.$"

TrioLanternTrail_SecretHill::
	lockall
	msgbox TrioLanternTrail_SecretHillText, MSGBOX_DEFAULT
	releaseall
	end

TrioLanternTrail_SecretHillText:
	.string "A note from Scott: I left\nthe porch light on. Take\pas long as you need.$"

TrioLantern_Restore:
	setmetatile 8, 7, 0x400, FALSE
	setmetatile 15, 7, 0x400, FALSE
	setmetatile 8, 5, 0x400, FALSE
	setmetatile 15, 5, 0x400, FALSE
	setmetatile 8, 3, 0x400, FALSE
	setmetatile 15, 3, 0x400, FALSE
	return

TrioLantern_Curtain:
	playse SE_M_HEAL_BELL
	msgbox TrioLantern_CurtainText, MSGBOX_DEFAULT
	closemessage
	return

TrioLantern_Ceremony:
	closemessage
	setmetatile 8, 7, 0x404, FALSE
	setmetatile 15, 7, 0x404, FALSE
	setmetatile 8, 5, 0x404, FALSE
	setmetatile 15, 5, 0x404, FALSE
	setmetatile 8, 3, 0x404, FALSE
	setmetatile 15, 3, 0x404, FALSE
	special DrawWholeMapView
	delay 12
	setmetatile 8, 7, 0x400, FALSE
	setmetatile 15, 7, 0x400, FALSE
	playse SE_PIN
	special DrawWholeMapView
	delay 18
	setmetatile 8, 5, 0x400, FALSE
	setmetatile 15, 5, 0x400, FALSE
	playse SE_BALL_OPEN
	special DrawWholeMapView
	delay 18
	setmetatile 8, 3, 0x400, FALSE
	setmetatile 15, 3, 0x400, FALSE
	playse SE_M_HEAL_BELL
	special DrawWholeMapView
	delay 18
	msgbox TrioLantern_CeremonyText, MSGBOX_DEFAULT
	closemessage
	return
TrioLantern_CurtainText:
	.string "THE LIGHT LEFT ON\pA small house waits at\nthe top of the hill.\pSomeone left a light on\nfor Penny.$"
TrioLantern_CeremonyText:
	.string "Penny puts the lantern\ndown and looks up at you.\pThis time you follow her.\nOne by one, the porch\plights come on.$"
TrioLantern_FinaleText:
	.string "A lamp in the window. A\nwarm patch on the rug.\pPenny curls up there.\nHome was never very far.$"
