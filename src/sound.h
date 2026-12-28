#ifndef SOUND_H
#define SOUND_H

#include "audio.h"
#include "commonvars.h"

// ===========================================================================
// The Playdate version's sounds and music. The numbers are the order of the sounds in Checkers.xml; the
// music plays on channel 0, the sounds on the others
// ===========================================================================

#define SND_START 0
#define SND_SELECT 1
#define SND_TAKEMOVE 2
#define SND_WRONG 3
#define SND_WINNER 4
#define SND_LOSER 5
#define SND_MENU 6
#define SND_MOVE 7
#define SND_DRAW 8
#define MUS_CHECKERS 9

bool musicPlaying = false;

void InitSound()
{
	for (int i = 1; i < sound_channels; i++)
	{
		select_channel(i);
		set_channel_volume(1.0);
	}
	select_channel(0);
	set_channel_volume(0.7);
}

void PlaySound(int id)
{
	if (!SoundEnabled)
		return;
	select_sound(id);
	set_sound_loop(false);
	play_sound(id);
}

void StartMusic()
{
	if (!MusicEnabled || musicPlaying)
		return;
	select_sound(MUS_CHECKERS);
	set_sound_loop(true);
	play_sound_in_channel(MUS_CHECKERS, 0);
	musicPlaying = true;
}

void StopMusic()
{
	stop_channel(0);
	musicPlaying = false;
}

void StopSounds()
{
	for (int i = 1; i < sound_channels; i++)
		stop_channel(i);
}

#endif
