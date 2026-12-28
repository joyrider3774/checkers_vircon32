#ifndef SETTINGS_H
#define SETTINGS_H

#include "memcard.h"
#include "commonvars.h"
#include "board.h"

// ===========================================================================
// The options, on the memory card when there is one: the Playdate version's settings.dat and the board
// ===========================================================================

int[7] settingsData;

void LoadSettings()
{
	Difficulty = Hard;
	JumpHeuristicEnabled = false;
	SoundEnabled = true;
	MusicEnabled = true;
	BoardStyle = BOARD_3D;
	Variant = 0;
	Giveaway = false;
	if (!card_is_connected())
		return;
	if (!card_signature_matches(&GameSignature))
		return;
	card_read_data(&settingsData, sizeof(game_signature), sizeof(settingsData));
	if ((settingsData[0] >= VeryEasy) && (settingsData[0] <= VeryHard))
		Difficulty = settingsData[0];
	JumpHeuristicEnabled = settingsData[1] != 0;
	MusicEnabled = settingsData[2] != 0;
	SoundEnabled = settingsData[3] != 0;
	//the board is saved + 1, so a save without it (0) gets the default, the 3D board
	BoardStyle = BOARD_3D;
	if (settingsData[4] == BOARD_CLASSIC + 1)
		BoardStyle = BOARD_CLASSIC;
	//the variant too, so a save without it gets English draughts
	Variant = 0;
	if ((settingsData[5] >= 1) && (settingsData[5] <= VARIANTS))
		Variant = settingsData[5] - 1;
	Giveaway = settingsData[6] == 2;
}

void SaveSettings()
{
	if (!card_is_connected())
		return;
	if (!card_is_empty() && !card_signature_matches(&GameSignature))
		return;
	settingsData[0] = Difficulty;
	settingsData[1] = JumpHeuristicEnabled;
	settingsData[2] = MusicEnabled;
	settingsData[3] = SoundEnabled;
	settingsData[4] = BoardStyle + 1;
	settingsData[5] = Variant + 1;
	settingsData[6] = Giveaway + 1;
	card_write_signature(&GameSignature);
	card_write_data(&settingsData, sizeof(game_signature), sizeof(settingsData));
}

#endif
