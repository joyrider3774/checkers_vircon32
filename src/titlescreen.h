#ifndef TITLESCREEN_H
#define TITLESCREEN_H

#include "input.h"
#include "commonvars.h"
#include "gfx.h"
#include "sound.h"

// ===========================================================================
// The title screen and its menu, the Playdate version's CMainMenu: Play, Options, Rules and Credits
// ===========================================================================

int menuSelection = 1;

//the menu's entries, each a picture when picked and one when not
int[4] menuImages = { IMG_MENUPLAY1, IMG_MENUOPTIONS1, IMG_MENURULES1, IMG_MENUCREDITS1 };

void TitleScreen()
{
	if (GameState == GSTitleScreenInit)
		GameState = GSTitleScreen;

	if (gamepad_up() == 1)
	{
		menuSelection--;
		if (menuSelection == 0)
			menuSelection = 4;
		PlaySound(SND_MENU);
	}
	if (gamepad_down() == 1)
	{
		menuSelection++;
		if (menuSelection == 5)
			menuSelection = 1;
		PlaySound(SND_MENU);
	}
	if ((gamepad_button_a() == 1) || (gamepad_button_start() == 1))
	{
		PlaySound(SND_SELECT);
		if (menuSelection == 1)
			GameState = GSVariantInit;
		else if (menuSelection == 2)
			GameState = GSOptionsInit;
		else if (menuSelection == 3)
			GameState = GSRulesInit;
		else
			GameState = GSCreditsInit;
	}

	//the title screen is 400 wide, as the Playdate's screen
	DrawImage(IMG_TITLESCREEN, -40, 0);
	for (int i = 0; i < 4; i++)
	{
		int img = menuImages[i];
		if (menuSelection != i + 1)
			img++;
		DrawImageScreen(img, SX(160) - ImageWidth(img) / 2, SY(77 + i * 32) - ImageHeight(img) / 2);
	}
}

#endif
