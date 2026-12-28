SpiritRampart_MapScripts::
	.byte 0

SpiritRampart_Exit::
	lock
	faceplayer
	msgbox SpiritRampart_Leave, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, TrioHomeSpirit_Decline
	closemessage
	warp MAP_BLACKTHORN_CITY, 30, 41
	waitstate
	release
	end

SpiritRampart_Ignite::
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
	playse SE_M_MOONLIGHT
	special DrawWholeMapView
	delay 19
	msgbox SpiritRampart_Sky, MSGBOX_DEFAULT
	closemessage
	return

SpiritRampart_Arrival:
	.string "THE KEEP OF DAWN\pThe street falls away.\pHigh above the clouds,\na porch light is on.\pPenny takes the lead.\pTalk to the guide below\nto return to town.$"
SpiritRampart_Sky:
	.string "One small paw strikes the\nstone.\pAn entire castle answers.\pPenny stands between you\nand the wind.$"
SpiritRampart_Return:
	.string "The great gates swing\nopen.\pPenny checks behind her.\nEveryone made it home.$"
SpiritRampart_Ready:
	.string "Face the Spirit of\nPenny here?$"
SpiritRampart_Leave:
	.string "Return to Blackthorn?\pYou can come back\nwhenever you like.$"
