#ifndef CREDITS_H
#define CREDITS_H

#include "input.h"
#include "commonvars.h"
#include "gfx.h"
#include "sound.h"

// ===========================================================================
// The credits: one picture, a button back to the title screen
// ===========================================================================

void Credits()
{
	if (GameState == GSCreditsInit)
		GameState = GSCredits;
	if ((gamepad_button_a() == 1) || (gamepad_button_b() == 1) || (gamepad_button_start() == 1))
	{
		PlaySound(SND_SELECT);
		GameState = GSTitleScreenInit;
	}
	DrawImage(IMG_CREDITS, -40, 0);
}

#endif
