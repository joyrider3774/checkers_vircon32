// ===========================================================================
// Checkers for Vircon32, ported from the Playdate (and GP2X) version by Willems Davy
// ===========================================================================

#include "video.h"
#include "time.h"
#include "string.h"
#include "misc.h"
#include "commonvars.h"
#include "gfx.h"
#include "sound.h"
#include "settings.h"
#include "board.h"
#include "ai.h"
#include "titlescreen.h"
#include "options.h"
#include "credits.h"
#include "variant.h"
#include "rules.h"
#include "game.h"

void main()
{
	memset(&GameSignature, 0, sizeof(game_signature));
	strcpy(GameSignature, "CHECKERS_V1");
	select_gamepad(0);
	SetupImages();
	setupFontRoboto_Regular_20();
	InitSound();
	LoadSettings();
	//a different game every time: the computer picks between equally good turns at random
	srand(get_time());
	StartMusic();
	while (true)
	{
		if ((GameState == GSGameInit) || (GameState == GSGame))
			Game();
		else if ((GameState == GSOptionsInit) || (GameState == GSOptions))
			Options();
		else if ((GameState == GSCreditsInit) || (GameState == GSCredits))
			Credits();
		else if ((GameState == GSRulesInit) || (GameState == GSRules))
			Rules();
		else if ((GameState == GSVariantInit) || (GameState == GSVariant))
			VariantSelect();
		else
			TitleScreen();
		//Carra's board fills the whole screen
		if (!(((GameState == GSGameInit) || (GameState == GSGame)) && (BoardStyle == BOARD_3D)))
			DrawSideBars();
		end_frame();
	}
}
