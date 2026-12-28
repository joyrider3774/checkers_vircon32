#ifndef RULES_H
#define RULES_H

#include "input.h"
#include "string.h"
#include "commonvars.h"
#include "gfx.h"
#include "sound.h"
#include "libs/TextFonts/textfont.h"
#include "fonts/Roboto_Regular_20.h"
#include "variant.h"

// ===========================================================================
// The rules, as the Mote version has them: four pages (moving, taking, winning and the buttons), left
// and right go from one to the next, sliding in, and A or B goes back to the title screen. Each page
// shows two of the pieces it is about, as the board chosen in the options draws them. Moving and taking
// are the rules of the variant chosen, whose name is shown; up and down go through the variants
// ===========================================================================

#define RULE_PAGES 4

int[RULE_PAGES] ruleHeadings = { IMG_RULESMOVING, IMG_RULESTAKING, IMG_RULESWINNING, IMG_RULESBUTTONS };
//the pages after the first two (moving and taking, which are the variant's)
int* ruleWinning = "Take all the other side's pieces, or leave it no move to make, to win. With one piece each left and neither able to take, the game is a draw, as it is after a long while without a take or a man moved.";
int* ruleGiveawayWinning = "Giveaway is on: lose all your pieces, or have no move left, to win. Taking is still compulsory, so make the other side take. With pieces left on both sides and no progress for a long while, the game is a draw.";
int* ruleButtons = "D-pad: move the selector. A: pick a piece, then A on a marked square moves it there. B: let go of the piece, or ask to quit the game. Up / down here change the rules shown, which are also picked after Play or in the options, with the difficulty, the jump heuristic and the board.";

int* RuleText(int page)
{
	if (page == 0)
		return variantMoving[Variant];
	if (page == 1)
		return variantTaking[Variant];
	if ((page == 2) && Giveaway)
		return ruleGiveawayWinning;
	if (page == 2)
		return ruleWinning;
	return ruleButtons;
}

//the pieces on each page: a player's piece and king, the computer's, and a square a piece can go to
#define ICON_PAWN 1
#define ICON_KING 2
#define ICON_CPU_PAWN 3
#define ICON_CPU_KING 4
#define ICON_TARGET 5
int[RULE_PAGES][2] ruleIcons = { { ICON_PAWN, ICON_KING }, { ICON_PAWN, ICON_CPU_PAWN }, { ICON_KING, ICON_CPU_KING }, { ICON_PAWN, ICON_TARGET } };

int rulePage = 0;
//how far the page is from its place, sliding in (pixels of the screen)
int rulesX = 0;
//the page's text with a line break where a line is full
int[600] ruleWrapped;

#define RULES_TEXT_LEFT 104
#define RULES_TEXT_WIDTH 432

void GoToRulePage(int page, int from)
{
	rulePage = page;
	rulesX = from;
	WrapText(&FontRoboto_Regular_20, RuleText(rulePage), ruleWrapped, RULES_TEXT_WIDTH);
}

//one of the pieces of a page, its top left at x, y
void DrawRuleIcon(int icon, int x, int y)
{
	if (BoardStyle == BOARD_3D)
	{
		int img = IMG_TOKENCREAM7;
		if ((icon == ICON_CPU_PAWN) || (icon == ICON_CPU_KING))
			img = IMG_TOKENRED7;
		int top = y + (45 - ImageHeight(img)) / 2 + 6;
		if (icon == ICON_TARGET)
			set_multiply_color(make_color_rgba(255, 255, 255, 110));
		if ((icon == ICON_KING) || (icon == ICON_CPU_KING))
		{
			DrawImageScreen(img, x, top + 6);
			DrawImageScreen(img, x, top - 6);
		}
		else
			DrawImageScreen(img, x, top);
		set_multiply_color(color_white);
		return;
	}
	int square = IMG_BLUE;
	if (icon == ICON_KING)
		square = IMG_BLUEKING;
	else if (icon == ICON_CPU_PAWN)
		square = IMG_RED;
	else if (icon == ICON_CPU_KING)
		square = IMG_REDKING;
	else if (icon == ICON_TARGET)
		square = IMG_BLACK;
	DrawImageScreen(square, x, y);
	if (icon == ICON_TARGET)
		DrawImageScreen(IMG_SELECT_MOVE, x, y);
}

void Rules()
{
	if (GameState == GSRulesInit)
	{
		GoToRulePage(0, 480);
		GameState = GSRules;
	}
	if (gamepad_right() == 1)
	{
		GoToRulePage((rulePage + 1) % RULE_PAGES, 480);
		PlaySound(SND_MENU);
	}
	else if (gamepad_left() == 1)
	{
		GoToRulePage((rulePage + RULE_PAGES - 1) % RULE_PAGES, -480);
		PlaySound(SND_MENU);
	}
	else if ((gamepad_up() == 1) || (gamepad_down() == 1))
	{
		//up and down go through the variants, the page staying the same
		if (gamepad_up() == 1)
			Variant = (Variant + VARIANTS - 1) % VARIANTS;
		else
			Variant = (Variant + 1) % VARIANTS;
		WrapText(&FontRoboto_Regular_20, RuleText(rulePage), ruleWrapped, RULES_TEXT_WIDTH);
		SaveSettings();
		PlaySound(SND_SELECT);
	}
	else if ((gamepad_button_a() == 1) || (gamepad_button_b() == 1) || (gamepad_button_start() == 1))
	{
		PlaySound(SND_SELECT);
		GameState = GSTitleScreenInit;
	}
	//the page slides into its place, a quarter of the way a frame
	if (rulesX != 0)
	{
		int step = rulesX / 4;
		if (step == 0)
		{
			if (rulesX > 0)
				step = 1;
			else
				step = -1;
		}
		rulesX -= step;
	}

	DrawImage(IMG_RULESBACKGROUND, -40, 0);
	int x = rulesX;
	int heading = ruleHeadings[rulePage];
	DrawImageScreen(heading, 320 + x - ImageWidth(heading) / 2, 62);
	DrawImageScreen(IMG_RULESLEFT, 108 + x, 68);
	DrawImageScreen(IMG_RULESRIGHT, 532 + x - ImageWidth(IMG_RULESRIGHT), 68);
	//the pieces on either side of the heading
	DrawRuleIcon(ruleIcons[rulePage][0], 162 + x, 86);
	DrawRuleIcon(ruleIcons[rulePage][1], 433 + x, 86);
	//whose rules these are
	set_multiply_color(make_color_rgb(60, 25, 5));
	int[80] title;
	strcpy(title, variantTitles[Variant]);
	if (Giveaway)
	{
		//"(up / down)" after "giveaway"
		int n = strlen(title) - 12;
		title[n] = 0;
		strcat(title, ", giveaway (up / down)");
	}
	textfont_print_centered(&FontRoboto_Regular_20, 322 + x, 160, title);
	set_multiply_color(make_color_rgb(231, 165, 28));
	textfont_print_centered(&FontRoboto_Regular_20, 320 + x, 158, title);
	set_multiply_color(color_white);
	//the text, white on a dark see through panel
	set_multiply_color(make_color_rgba(40, 20, 5, 170));
	draw_filled_rectangle(94 + x, 196, 545 + x, 356);
	set_drawing_scale(1.0, 1.0);
	set_multiply_color(color_white);
	textfont_print_from_left(&FontRoboto_Regular_20, RULES_TEXT_LEFT + x, 202, ruleWrapped);
}

#endif
