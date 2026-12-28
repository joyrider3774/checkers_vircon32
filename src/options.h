#ifndef OPTIONS_H
#define OPTIONS_H

#include "input.h"
#include "commonvars.h"
#include "gfx.h"
#include "sound.h"
#include "settings.h"
#include "board.h"

// ===========================================================================
// The options, the Playdate version's COptionMenu: the jump heuristic, the difficulty, music and sound,
// which board a game is drawn with and the rules (the variant, also picked after Play). Left and right
// (or A) change the one picked, and every change is saved
// ===========================================================================

int optionSelection = 1;

//the rules option's pictures, a variant each (and the one when it is not picked after it)
int[VARIANTS] variantOptions = { IMG_RULESENGLISH1, IMG_RULESRUSSIAN1, IMG_RULESBRAZILIAN1, IMG_RULESPOOL1, IMG_RULESSPANISH1, IMG_RULESCZECH1, IMG_RULESTHAI1, IMG_RULESGERMAN1 };

void ChangeOption(int delta)
{
	if (optionSelection == 1)
		JumpHeuristicEnabled = !JumpHeuristicEnabled;
	else if (optionSelection == 2)
	{
		Difficulty += delta;
		if (Difficulty > VeryHard)
			Difficulty = VeryEasy;
		if (Difficulty < VeryEasy)
			Difficulty = VeryHard;
	}
	else if (optionSelection == 3)
	{
		MusicEnabled = !MusicEnabled;
		if (MusicEnabled)
			StartMusic();
		else
			StopMusic();
	}
	else if (optionSelection == 4)
	{
		SoundEnabled = !SoundEnabled;
		if (!SoundEnabled)
			StopSounds();
	}
	else if (optionSelection == 5)
	{
		if (BoardStyle == BOARD_CLASSIC)
			BoardStyle = BOARD_3D;
		else
			BoardStyle = BOARD_CLASSIC;
	}
	else if (optionSelection == 6)
		Variant = (Variant + VARIANTS + delta) % VARIANTS;
	else
		Giveaway = !Giveaway;
	PlaySound(SND_SELECT);
	SaveSettings();
}

//one of the options' two pictures: the first when it is picked
void DrawOption(int img, int selection, int y)
{
	if (optionSelection == selection)
		DrawImage(img, 40, y);
	else
		DrawImage(img + 1, 40, y);
}

void Options()
{
	if (GameState == GSOptionsInit)
	{
		optionSelection = 1;
		GameState = GSOptions;
	}
	if (gamepad_up() == 1)
	{
		optionSelection--;
		if (optionSelection == 0)
			optionSelection = 7;
		PlaySound(SND_MENU);
	}
	if (gamepad_down() == 1)
	{
		optionSelection++;
		if (optionSelection == 8)
			optionSelection = 1;
		PlaySound(SND_MENU);
	}
	if (gamepad_left() == 1)
		ChangeOption(-1);
	if ((gamepad_right() == 1) || (gamepad_button_a() == 1))
		ChangeOption(1);
	if ((gamepad_button_b() == 1) || (gamepad_button_start() == 1))
	{
		PlaySound(SND_SELECT);
		GameState = GSTitleScreenInit;
	}

	//the title's wood without "Created by Willems Soft": seven options where the Playdate version has four
	DrawImage(IMG_RULESBACKGROUND, -40, 0);
	int starty = 36;
	int yspacing = 25;
	if (JumpHeuristicEnabled)
		DrawOption(IMG_JUMPENABLED1, 1, starty);
	else
		DrawOption(IMG_JUMPDISABLED1, 1, starty);
	int diff = IMG_VERYEASY1;
	if (Difficulty == Easy)
		diff = IMG_EASY1;
	else if (Difficulty == Hard)
		diff = IMG_HARD1;
	else if (Difficulty == VeryHard)
		diff = IMG_VERYHARD1;
	DrawOption(diff, 2, starty + yspacing + 4);
	if (MusicEnabled)
		DrawOption(IMG_MUSICENABLED1, 3, starty + 2 * yspacing);
	else
		DrawOption(IMG_MUSICDISABLED1, 3, starty + 2 * yspacing);
	if (SoundEnabled)
		DrawOption(IMG_SOUNDENABLED1, 4, starty + 3 * yspacing);
	else
		DrawOption(IMG_SOUNDDISABLED1, 4, starty + 3 * yspacing);
	if (BoardStyle == BOARD_3D)
		DrawOption(IMG_BOARD3D1, 5, starty + 4 * yspacing);
	else
		DrawOption(IMG_BOARDCLASSIC1, 5, starty + 4 * yspacing);
	DrawOption(variantOptions[Variant], 6, starty + 5 * yspacing);
	if (Giveaway)
		DrawOption(IMG_GIVEAWAYON1, 7, starty + 6 * yspacing);
	else
		DrawOption(IMG_GIVEAWAYOFF1, 7, starty + 6 * yspacing);
}

#endif
