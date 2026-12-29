@ Gate and saved selection stay with the original host.
TrioEchoCatchup_Guide::
	lockall
	faceplayer
	goto_if_unset FLAG_TRIO_FESTIVAL_PICNIC, TrioRift_NotReady
	goto_if_unset FLAG_TRIO_RIFT_COURAGE_RECEIVED, TrioEchoCatchup_Woods
	goto_if_unset FLAG_TRIO_RIFT_FIRE_RECEIVED, TrioEchoCatchup_Mirror
	goto_if_unset FLAG_TRIO_RIFT_BRAVERY_RECEIVED, TrioEchoCatchup_Lights
	msgbox TrioEchoCatchup_DoneText, MSGBOX_DEFAULT
	goto TrioRift_Entrance
TrioEchoCatchup_Woods:
	goto_if_ge VAR_TRIO_RIFT_RIKO_STATE, 4, TrioEchoCatchup_Collect
	msgbox TrioEchoCatchup_Text, MSGBOX_DEFAULT
	goto TrioRift_Entrance
TrioEchoCatchup_Mirror:
	goto_if_ge VAR_TRIO_RIFT_BIJUU_STATE, 4, TrioEchoCatchup_Collect
	msgbox TrioEchoCatchup_MirrorText, MSGBOX_DEFAULT
	goto TrioRift_Entrance
TrioEchoCatchup_Lights:
	goto_if_ge VAR_TRIO_RIFT_PENNY_STATE, 4, TrioEchoCatchup_Collect
	msgbox TrioEchoCatchup_LightsText, MSGBOX_DEFAULT
	goto TrioRift_Entrance
TrioEchoCatchup_Collect:
	msgbox TrioEchoCatchup_CollectText, MSGBOX_DEFAULT
	goto TrioRift_Entrance

TrioEchoCatchup_Text:
	.string "Riko hears two voices in\nEcho Woods. Both insist\pthey're in charge.\pBring all three girls.\nGuardians can be ten\plevels above your best.\pYou'll come back here.\nYour progress stays put.$"

TrioEchoCatchup_MirrorText:
	.string "In the Mirror House, one\ncat knows a family\psecret. Ask both sisters\nfirst.\pI'll bring you back here.$"

TrioEchoCatchup_LightsText:
	.string "Penny has a light to\ncarry. Her sisters know\pthe way.\pI'll bring you back here.$"

TrioEchoCatchup_CollectText:
	.string "You already won! Leave\nroom in your Bag and ask\pthe guardian for her\ngift.\pNo fight this time.$"

TrioEchoCatchup_DoneText:
	.string "All three charms! Visit\nfor a cuddle or ask a\pguardian for a rematch.\pYou'll come back here.$"
