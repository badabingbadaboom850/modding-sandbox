
@ Bijuu learns that being known is warmer than being copied.
TrioMirrorHouse_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, TrioMirror_Load
	.byte 0
TrioMirror_Load:
	call_if_ge VAR_TRIO_RIFT_BIJUU_STATE, 3, TrioMirror_Restore
	end
TrioMirror_Entrance::
	lockall
	faceplayer
	goto_if_unset FLAG_TRIO_RIFT_COURAGE_RECEIVED, TrioMirror_NotReady
	call TrioSisters_CheckAll
	goto_if_eq VAR_RESULT, FALSE, TrioRift_Missing
	msgbox TrioMirror_OfferText, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, TrioRift_End
	closemessage
	call_if_eq VAR_TRIO_RIFT_BIJUU_STATE, 0, TrioMirror_Curtain
	warp MAP_TRIO_MIRROR_HOUSE, 4, 7
	waitstate
	goto TrioRift_End
TrioMirror_NotReady:
	msgbox TrioMirror_NotReadyText, MSGBOX_DEFAULT
	goto TrioRift_End
TrioMirror_Exit::
	lockall
	faceplayer
	msgbox TrioRift_ExitText, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, TrioRift_End
	closemessage
	warp MAP_GOLDENROD_CITY_POKEMON_CENTER, 7, 6
	waitstate
	goto TrioRift_End
TrioMirror_Riko::
	lockall
	faceplayer
	call TrioSisters_CheckAll
	goto_if_eq VAR_RESULT, FALSE, TrioRift_Missing
	goto_if_ge VAR_TRIO_RIFT_BIJUU_STATE, 1, TrioMirror_RikoHint
	setvar VAR_TRIO_RIFT_BIJUU_STATE, 1
TrioMirror_RikoHint:
	checkspecies SPECIES_RIKO_ECHO
	goto_if_eq VAR_RESULT, TRUE, TrioMirror_TwoVoices
	msgbox TrioMirror_RikoText, MSGBOX_DEFAULT
	goto TrioRift_End
TrioMirror_TwoVoices:
	msgbox TrioMirror_TwoVoicesText, MSGBOX_DEFAULT
	goto TrioRift_End
TrioMirror_Penny::
	lockall
	faceplayer
	call TrioSisters_CheckAll
	goto_if_eq VAR_RESULT, FALSE, TrioRift_Missing
	goto_if_eq VAR_TRIO_RIFT_BIJUU_STATE, 0, TrioMirror_FirstHint
	goto_if_ge VAR_TRIO_RIFT_BIJUU_STATE, 2, TrioMirror_PennyHint
	setvar VAR_TRIO_RIFT_BIJUU_STATE, 2
TrioMirror_PennyHint:
	checkspecies SPECIES_PENNY_GUARDIAN
	goto_if_eq VAR_RESULT, TRUE, TrioMirror_ArmoredSister
	msgbox TrioMirror_PennyText, MSGBOX_DEFAULT
	goto TrioRift_End
TrioMirror_ArmoredSister:
	msgbox TrioMirror_ArmoredText, MSGBOX_DEFAULT
	goto TrioRift_End
TrioMirror_FirstHint:
	msgbox TrioMirror_FirstHintText, MSGBOX_DEFAULT
	goto TrioRift_End
TrioMirror_CopyA::
	lockall
	faceplayer
	msgbox TrioMirror_CopyAText, MSGBOX_DEFAULT
	goto_if_ne VAR_TRIO_RIFT_BIJUU_STATE, 2, TrioRift_End
	msgbox TrioMirror_ChooseText, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, TrioRift_End
	msgbox TrioMirror_FalseAText, MSGBOX_DEFAULT
	goto TrioRift_End
TrioMirror_CopyB::
	lockall
	faceplayer
	msgbox TrioMirror_CopyBText, MSGBOX_DEFAULT
	goto_if_ne VAR_TRIO_RIFT_BIJUU_STATE, 2, TrioRift_End
	msgbox TrioMirror_ChooseText, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, TrioRift_End
	msgbox TrioMirror_FalseBText, MSGBOX_DEFAULT
	goto TrioRift_End
TrioMirror_Real::
	lockall
	faceplayer
	msgbox TrioMirror_RealText, MSGBOX_DEFAULT
	goto_if_ge VAR_TRIO_RIFT_BIJUU_STATE, 3, TrioRift_End
	goto_if_ne VAR_TRIO_RIFT_BIJUU_STATE, 2, TrioMirror_FirstHint
	call TrioSisters_CheckAll
	goto_if_eq VAR_RESULT, FALSE, TrioRift_Missing
	msgbox TrioMirror_ChooseText, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, TrioRift_End
	setvar VAR_TRIO_RIFT_BIJUU_STATE, 3
	playse SE_GLASS_FLUTE
	call TrioMirror_Restore
	special DrawWholeMapView
	msgbox TrioMirror_FoundText, MSGBOX_DEFAULT
	goto TrioRift_End
TrioMirror_Guardian::
	lockall
	faceplayer
	goto_if_set FLAG_TRIO_RIFT_FIRE_RECEIVED, TrioMirror_Reunion
	goto_if_ge VAR_TRIO_RIFT_BIJUU_STATE, 4, TrioMirror_Victory
	goto_if_ne VAR_TRIO_RIFT_BIJUU_STATE, 3, TrioMirror_FirstHint
	call TrioSisters_CheckAll
	goto_if_eq VAR_RESULT, FALSE, TrioRift_Missing
	msgbox TrioMirror_GuardianText, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, TrioRift_End
TrioMirror_Fight:
	call_if_eq VAR_TRIO_RIFT_BIJUU_STATE, 3, TrioMirror_Ceremony
	setvar VAR_0x8004, SPECIES_BIJUU_EMBER
	specialvar VAR_RESULT, PrepareTrioSpiritTrial
	goto_if_eq VAR_RESULT, FALSE, TrioRift_Missing
	closemessage
	playmoncry SPECIES_BIJUU_EMBER, CRY_MODE_ENCOUNTER
	waitmoncry
	special BattleSetup_StartTrioSpiritTrial
	waitstate
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_set FLAG_TRIO_RIFT_FIRE_RECEIVED, TrioMirror_PracticeEnd
	goto_if_ne VAR_RESULT, B_OUTCOME_WON, TrioMirror_Retry
	setvar VAR_TRIO_RIFT_BIJUU_STATE, 4
	playse SE_SHINY
	msgbox TrioMirror_FinaleText, MSGBOX_DEFAULT
TrioMirror_Victory:
	msgbox TrioMirror_VictoryText, MSGBOX_DEFAULT
	goto_if_set FLAG_TRIO_RIFT_FIRE_RECEIVED, TrioRift_End
	giveitem ITEM_BIJUUS_FIRE
	goto_if_eq VAR_RESULT, FALSE, TrioMirror_Pending
	setflag FLAG_TRIO_RIFT_FIRE_RECEIVED
	setvar VAR_TRIO_RIFT_BIJUU_STATE, 5
	msgbox TrioMirror_GiftText, MSGBOX_DEFAULT
	goto TrioRift_End
TrioMirror_Retry:
	msgbox TrioMirror_RetryText, MSGBOX_DEFAULT
	goto TrioRift_End
TrioMirror_Pending:
	msgbox TrioMirror_PendingText, MSGBOX_DEFAULT
	goto TrioRift_End
TrioMirror_ReadMemory::
	msgbox TrioMirror_VictoryText, MSGBOX_DEFAULT
	return
TrioMirror_OfferText:
	.string "The mirrors are stirring.\nVisit Bijuu's Mirror\pHouse? You can leave any\ntime.$"
TrioMirror_NotReadyText:
	.string "Earn Riko's Courage in\nEcho Woods first. A\pfamiliar cat awaits beyond\nthe mirrors.$"
TrioMirror_RikoText:
	.string "Riko: She taps twice on\nthe window when she wants\pto come in.\pOnce means she wants ME\nto open it for no reason.$"
TrioMirror_TwoVoicesText:
	.string "Both heads agree. Two\ntaps on the window means\plet me in. One is a\nprank.$"
TrioMirror_PennyText:
	.string "Penny remembers a storm.\nAfter two taps, Bijuu\pcame inside.\pShe sat with her back to\nPenny and watched the\pdoor all night.$"
TrioMirror_ArmoredText:
	.string "Penny taps her shield\ntwice. On stormy nights\pBijuu sat facing the\ndoor.$"
TrioMirror_FirstHintText:
	.string "Listen to Riko, then\nPenny. Their little\pmemories can guide you\nthrough mirrors.$"
TrioMirror_CopyAText:
	.string "Two taps. The cat climbs\nonto Penny's blanket and\psettles nose to nose.$"
TrioMirror_CopyBText:
	.string "One tap. She slips inside\nand keeps her eyes on the\pdoor.$"
TrioMirror_RealText:
	.string "Tap. Tap.\pThe cat curls around\nPenny's feet. One ear\pturns toward the door.$"
TrioMirror_ChooseText:
	.string "Is this your Bijuu?$"
TrioMirror_FoundText:
	.string "The other two cats fog\nthe glass with their\pnoses.\pBijuu draws a tiny fish\nin the mist. Both copies\ptry to eat it.$"
TrioMirror_GuardianText:
	.string "A violet flame runs along\nthe silver frame.\pFace the guardian behind\nthe glass?$"
TrioMirror_VictoryText:
	.string "Three tails flick. Two\nare reflections.\pPenny falls asleep before\nthe thunder stops. Bijuu\pkeeps watch.$"
TrioMirror_GiftText:
	.string "Keep Bijuu's Fire. Use it\nfrom Key Items on Bijuu to\pawaken her Ember form. Use\nagain to return. Penny's\planterns await next.$"
TrioMirror_PendingText:
	.string "Your Bag has no room.\nBijuu's Fire waits here.\pReturn whenever you like.\nNo new battle is needed.$"

TrioMirror_Reunion:
	msgbox TrioMirror_PeaceText, MSGBOX_DEFAULT
	call TrioSisters_CheckAll
	goto_if_eq VAR_RESULT, FALSE, TrioRift_End
	msgbox TrioMirror_PracticeText, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, TrioMirror_Fight
	goto TrioRift_End
TrioMirror_PracticeEnd:
	msgbox TrioMirror_AfterText, MSGBOX_DEFAULT
	goto TrioRift_End

TrioMirror_PeaceText:
	.string "The real Bijuu has taught\nboth copies to knock over\pthe same vase.$"

TrioMirror_PracticeText:
	.string "Friendly rematch? All\nhealed after. No prize.$"

TrioMirror_AfterText:
	.string "All three cats bow. Only\none steals your seat.$"

TrioMirror_FalseAText:
	.string "Penny tilts her head. Who\nwas watching the door?$"

TrioMirror_FalseBText:
	.string "Riko: Count the taps. I\nhave opened that window\pWAY too many times.$"

TrioMirror_RetryText:
	.string "Your girls are healed.\nThe glass remembers who\pyou chose. Try again any\ntime.$"

TrioMirrorHouse_SecretGlass::
	lockall
	msgbox TrioMirrorHouse_SecretGlassText, MSGBOX_DEFAULT
	releaseall
	end

TrioMirrorHouse_SecretGlassText:
	.string "A paw print on the glass.\nUnder it, two little\pdots.$"

TrioMirrorHouse_SecretFrame::
	lockall
	msgbox TrioMirrorHouse_SecretFrameText, MSGBOX_DEFAULT
	releaseall
	end

TrioMirrorHouse_SecretFrameText:
	.string "Scratched into the frame:\nWhen it thunders, who\pkeeps watch?$"

TrioMirror_Restore:
	setmetatile 2, 5, 0x400, FALSE
	setmetatile 8, 5, 0x400, FALSE
	setmetatile 5, 5, 0x400, FALSE
	return

TrioMirror_Curtain:
	playse SE_M_REFLECT
	msgbox TrioMirror_CurtainText, MSGBOX_DEFAULT
	closemessage
	return

TrioMirror_Ceremony:
	closemessage
	setmetatile 2, 5, 0x404, FALSE
	setmetatile 8, 5, 0x404, FALSE
	setmetatile 5, 5, 0x404, FALSE
	special DrawWholeMapView
	delay 12
	setmetatile 2, 5, 0x400, FALSE
	playse SE_PIN
	special DrawWholeMapView
	delay 18
	setmetatile 8, 5, 0x400, FALSE
	playse SE_BALL_OPEN
	special DrawWholeMapView
	delay 18
	setmetatile 5, 5, 0x400, FALSE
	playse SE_M_REFLECT
	special DrawWholeMapView
	delay 18
	msgbox TrioMirror_CeremonyText, MSGBOX_DEFAULT
	closemessage
	return
TrioMirror_CurtainText:
	.string "THE LOOKING GLASS BALL\pThree tails. Three\nperfect reflections.\pSomewhere in the glass, a\nlittle paw taps twice.$"
TrioMirror_CeremonyText:
	.string "The glass goes dark.\pTap. Tap.\pThree blue flames bow to\nthe only cat who stayed.$"
TrioMirror_FinaleText:
	.string "The glass clears. For a\nmoment, all you see is\pyourself.\pThen three little faces\nsqueeze into the frame.$"
