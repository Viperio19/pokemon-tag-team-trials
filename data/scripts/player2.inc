EventScript_Player2_Singleplayer::
	lock
	goto_if_set FLAG_PLAYER_2_READY_TO_BATTLE_TOGETHER, EventScript_Player2_ReadyToBattle
	faceplayer
	callnative IsPlayerOne
	call_if_eq VAR_RESULT, TRUE, Player2Magma_Message_HiPlayer
	call_if_eq VAR_RESULT, FALSE, Player2Aqua_Message_HiPlayer
	waitmessage
	callnative UpdatePlayer2Pos
	goto_if_eq VAR_VOLCANION_CAVE_2F_STATE, 0, EventScript_Player2_MultiChoiceNoTrade
	multichoicedefault 21, 6, MULTI_PLAYER_2_TRADE, 0, FALSE
	switch VAR_RESULT
	case 0, Player2_Singleplayer_Talk
	case 1, Player2_Singleplayer_Trade
	case 2, Player2_Singleplayer_Cancel
	case MULTI_B_PRESSED, Player2_Singleplayer_Cancel
	release
	end

EventScript_Player2_MultiChoiceNoTrade::
	multichoicedefault 21, 8, MULTI_PLAYER_2, 0, FALSE
	switch VAR_RESULT
	case 0, Player2_Singleplayer_Talk
	case 1, Player2_Singleplayer_Cancel
	case MULTI_B_PRESSED, Player2_Singleplayer_Cancel
	release
	end

Player2_Singleplayer_Trade::
	@ choose player mon
	callnative IsPlayerOne
	copyvar VAR_0x8007, VAR_RESULT
	call_if_eq VAR_0x8007, TRUE, Player2Magma_Singleplayer_GiveWhatPokemon
	call_if_eq VAR_0x8007, FALSE, Player2Aqua_Singleplayer_GiveWhatPokemon
	special ChoosePartyMon
	copyvar VAR_0x800A, VAR_0x8004
	goto_if_ge VAR_0x800A, PARTY_SIZE, Player2_Singleplayer_Cancel
	specialvar VAR_0x8008, GetTradeSpecies
	goto_if_eq VAR_0x8008, SPECIES_NUMEL, Player2_Singleplayer_CantTradePokemon
	goto_if_eq VAR_0x8008, SPECIES_CARVANHA, Player2_Singleplayer_CantTradePokemon

	@ choose partner mon
	callnative SwitchParties
	call_if_eq VAR_0x8007, TRUE, Player2Magma_Singleplayer_ReceiveWhatPokemon
	call_if_eq VAR_0x8007, FALSE, Player2Aqua_Singleplayer_ReceiveWhatPokemon
	special ChoosePartyMon
	copyvar VAR_0x800B, VAR_0x8004
	specialvar VAR_0x8009, GetTradeSpecies
	callnative SwitchParties
	goto_if_eq VAR_0x8009, SPECIES_NUMEL, Player2_Singleplayer_CantTradePokemon
	goto_if_eq VAR_0x8009, SPECIES_CARVANHA, Player2_Singleplayer_CantTradePokemon
	goto_if_ge VAR_0x800B, PARTY_SIZE, Player2_Singleplayer_Cancel

	@ confirm trade
	callnative BufferSinglePlayerTradeNicknames
	call_if_eq VAR_0x8007, TRUE, Player2Magma_Singleplayer_GivePokemonForPokemon
	call_if_eq VAR_0x8007, FALSE, Player2Aqua_Singleplayer_GivePokemonForPokemon
	switch VAR_RESULT
	case NO, Player2_Singleplayer_Cancel
	case YES, Player2_Singleplayer_DoTrade
	case MULTI_B_PRESSED, Player2_Singleplayer_Cancel
	release
	end

Player2Magma_Singleplayer_GiveWhatPokemon::
	msgbox Player2Magma_Text_GiveWhatPokemon, MSGBOX_DEFAULT
	return

Player2Aqua_Singleplayer_GiveWhatPokemon::
	msgbox Player2Aqua_Text_GiveWhatPokemon, MSGBOX_DEFAULT
	return

Player2Magma_Singleplayer_ReceiveWhatPokemon::
	msgbox Player2Magma_Text_ReceiveWhatPokemon, MSGBOX_DEFAULT
	return

Player2Aqua_Singleplayer_ReceiveWhatPokemon::
	msgbox Player2Aqua_Text_ReceiveWhatPokemon, MSGBOX_DEFAULT
	return

Player2Magma_Singleplayer_GivePokemonForPokemon::
	msgbox Player2Magma_Text_GivePokemonForPokemon, MSGBOX_YESNO
	return

Player2Aqua_Singleplayer_GivePokemonForPokemon::
	msgbox Player2Aqua_Text_GivePokemonForPokemon, MSGBOX_YESNO
	return

Player2_Singleplayer_CantTradePokemon::
	msgbox Player2_Text_CantTradeStarterPokemon, MSGBOX_DEFAULT
	release
	end

Player2_Singleplayer_DoTrade::
	special DoSinglePlayerTradeScene
	callnative BufferSinglePlayerTradeNicknames
	call_if_eq VAR_0x8007, TRUE, Player2Magma_Singleplayer_TakeGoodCareOfPokemon
	call_if_eq VAR_0x8007, FALSE, Player2Aqua_Singleplayer_TakeGoodCareOfPokemon
	release
	end

Player2Magma_Singleplayer_TakeGoodCareOfPokemon::
	msgbox Player2Magma_Text_TakeGoodCareOfPokemon, MSGBOX_DEFAULT
	return

Player2Aqua_Singleplayer_TakeGoodCareOfPokemon::
	msgbox Player2Aqua_Text_TakeGoodCareOfPokemon, MSGBOX_DEFAULT
	return

Player2_Singleplayer_Talk::
	goto_if_unset FLAG_HIDE_VOLCANION_CAVE_1F_BREAKABLE_ROCK, Player2_Message_Talk
	goto_if_unset FLAG_DEFEATED_VOLCANION_CAVE_1F_GOLEM, Player2_Message_PreGolem
	goto_if_eq VAR_VOLCANION_CAVE_2F_STATE, 0, Player2_Message_PreRoom2
	goto_if_eq VAR_VOLCANION_CAVE_2F_STRENGTH_BUTTON_1, 0, Player2_Message_MudSliding
	goto_if_unset FLAG_DEFEATED_VOLCANION_CAVE_2F_EXEGGUTOR, Player2_Message_Exeggutor
	goto_if_eq VAR_VOLCANION_CAVE_2F_STRENGTH_BUTTON_2, 0, Player2_Message_MagmaWall
	goto_if_eq VAR_VOLCANION_CAVE_2F_STRENGTH_BUTTON_4, 0, Player2_Message_Holes
	goto_if_eq VAR_VOLCANION_CAVE_3F_STATE, 0, Player2_Message_PreRoom3
	goto_if_ne VAR_CURRENT_HP_BAR_COLOR, 3, Player2_Message_Room3Main
	goto_if_ne VAR_VOLCANION_CAVE_3F_PIKACHU_STATE, 100, Player2_Message_Room3Main
	goto_if_ne VAR_ZINNIA_STATE, 1, Player2_Message_Room3Main
	msgbox Player2_Text_PreVolcanion, MSGBOX_DEFAULT
	callnative IsMultiplayer
	goto_if_eq VAR_RESULT, TRUE, Player2_Multiplayer_TalkFinish
	release
	end
	
Player2_Message_Talk::
	msgbox Player2_Text_Talk, MSGBOX_DEFAULT
	callnative IsMultiplayer
	goto_if_eq VAR_RESULT, TRUE, Player2_Multiplayer_TalkFinish
	release
	end

Player2_Text_Talk::
	.string "{SPEAKER NAME_PLAYER_AQUA COLOR_AQUA}This sucks!!!\p"
	.string "{SPEAKER NAME_PLAYER_MAGMA COLOR_MAGMA}Yes, I'm aware that TEAM AQUA is the\n"
	.string "objectively worse organization here.\p"
	.string "{SPEAKER NAME_PLAYER_AQUA COLOR_AQUA}Oh come on, you know that's\n"
	.string "not what I meant!\p"
	.string "There's this stupid rock in my way!!\p"
	.string "If only SHELLY had enough DYNAMO\n"
	.string "BADGES to give to all of us…\p"
	.string "Even then, I don't have a POKéMON\n"
	.string "that knows ROCK SMASH.\p"
	.string "{SPEAKER NAME_PLAYER_MAGMA COLOR_MAGMA}Sounds to me like there's\n"
	.string "nothing you can do about that.\p"
	.string "Good luck, sucker!!$"

Player2_Message_PreGolem::
	msgbox Player2_Text_PreGolem, MSGBOX_DEFAULT
	callnative IsMultiplayer
	goto_if_eq VAR_RESULT, TRUE, Player2_Multiplayer_TalkFinish
	release
	end

Player2_Text_PreGolem::
	.string "{SPEAKER NAME_PLAYER_MAGMA COLOR_MAGMA}{FONT 5}hmmmm… mmgrmh… mrgrgr…\p"
	.string "{SPEAKER NAME_PLAYER_AQUA COLOR_AQUA}{FONT_NORMAL}Hey, quit mumbling!\p"
	.string "If you have another insult for me\n"
	.string "then just spit it out already!!\p"
	.string "{SPEAKER NAME_PLAYER_MAGMA COLOR_MAGMA}Shockingly, that isn't what I was\n"
	.string "planning this time.\p"
	.string "I'm simply thinking about my strategy\n"
	.string "to beat the GOLEM blocking the exit.\p"
	.string "{FONT 5}I have no problems when it uses\n"
	.string "THUNDERPUNCH, but I can't easily\l"
	.string "take an EARTHQUAKE.\p"
	.string "I wonder if there's a way to\n"
	.string "avoid both of its moves…\p"
	.string "{SPEAKER NAME_PLAYER_AQUA COLOR_AQUA}{FONT_NORMAL}Sweet! Thanks for the tips, loose lips!\p"
	.string "{SPEAKER NAME_PLAYER_MAGMA COLOR_MAGMA}Wait… I said that all out LOUD???$"

Player2_Message_PreRoom2::
	msgbox Player2_Text_PreRoom2, MSGBOX_DEFAULT
	callnative IsMultiplayer
	goto_if_eq VAR_RESULT, TRUE, Player2_Multiplayer_TalkFinish
	release
	end

Player2_Text_PreRoom2::
	.string "{SPEAKER NAME_PLAYER_AQUA COLOR_AQUA}You know, I could get used to\n"
	.string "this teamwork thing!\p"
	.string "But only if you were a TEAM AQUA GRUNT,\n"
	.string "of course.\p"
	.string "{SPEAKER NAME_PLAYER_MAGMA COLOR_MAGMA}Go bother a TEAM AQUA GRUNT and\n"
	.string "leave me alone, then.$"

Player2_Message_MudSliding::
	msgbox Player2_Text_MudSliding, MSGBOX_DEFAULT
	callnative IsMultiplayer
	goto_if_eq VAR_RESULT, TRUE, Player2_Multiplayer_TalkFinish
	release
	end

Player2_Text_MudSliding::
	.string "{SPEAKER NAME_PLAYER_MAGMA COLOR_MAGMA}Mud. My least favourite kind of dirt.\n"
	.string "It's so slippery and wet and gross!\p"
	.string "{SPEAKER NAME_PLAYER_AQUA COLOR_AQUA}We're in a cave. You're going to have\n"
	.string "to get used to the ground being wet.\p"
	.string "{SPEAKER NAME_PLAYER_MAGMA COLOR_MAGMA}This is ridiculous though!\p"
	.string "There's nothing to stop us from\n"
	.string "sliding until we're past the mud!\p"
	.string "{PLAYER_AQUA}. Do something about this.$"

Player2_Message_Exeggutor::
	msgbox Player2_Text_Exeggutor, MSGBOX_DEFAULT
	callnative IsMultiplayer
	goto_if_eq VAR_RESULT, TRUE, Player2_Multiplayer_TalkFinish
	release
	end

Player2_Text_Exeggutor::
	.string "{SPEAKER NAME_PLAYER_AQUA COLOR_AQUA}Gee, it sure would be nice if there\n"
	.string "WASN'T AN EXEGGUTOR IN MY PATH!\p"
	.string "{SPEAKER NAME_PLAYER_MAGMA COLOR_MAGMA}I believe this is called a skill issue.\p"
	.string "{SPEAKER NAME_PLAYER_AQUA COLOR_AQUA}This is called a problem that\n"
	.string "YOU'RE going to deal with!\p"
	.string "{SPEAKER NAME_PLAYER_MAGMA COLOR_MAGMA}Good luck with that, I can't get past\n"
	.string "this other DISGUSTING MUD PIT with\l"
	.string "these stupid blue crystals in the way!\p"
	.string "{SPEAKER NAME_PLAYER_AQUA COLOR_AQUA}Blue crystals, eh?\n"
	.string "{FONT 5}(Wasn't there a switch…?){FONT_NORMAL}$"

Player2_Message_MagmaWall::
	msgbox Player2_Text_MagmaWall, MSGBOX_DEFAULT
	callnative IsMultiplayer
	goto_if_eq VAR_RESULT, TRUE, Player2_Multiplayer_TalkFinish
	release
	end

Player2_Text_MagmaWall::
	.string "{SPEAKER NAME_PLAYER_MAGMA COLOR_MAGMA}The EXEGGUTOR is out of the way,\n"
	.string "but now I'm the one at a dead end.\p"
	.string "You can use STRENGTH, right {PLAYER_AQUA}?\p"
	.string "{SPEAKER NAME_PLAYER_AQUA COLOR_AQUA}It's one of my many… {FONT 5}hehe… {FONT_NORMAL}STRENGTHS!\p"
	.string "{SPEAKER NAME_PLAYER_MAGMA COLOR_MAGMA}Quit punning around, I asked because\n"
	.string "the wall in my way looks suspiciously\l"
	.string "like the one you removed the last time\l"
	.string "you pushed a boulder onto a switch.\p"
	.string "Go kick rocks, kid. Maybe you'll luck\n"
	.string "your way into clearing a path for me.$"

Player2_Message_Holes::
	msgbox Player2_Text_Holes, MSGBOX_DEFAULT
	callnative IsMultiplayer
	goto_if_eq VAR_RESULT, TRUE, Player2_Multiplayer_TalkFinish
	release
	end

Player2_Text_Holes::
	.string "{SPEAKER NAME_PLAYER_MAGMA COLOR_MAGMA}This… SERGEANT DUGS, you called him?\p"
	.string "{SPEAKER NAME_PLAYER_AQUA COLOR_AQUA}EXCUUUSE ME! His name is AGENT DIGGS\n"
	.string "and you will RESPECT his name!\p"
	.string "{SPEAKER NAME_PLAYER_MAGMA COLOR_MAGMA}Well whatever his name is, he made\n"
	.string "quite the mess of this place.\p"
	.string "{SPEAKER NAME_PLAYER_AQUA COLOR_AQUA}I know right, isn't he just the best?\p"
	.string "{SPEAKER NAME_PLAYER_MAGMA COLOR_MAGMA}I fail to understand how me spraining\n"
	.string "my ankle every time I try to walk here\l"
	.string "is good… Ah yes, the whole “I hate you”\l"
	.string "thing, I understand completely now.\p"
	.string "{SPEAKER NAME_PLAYER_AQUA COLOR_AQUA}You don't get the point at all!\p"
	.string "AGENT DIGGS dug those holes so we\n"
	.string "can reach the ledges that we can't\l"
	.string "get to on foot!\p"
	.string "{SPEAKER NAME_PLAYER_MAGMA COLOR_MAGMA}Hmm… maybe the little guy deserves\n"
	.string "some credit after all.\p"
	.string "{SPEAKER NAME_PLAYER_AQUA COLOR_AQUA}He's the pride and joy of TEAM AQUA!!$"

Player2_Message_PreRoom3::
	msgbox Player2_Text_PreRoom3, MSGBOX_DEFAULT
	callnative IsMultiplayer
	goto_if_eq VAR_RESULT, TRUE, Player2_Multiplayer_TalkFinish
	release
	end

Player2_Text_PreRoom3::
	.string "{SPEAKER NAME_PLAYER_AQUA COLOR_AQUA}Well this has been a day and a half…\p"
	.string "First I get put on this stupid mission,\n"
	.string "then this jerk shows up, and finally I\l"
	.string "lose my brand-old fishing rod!!\p"
	.string "Its not fair!!\p"
	.string "{SPEAKER NAME_PLAYER_MAGMA COLOR_MAGMA}Would you like your day to be worse?\p"
	.string "{SPEAKER NAME_PLAYER_AQUA COLOR_AQUA}Not really…\p"
	.string "{SPEAKER NAME_PLAYER_MAGMA COLOR_MAGMA}Hey, {PLAYER_AQUA}.\p"
	.string "Take a look at how far we've come\n"
	.string "in such a short amount of time.\p"
	.string "We're ahead of everyone else now,\n"
	.string "that's a huge accomplishment.\p"
	.string "From here on though, we're walking\n"
	.string "into uncharted territory.\p"
	.string "You feel that rumbling?\p"
	.string "Whatever is waiting in there won't be\n"
	.string "very happy to see us waltzing in.\p"
	.string "So chin up, we need you to focus on\n"
	.string "what we can accomplish right now.\p"
	.string "{SPEAKER NAME_PLAYER_AQUA COLOR_AQUA}Well look at you worrying about me,\n"
	.string "maybe there is actually something\l"
	.string "soft in that rocky heart of yours.\p"
	.string "{SPEAKER NAME_PLAYER_MAGMA COLOR_MAGMA}It's not nearly that deep.\p"
	.string "If you aren't there, then who will be\n"
	.string "my meatshield if things go wrong?\p"
	.string "{SPEAKER NAME_PLAYER_AQUA COLOR_AQUA}Yep. {PAUSE 40}Figured.$"

Player2_Message_Room3Main::
	msgbox Player2_Text_Room3Main, MSGBOX_DEFAULT
	callnative IsMultiplayer
	goto_if_eq VAR_RESULT, TRUE, Player2_Multiplayer_TalkFinish
	release
	end

Player2_Text_Room3Main::
	.string "{SPEAKER NAME_PLAYER_AQUA COLOR_AQUA}Wow, VOLCANION is SUPER STRONG!!\p"
	.string "{SPEAKER NAME_PLAYER_MAGMA COLOR_MAGMA}It certainly lives up to the title of\n"
	.string "LEGENDARY POKéMON.\p"
	.string "{SPEAKER NAME_PLAYER_AQUA COLOR_AQUA}But how do we catch it?\n"
	.string "We can barely even make a dent in it!!\p"
	.string "{SPEAKER NAME_PLAYER_MAGMA COLOR_MAGMA}If attacking it head on won't work,\n"
	.string "we go around and look for weak points.\p"
	.string "{SPEAKER NAME_PLAYER_AQUA COLOR_AQUA}There are a lot of wild POKéMON around\n"
	.string "here, I wonder if any of them can help?\p"
	.string "{SPEAKER NAME_PLAYER_MAGMA COLOR_MAGMA}Well, why don't we find out?$"

Player2_Text_PreVolcanion::
	.string "{SPEAKER NAME_PLAYER_MAGMA COLOR_MAGMA}It seems like we've found everything\n"
	.string "we can find in this room.\p"
	.string "{SPEAKER NAME_PLAYER_AQUA COLOR_AQUA}All that's left is beating VOLCANION up!\n"
	.string "LET'S DO THIS!!!$"

Player2_Singleplayer_Cancel::
	callnative IsPlayerOne
	call_if_eq VAR_RESULT, TRUE, Player2Magma_Singleplayer_Cancel
	call_if_eq VAR_RESULT, FALSE, Player2Aqua_Singleplayer_Cancel
	waitmessage
	delay 40
	closemessage
	release
	end

Player2Aqua_Singleplayer_Cancel::
	message Player2Aqua_Text_Cancel
	return

Player2Magma_Singleplayer_Cancel::
	message Player2Magma_Text_Cancel
	return

Player2Magma_Message_HiPlayer::
	message Player2Magma_Text_HiPlayer
	return

Player2Aqua_Message_HiPlayer::
	message Player2Aqua_Text_HiPlayer
	return

Player2Magma_Text_HiPlayer::
	.string "{SPEAKER NAME_PLAYER_MAGMA COLOR_MAGMA}You again?\n"
	.string "What did I do to deserve this?$"

Player2Aqua_Text_HiPlayer::
	.string "{SPEAKER NAME_PLAYER_AQUA COLOR_AQUA}What, you need something?$"

Player2Aqua_Text_GiveWhatPokemon::
	.string "{SPEAKER NAME_PLAYER_AQUA COLOR_AQUA}What are you giving me?$"

Player2Magma_Text_GiveWhatPokemon::
	.string "{SPEAKER NAME_PLAYER_MAGMA COLOR_MAGMA}What POKéMON are you offering?$"

Player2Aqua_Text_ReceiveWhatPokemon::
	.string "{SPEAKER NAME_PLAYER_AQUA COLOR_AQUA}Cool! I'll give you…$"

Player2Magma_Text_ReceiveWhatPokemon::
	.string "{SPEAKER NAME_PLAYER_MAGMA COLOR_MAGMA}Alright, I'll trade for…$"

Player2Aqua_Text_GivePokemonForPokemon::
	.string "Trade {STR_VAR_1}\nfor {STR_VAR_2}?$"

Player2Magma_Text_GivePokemonForPokemon::
	.string "Trade {STR_VAR_1}\nfor {STR_VAR_2}?$"

Player2_Text_CantTradeStarterPokemon::
	.string "You can't trade a starter POKéMON.$"

Player2Aqua_Text_TakeGoodCareOfPokemon::
	.string "{SPEAKER NAME_PLAYER_AQUA COLOR_AQUA}Thanks! I'll take care of {STR_VAR_2}!$"

Player2Magma_Text_TakeGoodCareOfPokemon::
	.string "{SPEAKER NAME_PLAYER_MAGMA COLOR_MAGMA}I'll take good care of {STR_VAR_2}.$"

Player2Aqua_Text_Cancel::
	.string "{SPEAKER NAME_PLAYER_AQUA COLOR_AQUA}Okie dokie!$"

Player2Magma_Text_Cancel::
	.string "{SPEAKER NAME_PLAYER_MAGMA COLOR_MAGMA}Alright, let's go.$"

Player2_EventScript_DoLinkMultiWildBoss::
	clearflag FLAG_LINK_MULTI_TRAINER_BATTLE
	setvar VAR_CONTINUE_SCRIPT_AFTER_BATTLE, 1
	goto Player2_EventScript_DoLinkMulti
Player2_EventScript_DoLinkMultiTrainer::
	setflag FLAG_LINK_MULTI_TRAINER_BATTLE
	setvar VAR_CONTINUE_SCRIPT_AFTER_BATTLE, 2
Player2_EventScript_DoLinkMulti::
	closemessage
	delay 10
	message gText_PleaseWaitForBatteLink
	waitmessage
	enqueueplayer2command P2_CMD_CONTROL_FLAG, FLAG_PLAYER_2_READY_TO_BATTLE_TOGETHER, TRUE
	waitflagorbbutton FLAG_PLAYER_2_READY_TO_BATTLE_TOGETHER
	goto_if_unset FLAG_PLAYER_2_READY_TO_BATTLE_TOGETHER, Player2_EventScript_CancelLinkBossBattle
	clearflag FLAG_PLAYER_2_READY_TO_BATTLE_TOGETHER
	setvar VAR_ACTION_ON_FRAME, 2
	setflag FLAG_DONT_FADE_IN_MAP
	callnative UpdatePlayer2Pos
	callnative SavePlayerBag
	callnative SavePlayerParty
	special ColosseumPlayerSpotTriggered
	end

gText_PleaseWaitForBatteLink::
	.string "Please wait for battle linkup.\n"
	.string "… … B Button: Cancel$"

Player2_EventScript_CancelLinkBossBattle::
	enqueueplayer2command P2_CMD_CONTROL_FLAG, FLAG_PLAYER_2_READY_TO_BATTLE_TOGETHER, FALSE
	closemessage
	release
	end

Player2_EventScript_HandlePostWildBattleScript::
	tower_closelink
	callnative LoadPlayerBag
	callnative LoadPlayerParty
	setflag FLAG_DONT_FADE_OUT_MAP
	clearflag FLAG_DONT_FADE_IN_MAP
	setvar VAR_CONTINUE_SCRIPT_AFTER_BATTLE, 0
	goto_if_eq VAR_VOLCANION_CAVE_3F_STATE, 1, Player2_EventScript_3FIntro
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_WON, Player2_EventScript_BattleLost
	goto_if_unset FLAG_DEFEATED_VOLCANION_CAVE_1F_GOLEM, Player2_EventScript_DefeatedGolem
	goto Player2_EventScript_DefeatedVolcanion
	return

Player2_EventScript_HandlePostTrainerBattleScript::
	tower_closelink
	callnative LoadPlayerBag
	callnative LoadPlayerParty
	setflag FLAG_DONT_FADE_OUT_MAP
	clearflag FLAG_DONT_FADE_IN_MAP
	setvar VAR_CONTINUE_SCRIPT_AFTER_BATTLE, 0
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_WON, Player2_EventScript_BattleLost
	goto Player2_EventScript_DefeatedTeamRocket
	return

Player2_EventScript_3FIntro::
	setvar VAR_VOLCANION_CAVE_3F_STATE, 2
	return

Player2_EventScript_BattleLost::
	return

Player2_EventScript_DefeatedGolem::
	setvar VAR_VOLCANION_CAVE_1F_STATE, 3
	return

Player2_EventScript_DefeatedVolcanion::
	callnative IsPlayerOne
	call_if_eq VAR_RESULT, TRUE, Player2_EventScript_SetPlayer1DefeatedVolcanion
	call_if_eq VAR_RESULT, FALSE, Player2_EventScript_SetPlayer2DefeatedVolcanion
	turnobject LOCALID_PLAYER, DIR_NORTH
	setvar VAR_VOLCANION_CAVE_3F_STATE, 4
	return

Player2_EventScript_SetPlayer1DefeatedVolcanion::
	setobjectxy LOCALID_PLAYER, 15, 22
	return

Player2_EventScript_SetPlayer2DefeatedVolcanion::
	setobjectxy LOCALID_PLAYER, 17, 22
	return

Player2_EventScript_DefeatedTeamRocket::
	setvar VAR_VOLCANION_CAVE_3F_STATE, 6
	return

Player2_EventScript_Reconnect::
	closemessage
	delay 10
	setvar VAR_ACTION_ON_FRAME, 0
	setflag FLAG_DO_QUICK_CONNECTION
	call_if_eq VAR_CONTINUE_SCRIPT_AFTER_BATTLE, 1, Player2_EventScript_HandlePostWildBattleScript
	call_if_eq VAR_CONTINUE_SCRIPT_AFTER_BATTLE, 2, Player2_EventScript_HandlePostTrainerBattleScript
	goto EventScript_Player2_TryTradeLinkup

EventScript_Player2_Connect::
	message gText_PleaseWaitForLink
	waitmessage
EventScript_Player2_TryTradeLinkup::
	special TryTradeLinkup
	goto_if_eq VAR_RESULT, LINKUP_SUCCESS, Player2_LinkSuccess
	goto_if_eq VAR_RESULT, LINKUP_SOMEONE_NOT_READY, Player2_AbortLinkTryAgain
	goto_if_eq VAR_RESULT, LINKUP_DIFF_SELECTIONS, Player2_AbortLinkTryAgain
	goto_if_eq VAR_RESULT, LINKUP_WRONG_NUM_PLAYERS, Player2_AbortLinkTryAgain
	goto_if_eq VAR_RESULT, LINKUP_FAILED, Player2_AbortLinkTryAgain
	goto_if_eq VAR_RESULT, LINKUP_CONNECTION_ERROR, Player2_AbortLinkTryAgain
	goto_if_eq VAR_RESULT, LINKUP_PLAYER_NOT_READY, Player2_AbortLinkTryAgain
	goto_if_eq VAR_RESULT, LINKUP_PARTNER_NOT_READY, Player2_AbortLinkTryAgain
	end

Player2_AbortLinkTryAgain::
	clearflag FLAG_DO_QUICK_CONNECTION
	call_if_eq VAR_VOLCANION_CAVE_1F_STATE, 0, Player2_Set1FStateNoIntro
	special CloseLink
	msgbox CableClub_Text_PleaseVisitAgain, MSGBOX_DEFAULT
	release
	end

Player2_LinkSuccess::
	clearflag FLAG_DO_QUICK_CONNECTION
	call_if_eq VAR_VOLCANION_CAVE_1F_STATE, 0, Player2_Set1FStateMultiplayerIntro
	call_if_eq VAR_VOLCANION_CAVE_2F_STATE, 1, Player2_Set2FStateMultiplayerIntro
	callnative StoreLinkPlayerName
	copyvar VAR_CABLE_CLUB_STATE, VAR_0x8004
	callnative SetWarpCurrentPosition
	setflag FlAG_SHOW_PLAYER_2
	special DoCableClubWarp
	end

Player2_Set1FStateNoIntro::
	setvar VAR_VOLCANION_CAVE_1F_STATE, 1
	return

Player2_Set1FStateMultiplayerIntro::
	setvar VAR_VOLCANION_CAVE_1F_STATE, 2
	return

Player2_Set2FStateMultiplayerIntro::
	setvar VAR_VOLCANION_CAVE_2F_STATE, 2
	return

EventScript_Player2_Multiplayer::
	lock
	setvar VAR_P2_INTERACTION_STATE, 0
	setvar VAR_P2_INTERACTION_COUNTDOWN, 0
	enqueueplayer2command P2_CMD_INTERACT
Player2_Multiplayer_WaitResponse::
	delay 1
	addvar VAR_P2_INTERACTION_COUNTDOWN, 1
	goto_if_eq VAR_P2_INTERACTION_COUNTDOWN, 50, Player2_Multiplayer_OtherPlayerBusy
	goto_if_eq VAR_P2_INTERACTION_STATE, 0, Player2_Multiplayer_WaitResponse
	goto_if_eq VAR_P2_INTERACTION_STATE, 5, Player2_Multiplayer_OtherPlayerBusy
	faceplayer
	callnative IsPlayerOne
	call_if_eq VAR_RESULT, TRUE, Player2Magma_Message_HiPlayer
	call_if_eq VAR_RESULT, FALSE, Player2Aqua_Message_HiPlayer
	waitmessage
	goto_if_eq VAR_VOLCANION_CAVE_2F_STATE, 0, Player2_Multiplayer_MultiChoiceNoTrade
	multichoicedefault 21, 6, MULTI_PLAYER_2_TRADE, 0, FALSE
	switch VAR_RESULT
	case 0, Player2_Multiplayer_Talk
	case 1, Player2_Multiplayer_Trade
	case 2, Player2_Multiplayer_Cancel
	case MULTI_B_PRESSED, Player2_Multiplayer_Cancel
	release
	end

Player2_Multiplayer_OtherPlayerBusy::
	setvar VAR_P2_INTERACTION_STATE, 0
	message Player2_Text_OtherPlayerBusy
	waitmessage
	delay 20
	closemessage
	release
	end

Player2_Multiplayer_MultiChoiceNoTrade::
	multichoicedefault 21, 8, MULTI_PLAYER_2, 0, FALSE
	switch VAR_RESULT
	case 0, Player2_Multiplayer_Talk
	case 1, Player2_Multiplayer_Cancel
	case MULTI_B_PRESSED, Player2_Multiplayer_Cancel
	release
	end

Player2_Multiplayer_Talk::
	enqueueplayer2varcommand P2_CMD_SET_VAR, VAR_P2_INTERACTION_STATE, 2
	callnative IsPlayerOne
	call_if_eq VAR_RESULT, TRUE, Player2_Multiplayer_SetP1ControlsText
	call_if_eq VAR_RESULT, FALSE, Player2_Multiplayer_SetP2ControlsText
	goto Player2_Singleplayer_Talk
	end

Player2_Multiplayer_SetP1ControlsText::
	setvar VAR_ONE_PLAYER_CONTROLS_TEXT, 1
	return

Player2_Multiplayer_SetP2ControlsText::
	setvar VAR_ONE_PLAYER_CONTROLS_TEXT, 2
	return

Player2_Multiplayer_Trade::
	enqueueplayer2varcommand P2_CMD_SET_VAR, VAR_P2_INTERACTION_STATE, 3
	closemessage
	delay 10
	setvar VAR_0x8005, 0
	setvar VAR_ACTION_ON_FRAME, 2
	setflag FLAG_DONT_FADE_IN_MAP
	special PlayerEnteredTradeSeat
	end

Player2_Multiplayer_Cancel::
	enqueueplayer2varcommand P2_CMD_SET_VAR, VAR_P2_INTERACTION_STATE, 4
	callnative IsPlayerOne
	call_if_eq VAR_RESULT, TRUE, Player2Magma_Singleplayer_Cancel
	call_if_eq VAR_RESULT, FALSE, Player2Aqua_Singleplayer_Cancel
	waitmessage
	delay 40
	closemessage
	release
	end

Player2_Text_OtherPlayerBusy::
	.string "The other player is busy…$"

EventScript_Player2_GotInteractedWith::
	lock
	applymovement LOCALID_PLAYER, Common_Movement_FacePlayer2
	callnative IsPlayerOne
	call_if_eq VAR_RESULT, TRUE, Player2Aqua_Message_HiPlayer
	call_if_eq VAR_RESULT, FALSE, Player2Magma_Message_HiPlayer
	waitmessage
Player2_Multiplayer_WaitOtherPlayerDecision::
	delay 1
	goto_if_eq VAR_P2_INTERACTION_STATE, 2, Player2_Multiplayer_Interacted_Talk
	goto_if_eq VAR_P2_INTERACTION_STATE, 3, Player2_Multiplayer_Trade
	goto_if_eq VAR_P2_INTERACTION_STATE, 4, Player2_Multiplayer_CancelInverted
	goto Player2_Multiplayer_WaitOtherPlayerDecision
	end

Player2_Multiplayer_Interacted_Talk::
	callnative IsPlayerOne
	call_if_eq VAR_RESULT, TRUE, Player2_Multiplayer_SetP2ControlsText
	call_if_eq VAR_RESULT, FALSE, Player2_Multiplayer_SetP1ControlsText
	goto Player2_Singleplayer_Talk
	end

Player2_Multiplayer_CancelInverted::
	setvar VAR_P2_INTERACTION_STATE, 0
	callnative IsPlayerOne
	call_if_eq VAR_RESULT, TRUE, Player2Aqua_Singleplayer_Cancel
	call_if_eq VAR_RESULT, FALSE, Player2Magma_Singleplayer_Cancel
	waitmessage
	delay 40
	closemessage
	release
	end

Player2_Text_WaitingForOtherPlayerChoice::
	.string "Waiting for the other player to make\n"
	.string "a choice…$"

Player2_Multiplayer_TalkFinish::
	closemessage
	setvar VAR_P2_INTERACTION_STATE, 0
	setvar VAR_ONE_PLAYER_CONTROLS_TEXT, 0
	delay 10
	enqueueplayer2varcommand P2_CMD_SET_VAR, VAR_ONE_PLAYER_CONTROLS_TEXT, 0
	release
	end

Player2_Text_WaitingForOtherPlayerToFinish::
	.string "Waiting for the other player\n"
	.string "to finish the cutscene…$"

EventScript_Player2_ReadyToBattle::
	lock
	message Player2_Text_ReadyToBattle
	waitmessage
	yesnobox 20, 8, 1
	goto_if_eq VAR_RESULT, YES, EventScript_Player2_CancelBattleAndSwitch
	release
	end

EventScript_Player2_CancelBattleAndSwitch::
	clearflag FLAG_PLAYER_2_READY_TO_BATTLE_TOGETHER
	callnative SwitchCharacters
	waitstate
	release
	end

Player2_Text_ReadyToBattle::
	.string "{RIVAL} is ready to battle!\p"
	.string "Do you want to cancel the battle\n"
	.string "and switch anyways?$"

EventScript_Player2_TrySaveAndDisconnect::
	msgbox Player2_Text_AskSave, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, Player2_EventScript_StartSaveAndDisconnect
	erasebox 0, 0, 29, 19
	releaseall
	end

Player2_EventScript_StartSaveAndDisconnect::
	message Player2_Text_WaitingForOtherPlayerSave
	waitmessage
	enqueueplayer2command P2_CMD_CONTROL_FLAG, FLAG_PLAYER_2_IS_SAVING, TRUE
	waitflagorbbutton FLAG_PLAYER_2_IS_SAVING
	goto_if_unset FLAG_PLAYER_2_IS_SAVING, Player2_EventScript_CancelSaveAndDisconnect
	clearflag FLAG_PLAYER_2_IS_SAVING
	clearflag FlAG_SHOW_PLAYER_2
	setvar VAR_ACTION_ON_FRAME, 1
	callnative SetWarpCurrentPosition
	setflag FLAG_DONT_FADE_IN_MAP
	special ReturnFromLinkRoom
	end

Player2_EventScript_CancelSaveAndDisconnect::
	enqueueplayer2command P2_CMD_CONTROL_FLAG, FLAG_PLAYER_2_IS_SAVING, FALSE
	release
	end

Player2_Text_AskSave::
	.string "Would you like to save the game?$"

Player2_Text_WaitingForOtherPlayerSave::
	.string "Waiting for the other player to save…\n"
	.string "… … B Button: Cancel.$"

Player2_EventScript_Save::
	setvar VAR_ACTION_ON_FRAME, 0
	forcesave
	setflag FLAG_DONT_FADE_OUT_MAP
	goto Player2_EventScript_Reconnect
	end

EventScript_Player2_PleaseDontLeave::
	message Player2_Text_PleaseDontLeave
	waitmessage
	closemessage
	end

Player2_Text_PleaseDontLeave::
	.string "You can't leave while connected.{PAUSE 40}$"

EventScript_Player2_TryResetMap::
	message Player2_Text_AskResetMap
	waitmessage
	yesnobox 20, 8, 1
	goto_if_eq VAR_RESULT, YES, Player2_EventScript_ResetMap
	release
	end

Player2_EventScript_ResetMap::
	enqueueplayer2command P2_CMD_CONTROL_FLAG, FLAG_RESET_ROOM, TRUE
	setflag FLAG_RESET_ROOM
	goto EventScript_Player2_Warp
	waitstate
	end

Player2_Text_AskResetMap::
	.string "Do you want to reset the room?$"

EventScript_Player2_EndOfDemo::
	message Player2_Text_EndOfDemo
	waitmessage
	goto EventScript_Player2_EndOfDemo
	end

Player2_Text_EndOfDemo::
	.string "You have made it to the end of the\n"
	.string "multiplayer demo!\p"
	.string "You are now stuck in an infinite loop.\p"
	.string "The full game will be playable in\n"
	.string "multiplayer mode…{PAUSE 20} someday.\p"
	.string "Probably in a couple weeks to a month.\p"
	.string "Until then, feel free to tell me about\n"
	.string "everything that broke in this demo\l"
	.string "so I can fix it!\p"
	.string "Thanks for playing!\p$"

EventScript_Player2_Warp::
	message gText_PleaseWaitNoCancel
	waitmessage
	enqueueplayer2varcommand P2_CMD_SET_VAR, VAR_P2_INTERACTION_STATE, 10
Player2_EventScript_WaitForWarp::
	delay 1
	goto_if_ne VAR_P2_INTERACTION_STATE, 10, Player2_EventScript_WaitForWarp
	setvar VAR_P2_INTERACTION_STATE, 0
	setflag FlAG_SHOW_PLAYER_2
	@ Warp to current position
	goto_if_set FLAG_RESET_ROOM, Player2_EventScript_WarpResetRoom
	setflag FLAG_RESET_ROOM @ Still set the flag for resetting temp variables upon warping
	@ Warp to 2F
	goto_if_eq VAR_VOLCANION_CAVE_2F_STATE, 0, Player2_EventScript_Warp2F
	@ Warp to 3F
	setvar VAR_TEMP_F, 0
	setvar VAR_ACTION_ON_FRAME, 2
	setvar VAR_VOLCANION_CAVE_3F_STATE, 1
	setflag FLAG_DONT_FADE_IN_MAP
	setwarp MAP_VOLCANION_CAVE_3F, 16, 35
	special CloseLinkAndWarp
	end

Player2_EventScript_WarpResetRoom::
	goto_if_ne VAR_VOLCANION_CAVE_3F_STATE, 0, Player2_EventScript_WarpReset3F
	setvar VAR_ACTION_ON_FRAME, 2
	setflag FLAG_DONT_FADE_IN_MAP
	callnative UpdatePlayer2Pos
	callnative SetWarpCurrentPosition
	special ReturnFromLinkRoom
	end

Player2_EventScript_WarpReset3F::
	setvar VAR_ACTION_ON_FRAME, 2
	setflag FLAG_DONT_FADE_IN_MAP
	callnative IsPlayerOne
	call_if_eq VAR_RESULT, TRUE, Player2_EventScript_SetWarpReset3FP1
	call_if_eq VAR_RESULT, FALSE, Player2_EventScript_SetWarpReset3FP2
	special CloseLinkAndWarp
	end

Player2_EventScript_SetWarpReset3FP1::
	setwarp MAP_VOLCANION_CAVE_3F, 15, 32
	return

Player2_EventScript_SetWarpReset3FP2::
	setwarp MAP_VOLCANION_CAVE_3F, 17, 32
	return

Player2_EventScript_Warp2F::
	setvar VAR_ACTION_ON_FRAME, 2
	setvar VAR_VOLCANION_CAVE_2F_STATE, 2
	setflag FLAG_DONT_FADE_IN_MAP
	setwarp MAP_VOLCANION_CAVE_2F, 22, 77
	special CloseLinkAndWarp
	end

EventScript_Player2_Resync::
	lock
	fadescreen FADE_TO_BLACK
	setflag FLAG_WAIT_FOR_UPDATE_POSITION
	enqueueplayer2command P2_CMD_REQUEST_POSITION
EventScript_Player2_WaitResync::
	delay 1
	goto_if_set FLAG_WAIT_FOR_UPDATE_POSITION, EventScript_Player2_WaitResync
	fadescreen FADE_FROM_BLACK
	release
	end
