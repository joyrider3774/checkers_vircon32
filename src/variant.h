#ifndef VARIANT_H
#define VARIANT_H

#include "input.h"
#include "string.h"
#include "commonvars.h"
#include "gfx.h"
#include "sound.h"
#include "settings.h"
#include "board.h"
#include "libs/TextFonts/textfont.h"
#include "fonts/Roboto_Regular_20.h"

// ===========================================================================
// Picking the variant, after Play: the variant's name, left and right go through them, its rules below,
// up and down turn giveaway (whoever loses all their pieces wins) on and off; A plays it, B goes back to
// the title screen. The variant picked is saved. The texts of the rules
// screen's first two pages are the variant's too
// ===========================================================================

int[VARIANTS] variantNames = { IMG_VARIANTENGLISH, IMG_VARIANTRUSSIAN, IMG_VARIANTBRAZILIAN, IMG_VARIANTPOOL, IMG_VARIANTSPANISH, IMG_VARIANTCZECH, IMG_VARIANTTHAI, IMG_VARIANTGERMAN };

//the names of the variants, for the rules screen
int*[VARIANTS] variantTitles = { "English draughts / American checkers (up / down)", "Russian draughts (up / down)", "Brazilian draughts (up / down)", "Pool checkers (up / down)", "Spanish draughts (up / down)", "Czech draughts (up / down)", "Thai draughts (up / down)", "German draughts (up / down)" };

int*[VARIANTS] variantSummaries = {
	"English draughts, or American checkers. Men move and take forward only, kings move one square. You must take, and may choose which take to make. A man reaching the far row is crowned, and that ends his move.",
	"Men take forward and backward and kings fly: they move and take along a whole diagonal. You must take, and may choose which take to make. A man crowned while taking goes on taking as a king.",
	"The international rules on an 8x8 board. Men take forward and backward and kings fly. You must make the take that takes the most pieces. A man is crowned only if his move ends on the far row.",
	"As played in the southern United States. Men take forward and backward and kings fly. You must take, and may choose which take to make. A man is crowned only if his move ends on the far row.",
	"As played in Spain and Portugal. Men take forward only and kings fly. You must make the take that takes the most pieces, and of those the one taking the most kings.",
	"As played in the Czech Republic and Slovakia. Men take forward only and kings fly. You must take; when a king can take, a king has to, else you may choose which take to make.",
	"As played in Thailand. Each side starts with 8 men on 2 rows. Men take forward only and kings fly, but a king taking lands right behind the piece. You must take, and may choose which take to make.",
	"German draughts (Dame). Men move and take forward only and kings fly, but a king taking lands right behind the piece. You must take, and may choose which take to make." };

int*[VARIANTS] variantMoving = {
	"You play cream (blue on the classic board) at the bottom and move first. A man moves one square diagonally forward. A man reaching the far row is crowned a king, and that ends his move. A king moves one square diagonally any way: it does not fly.",
	"You play cream (blue on the classic board) at the bottom and move first. A man moves one square diagonally forward. A king flies: it moves over any number of empty squares along a diagonal. A man reaching the far row is crowned at once.",
	"The international rules on an 8x8 board. You play cream (blue on the classic board) at the bottom and move first. A man moves one square diagonally forward. A king flies along the diagonals. A man is crowned only if his move ends on the far row.",
	"You play cream (blue on the classic board) at the bottom and move first. A man moves one square diagonally forward. A king flies along the diagonals. A man is crowned only if his move ends on the far row.",
	"You play cream (blue on the classic board) at the bottom and move first. A man moves one square diagonally forward. A king flies along the diagonals. A man reaching the far row is crowned, and that ends his move.",
	"You play cream (blue on the classic board) at the bottom and move first. A man moves one square diagonally forward. A king flies along the diagonals. A man reaching the far row is crowned, and that ends his move.",
	"Each side has 8 men on 2 rows. You play cream (blue on the classic board) at the bottom and move first. A man moves one square diagonally forward. A king flies along the diagonals. A man reaching the far row is crowned, and that ends his move.",
	"You play cream (blue on the classic board) at the bottom and move first. A man moves one square diagonally forward. A king flies along the diagonals. A man reaching the far row is crowned, and that ends his move." };

int*[VARIANTS] variantTaking = {
	"Jump over a piece onto the empty square behind it to take it. You must take whenever you can, and may choose which take to make. After a take the same piece goes on taking while it can. Only a king takes backwards.",
	"Men take forward and backward. A king takes from afar and lands behind the piece, where it can take again if it can. You must take, and may choose which. A man crowned while taking goes on as a king. Taken pieces go when the move ends.",
	"Men take forward and backward. A king takes from afar and lands behind the piece, where it can take again if it can. You must make the take that takes the most pieces. Taken pieces go when the move ends and can not be jumped twice.",
	"Men take forward and backward. A king takes from afar and lands behind the piece, where it can take again if it can. You must take, and may choose which take to make. Taken pieces go when the move ends and can not be jumped twice.",
	"Men take forward only. A king takes from afar and lands behind the piece, where it can take again if it can. You must make the take that takes the most pieces, and of those the one taking the most kings. Taken pieces go when the move ends.",
	"Men take forward only. A king takes from afar and lands behind the piece, where it can take again if it can. You must take: when a king can take, a king has to, else you may choose. Taken pieces go when the move ends.",
	"Men take forward only. A king takes from afar but lands right behind the piece, and goes on taking from there. You must take, and may choose which take to make. Taken pieces go at once, so a king may cross their squares again.",
	"Men take forward only. A king takes from afar but lands right behind the piece, and goes on taking from there. You must take, and may choose which take to make. Taken pieces go when the move ends and can not be jumped twice." };

//Breaks a text into lines of at most width pixels of a font, at the spaces, into out
void WrapText(textfont* font, int* text, int* out, int width)
{
	int n = 0;
	int lineStart = 0;
	int lastSpace = -1;
	int w = 0;
	for (int i = 0; text[i] != 0; i++)
	{
		int c = text[i];
		out[n] = c;
		if (c == ' ')
			lastSpace = n;
		w += textfont_get_character_width(font, c) + font->character_separation;
		if ((w > width) && (lastSpace > lineStart))
		{
			out[lastSpace] = '\n';
			lineStart = lastSpace + 1;
			lastSpace = -1;
			w = 0;
			for (int j = lineStart; j <= n; j++)
				w += textfont_get_character_width(font, out[j]) + font->character_separation;
		}
		n++;
	}
	out[n] = 0;
}

int variantX = 0;
int[600] variantWrapped;

void GoToVariant(int v, int from)
{
	Variant = v;
	variantX = from;
	WrapText(&FontRoboto_Regular_20, variantSummaries[Variant], variantWrapped, 432);
}

void VariantSelect()
{
	if (GameState == GSVariantInit)
	{
		GoToVariant(Variant, 0);
		GameState = GSVariant;
	}
	if (gamepad_right() == 1)
	{
		GoToVariant((Variant + 1) % VARIANTS, 480);
		PlaySound(SND_MENU);
	}
	else if (gamepad_left() == 1)
	{
		GoToVariant((Variant + VARIANTS - 1) % VARIANTS, -480);
		PlaySound(SND_MENU);
	}
	else if ((gamepad_up() == 1) || (gamepad_down() == 1))
	{
		//up and down: giveaway on or off
		Giveaway = !Giveaway;
		PlaySound(SND_SELECT);
	}
	else if ((gamepad_button_a() == 1) || (gamepad_button_start() == 1))
	{
		PlaySound(SND_SELECT);
		SaveSettings();
		GameState = GSGameInit;
	}
	else if (gamepad_button_b() == 1)
	{
		PlaySound(SND_SELECT);
		SaveSettings();
		GameState = GSTitleScreenInit;
	}
	//the variant slides into its place, a quarter of the way a frame
	if (variantX != 0)
	{
		int step = variantX / 4;
		if (step == 0)
		{
			if (variantX > 0)
				step = 1;
			else
				step = -1;
		}
		variantX -= step;
	}

	DrawImage(IMG_RULESBACKGROUND, -40, 0);
	int x = variantX;
	int name = variantNames[Variant];
	DrawImageScreen(name, 320 + x - ImageWidth(name) / 2, 62);
	DrawImageScreen(IMG_RULESLEFT, 96, 68);
	DrawImageScreen(IMG_RULESRIGHT, 544 - ImageWidth(IMG_RULESRIGHT), 68);
	set_multiply_color(make_color_rgba(40, 20, 5, 170));
	draw_filled_rectangle(94, 150, 545, 356);
	set_drawing_scale(1.0, 1.0);
	set_multiply_color(color_white);
	textfont_print_from_left(&FontRoboto_Regular_20, 104 + x, 158, variantWrapped);
	set_multiply_color(make_color_rgb(231, 165, 28));
	if (Giveaway)
		textfont_print_centered(&FontRoboto_Regular_20, 320, 292, "Giveaway: on, lose all pieces to win (up / down)");
	else
		textfont_print_centered(&FontRoboto_Regular_20, 320, 292, "Giveaway: off (up / down)");
	textfont_print_centered(&FontRoboto_Regular_20, 320, 322, "Left / Right: variant     A: play     B: back");
	set_multiply_color(color_white);
}

#endif
