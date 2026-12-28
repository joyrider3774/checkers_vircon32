#ifndef COMMONVARS_H
#define COMMONVARS_H

#include "memcard.h"

// ===========================================================================
// What the whole game shares. The Playdate version's screens are 320x240: everything is drawn 1.5 times
// as big (the pictures were scaled that much by tools/make_assets.py), which fills the 360 pixel high
// screen, and 80 pixel bars fill the sides
// ===========================================================================

#define WINDOW_WIDTH 320
#define WINDOW_HEIGHT 240
#define SCREEN_X 80

//a point of the Playdate version's screen on the Vircon32 one
#define SX(x) (SCREEN_X + ((x) * 3) / 2)
#define SY(y) (((y) * 3) / 2)

//the difficulties, as the Playdate version numbers them
#define VeryEasy 1
#define Easy 2
#define Hard 3
#define VeryHard 4

//the game states, and the same + GSInitDiff for the first frame of one
#define GSGame 1
#define GSTitleScreen 2
#define GSOptions 3
#define GSCredits 4
#define GSRules 5
#define GSVariant 6

#define GSInitDiff 50

#define GSGameInit (GSGame + GSInitDiff)
#define GSTitleScreenInit (GSTitleScreen + GSInitDiff)
#define GSOptionsInit (GSOptions + GSInitDiff)
#define GSCreditsInit (GSCredits + GSInitDiff)
#define GSRulesInit (GSRules + GSInitDiff)
#define GSVariantInit (GSVariant + GSInitDiff)

#define TileWidth 30
#define TileHeight 30

int GameState = GSTitleScreenInit;
int Difficulty = Hard;
bool JumpHeuristicEnabled = false;
bool SoundEnabled = true;
bool MusicEnabled = true;
//the board drawn in a game: Carra's perspective one (the default), or the Playdate version's
#define BOARD_CLASSIC 0
#define BOARD_3D 1
int BoardStyle = BOARD_3D;
//the rules played (a VARIANT_ of board.h), picked after Play
int Variant = 0;
//giveaway on or off (ruleGiveaway of board.h while playing)
bool Giveaway = false;

game_signature GameSignature;

#endif
