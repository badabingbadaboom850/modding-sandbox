SpiritObservatory_MapScripts::
	.byte 0

SpiritObservatory_Exit::
	lock
	faceplayer
	msgbox SpiritObservatory_Leave, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, TrioHomeSpirit_Decline
	closemessage
	warp MAP_ECRUTEAK_CITY, 24, 17
	waitstate
	release
	end

SpiritObservatory_Ignite::
	setmetatile 5, 10, 0x400, FALSE
	setmetatile 13, 10, 0x400, FALSE
	playse SE_PIN
	special DrawWholeMapView
	delay 19
	setmetatile 5, 8, 0x400, FALSE
	setmetatile 13, 8, 0x400, FALSE
	playse SE_BALL_OPEN
	special DrawWholeMapView
	delay 19
	setmetatile 5, 6, 0x400, FALSE
	setmetatile 13, 6, 0x400, FALSE
	playse SE_M_REFLECT
	special DrawWholeMapView
	delay 19
	msgbox SpiritObservatory_Sky, MSGBOX_DEFAULT
	closemessage
	return

SpiritObservatory_Arrival:
	.string "THE NINTH SKY\pBijuu bats a spark out\nof the air.\pIt rolls up the sky.\pShe looks back at you.\nWell? Come on!\pTalk to the guide below\nto return to town.$"
SpiritObservatory_Sky:
	.string "Two tails trace a circle.\pThe stars inside it spin\nlike a ball of yarn.\pOne last tap.\nThe sky unravels.$"
SpiritObservatory_Return:
	.string "A single star falls into\nyour hands.\pBijuu nudges it back up\nwith her nose.$"
SpiritObservatory_Ready:
	.string "Face the Spirit of\nBijuu here?$"
SpiritObservatory_Leave:
	.string "Return to Ecruteak?\pYou can come back\nwhenever you like.$"
