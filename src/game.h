#ifndef GAME_H
#define GAME_H

#include "input.h"
#include "string.h"
#include "commonvars.h"
#include "gfx.h"
#include "sound.h"
#include "board.h"
#include "ai.h"

// ===========================================================================
// A game, as the Playdate version shows it (or on Carra's perspective board, an option): the board on the left, the panel on the right with whose
// turn it is and the last moves made (the player's in black on white, the computer's in white on black),
// the result over the board at the end.
//
// The player moves the selector over the board, picks one of their pieces with A and then the square it
// goes to with A, the squares it can go to marked; after a take that can go on, the same piece stays
// picked until it is done. B lets go of the piece picked, or asks whether to quit the game (A quits, B
// plays on). Then the computer thinks, one of its own possible turns a frame, and makes its move a jump
// every 0.4 seconds, as in the Playdate version
// ===========================================================================

#define RESULT_PLAYING 0
#define RESULT_PLAYERWIN 1
#define RESULT_CPUWIN 2
#define RESULT_DRAW 3

#define CPU_IDLE 0
#define CPU_THINKING 1
#define CPU_MOVING 2

//frames between the steps of the computer's move (0.4 seconds)
#define STEP_FRAMES 24

int gameResult = RESULT_PLAYING;
int playerNr = PLAYER_HUMAN;
bool confirmingQuit = false;
int cursorX = 4;
int cursorY = 5;
//the piece picked (a square) or NO_SQUARE, and whether it is in the middle of its takes
int picked = NO_SQUARE;
bool continuing = false;

int cpuState = CPU_IDLE;
int cpuFrames = 0;
Turn cpuTurn;
int[16] cpuPath;
int cpuPathLen = 0;
int cpuStep = 0;

//the moves made, a step (or jump) each: from x, y to x, y and whose
#define MAX_MOVES 400
int[MAX_MOVES][5] madeMoves;
int madeMoveCount = 0;

void AddMove(int from, int to, int player)
{
	if (madeMoveCount >= MAX_MOVES)
	{
		//the oldest go: only the last 8 are shown
		for (int i = 0; i < MAX_MOVES - 8; i++)
			for (int j = 0; j < 5; j++)
				madeMoves[i][j] = madeMoves[i + 8][j];
		madeMoveCount = MAX_MOVES - 8;
	}
	madeMoves[madeMoveCount][0] = SQ_X(from);
	madeMoves[madeMoveCount][1] = SQ_Y(from);
	madeMoves[madeMoveCount][2] = SQ_X(to);
	madeMoves[madeMoveCount][3] = SQ_Y(to);
	madeMoves[madeMoveCount][4] = player;
	madeMoveCount++;
}

//The turns the player can make, worked out at the start of the turn with the squares each goes
//through, and the squares the piece being moved has gone through so far (movedPath[0] is where it
//started, humanStep how many steps it made)
#define HUMAN_TURNS 128
Turn[HUMAN_TURNS] humanTurns;
int[HUMAN_TURNS][16] humanPaths;
int[HUMAN_TURNS] humanLens;
int humanCount = 0;
int[16] movedPath;
int humanStep = 0;

//whether turn i is the one being made so far, and has a step after it
bool TurnMatches(int i)
{
	if (humanLens[i] <= humanStep + 1)
		return false;
	for (int j = 0; j <= humanStep; j++)
		if (humanPaths[i][j] != movedPath[j])
			return false;
	return true;
}

//Where the picked piece can go next, as the turns it can make have it. Writes the squares, returns how
//many
int Targets(int* out)
{
	if (picked == NO_SQUARE)
		return 0;
	int n = 0;
	for (int i = 0; i < humanCount; i++)
	{
		if (!TurnMatches(i))
			continue;
		int s = humanPaths[i][humanStep + 1];
		bool known = false;
		for (int j = 0; j < n; j++)
			if (out[j] == s)
				known = true;
		if (!known && (n < 16))
		{
			out[n] = s;
			n++;
		}
	}
	return n;
}

//whether a piece landing on to is crowned there: a man reaching his far row, except where the variant
//only crowns him when his move ends there
bool CrownsAt(int piece, int to, bool lastStep)
{
	if (!IsMan(piece) || (SQ_Y(to) != CrownRow(pieceOwners[piece])))
		return false;
	if (ruleCrown == CROWN_AT_END)
		return lastStep;
	return true;
}

//Whether the turn being made took a piece or moved a man, and how many turns in a row have done neither:
//as many as the variant's rules allow (ruleDrawTurns of board.h) is a draw
bool turnProgress = false;
int noProgress = 0;

//One step or take of a piece, the piece it jumps over taken; true when it was a take
bool MakeStep(int from, int to, bool crown)
{
	int piece = board[from];
	if (IsMan(piece))
		turnProgress = true;
	int player = pieceOwners[piece];
	board[from] = SQ_EMPTY;
	//the piece between, if it jumped one (a flying king can jump from far)
	bool jump = false;
	int dx = 1;
	if (SQ_X(to) < SQ_X(from))
		dx = -1;
	int dy = 1;
	if (SQ_Y(to) < SQ_Y(from))
		dy = -1;
	int x = SQ_X(from) + dx;
	int y = SQ_Y(from) + dy;
	while ((x != SQ_X(to)) && OnBoard(x, y))
	{
		if (board[SQ(x, y)] != SQ_EMPTY)
		{
			board[SQ(x, y)] = SQ_EMPTY;
			jump = true;
		}
		x += dx;
		y += dy;
	}
	if (jump)
		turnProgress = true;
	if (crown)
		piece = KingOf(piece);
	board[to] = piece;
	AddMove(from, to, player);
	if (jump)
		PlaySound(SND_TAKEMOVE);
	else
		PlaySound(SND_MOVE);
	return jump;
}

void EndGame(int result)
{
	gameResult = result;
	picked = NO_SQUARE;
	confirmingQuit = false;
	if (result == RESULT_PLAYERWIN)
		PlaySound(SND_WINNER);
	else if (result == RESULT_CPUWIN)
		PlaySound(SND_LOSER);
	else
		PlaySound(SND_DRAW);
}

//a turn is done: the position kept, and the turns without progress counted
void TurnDone()
{
	if (turnProgress)
		noProgress = 0;
	else
		noProgress++;
	turnProgress = false;
	AddHistory();
}

//the Playdate version's end of game: no pieces for a side, or one each that can not take; or as many
//moves without a take or a man moved as the variant allows
bool CheckEnded()
{
	if (noProgress >= ruleDrawTurns)
	{
		EndGame(RESULT_DRAW);
		return true;
	}
	if (!GameEnded())
		return false;
	if ((countHuman > 0) && (countCpu > 0))
		EndGame(RESULT_DRAW);
	else if ((countHuman > 0) != ruleGiveaway)
		EndGame(RESULT_PLAYERWIN);
	else
		EndGame(RESULT_CPUWIN);
	return true;
}

void HumanTurn()
{
	playerNr = PLAYER_HUMAN;
	picked = NO_SQUARE;
	continuing = false;
	humanStep = 0;
	humanCount = GenerateTurns(PLAYER_HUMAN, humanTurns, HUMAN_TURNS);
	for (int i = 0; i < humanCount; i++)
		humanLens[i] = TurnPath(&humanTurns[i], humanPaths[i]);
	//no move: the player loses (wins in giveaway)
	if (humanCount == 0)
	{
		if (ruleGiveaway)
			EndGame(RESULT_PLAYERWIN);
		else
			EndGame(RESULT_CPUWIN);
	}
}

void CpuTurn()
{
	playerNr = PLAYER_CPU;
	picked = NO_SQUARE;
	continuing = false;
	if (CheckEnded())
		return;
	cpuState = CPU_THINKING;
	cpuFrames = 0;
	AiStart(Difficulty, JumpHeuristicEnabled);
}

void GameInit()
{
	ruleGiveaway = Giveaway;
	SetVariant(Variant);
	BoardReset();
	gameResult = RESULT_PLAYING;
	confirmingQuit = false;
	//the selector on one of the player's front men
	cursorX = 4;
	cursorY = 5;
	if (ruleRows == 2)
	{
		cursorX = 3;
		cursorY = 6;
	}
	madeMoveCount = 0;
	cpuState = CPU_IDLE;
	noProgress = 0;
	turnProgress = false;
	ResetHistory();
	AddHistory();
	PlaySound(SND_START);
	HumanTurn();
}

//a d-pad direction: at the press and then repeating while it stays held
bool Repeat(int frames)
{
	return (frames == 1) || ((frames >= 18) && (((frames - 18) % 5) == 0));
}

void HumanInput()
{
	if (Repeat(gamepad_up()) && (cursorY > 0))
		cursorY--;
	if (Repeat(gamepad_down()) && (cursorY < 7))
		cursorY++;
	if (Repeat(gamepad_left()) && (cursorX > 0))
		cursorX--;
	if (Repeat(gamepad_right()) && (cursorX < 7))
		cursorX++;
	if (gamepad_button_a() != 1)
		return;
	int at = SQ(cursorX, cursorY);
	int[16] targets;
	int n = Targets(targets);
	for (int i = 0; i < n; i++)
	{
		if (targets[i] != at)
			continue;
		//the step: the move goes on while one of the turns it can still be goes on
		movedPath[humanStep + 1] = at;
		humanStep++;
		bool more = false;
		for (int k = 0; k < humanCount; k++)
			if (TurnMatches(k))
				more = true;
		MakeStep(picked, at, CrownsAt(board[picked], at, !more));
		picked = at;
		if (more)
			continuing = true;
		else
		{
			TurnDone();
			CpuTurn();
		}
		return;
	}
	if (continuing)
	{
		PlaySound(SND_WRONG);
		return;
	}
	if (pieceOwners[board[at]] == PLAYER_HUMAN)
	{
		if (at == picked)
		{
			picked = NO_SQUARE;
			return;
		}
		//a piece that has nowhere to go can not be picked: when there is a take to make, only the pieces
		//that can make one the variant allows
		picked = at;
		movedPath[0] = at;
		if (Targets(targets) > 0)
			PlaySound(SND_SELECT);
		else
		{
			picked = NO_SQUARE;
			PlaySound(SND_WRONG);
		}
		return;
	}
	PlaySound(SND_WRONG);
}

void CpuUpdate()
{
	cpuFrames++;
	if (cpuState == CPU_THINKING)
	{
		if (!AiStep())
			return;
		if (!AiResult(&cpuTurn))
		{
			//no move to make: the player wins (loses in giveaway)
			cpuState = CPU_IDLE;
			if (ruleGiveaway)
				EndGame(RESULT_CPUWIN);
			else
				EndGame(RESULT_PLAYERWIN);
			return;
		}
		cpuPathLen = TurnPath(&cpuTurn, cpuPath);
		cpuStep = 0;
		cpuState = CPU_MOVING;
		//the first step 0.4 seconds after it started thinking, as in the Playdate version
		if (cpuFrames > STEP_FRAMES)
			cpuFrames = STEP_FRAMES;
		return;
	}
	if (cpuFrames < STEP_FRAMES)
		return;
	cpuFrames = 0;
	bool lastStep = (cpuStep + 2 >= cpuPathLen);
	int dest = cpuPath[cpuStep + 1];
	bool crown = CrownsAt(board[cpuPath[cpuStep]], dest, lastStep);
	if (lastStep && (cpuTurn.crowned != 0))
		crown = true;
	MakeStep(cpuPath[cpuStep], dest, crown);
	cpuStep++;
	if (!lastStep)
		return;
	cpuState = CPU_IDLE;
	TurnDone();
	if (CheckEnded())
		return;
	HumanTurn();
}

void DrawBoard()
{
	//while the computer thinks the board has the turns it is trying on it
	int* shown = board;
	if (cpuState == CPU_THINKING)
		shown = shownBoard;
	for (int y = 0; y < 8; y++)
		for (int x = 0; x < 8; x++)
		{
			int p = shown[SQ(x, y)];
			int img = IMG_WHITE;
			if (p == HUMAN_PAWN)
				img = IMG_BLUE;
			else if (p == HUMAN_KING)
				img = IMG_BLUEKING;
			else if (p == CPU_PAWN)
				img = IMG_RED;
			else if (p == CPU_KING)
				img = IMG_REDKING;
			else if (IS_DARK(x, y))
				img = IMG_BLACK;
			DrawImage(img, x * TileWidth, y * TileHeight);
		}
}

void DrawSquare(int img, int s)
{
	DrawImage(img, SQ_X(s) * TileWidth, SQ_Y(s) * TileHeight);
}

void DrawSelector()
{
	if ((playerNr != PLAYER_HUMAN) || (gameResult != RESULT_PLAYING))
		return;
	if (picked != NO_SQUARE)
	{
		int[16] targets;
		int n = Targets(targets);
		for (int i = 0; i < n; i++)
			DrawSquare(IMG_SELECT_MOVE, targets[i]);
		DrawSquare(IMG_SELECT_MOVE, picked);
	}
	DrawSquare(IMG_SELECT, SQ(cursorX, cursorY));
}

void DrawPanel()
{
	DrawImage(IMG_PANEL, 240, 0);
	if (playerNr == PLAYER_HUMAN)
		DrawImage(IMG_PLAYER, 245, 5);
	else
		DrawImage(IMG_CPU, 245, 5);
	int start = 0;
	if (madeMoveCount > 8)
		start = madeMoveCount - 8;
	int[20] text;
	int[8] num;
	for (int i = start; i < madeMoveCount; i++)
	{
		int y = 80 + (i - start) * 18;
		itoa(madeMoves[i][0] + 1, num, 10);
		strcpy(text, num);
		strcat(text, ",");
		itoa(madeMoves[i][1] + 1, num, 10);
		strcat(text, num);
		strcat(text, ">");
		itoa(madeMoves[i][2] + 1, num, 10);
		strcat(text, num);
		strcat(text, ",");
		itoa(madeMoves[i][3] + 1, num, 10);
		strcat(text, num);
		int back = color_white;
		int fore = color_black;
		if (madeMoves[i][4] != PLAYER_HUMAN)
		{
			back = color_black;
			fore = color_white;
		}
		FillRect(247, y, 66, 18, back);
		//7 characters of the BIOS font's 10 pixels, in the middle of the 99 pixel line
		PrintScreen(SX(247) + 15, SY(y) + 4, text, fore);
	}
}


// ---------------------------------------------------------------------------
// Carra's perspective board (BoardStyle BOARD_3D): the whole screen, the rows getting taller towards the
// front and the columns narrowing towards the back. The tops of the rows, and the width of a column at
// a height on the screen, were measured on the picture; a token of the size for its row stands with
// its top on the top of its square
// ---------------------------------------------------------------------------

float[9] rowTop3D = { 75.0, 95.0, 117.0, 142.0, 169.0, 199.0, 235.0, 271.0, 312.0 };

//the width of a column at a height of the screen
float ColumnWidth3D(float y)
{
	return 40.0 + (y - 80.0) * 0.10889;
}

//where the line on the left of column c crosses the height y
int ColumnX3D(int c, float y)
{
	return (int)(320.0 + (c - 4) * ColumnWidth3D(y));
}

//the four sides of square s, in a colour, two pixels wide
void Outline3D(int s, int color)
{
	int c = SQ_X(s);
	int r = SQ_Y(s);
	float t = rowTop3D[r];
	float b = rowTop3D[r + 1];
	int y0 = (int)t;
	int y1 = (int)b - 1;
	int x0 = ColumnX3D(c, t);
	int x1 = ColumnX3D(c + 1, t);
	int x2 = ColumnX3D(c + 1, b);
	int x3 = ColumnX3D(c, b);
	set_multiply_color(color);
	for (int i = 0; i < 2; i++)
	{
		draw_line(x0 + i, y0 + i, x1 - i, y0 + i);
		draw_line(x3 + i, y1 - i, x2 - i, y1 - i);
		draw_line(x0 + i, y0, x3 + i, y1);
		draw_line(x1 - i, y0, x2 - i, y1);
	}
	set_drawing_scale(1.0, 1.0);
	set_multiply_color(color_white);
}

//a token of square s's row, raised by lift pixels
void Token3D(int img, int s, int lift)
{
	int r = SQ_Y(s);
	float mid = (rowTop3D[r] + rowTop3D[r + 1]) / 2.0;
	int cx = (int)(320.0 + (SQ_X(s) - 3.5) * ColumnWidth3D(mid));
	DrawImageScreen(img + r, cx - ImageWidth(img + r) / 2, (int)rowTop3D[r] - 2 - lift);
}

void DrawPiece3D(int p, int s)
{
	int img = IMG_TOKENCREAM0;
	if ((p == CPU_PAWN) || (p == CPU_KING))
		img = IMG_TOKENRED0;
	if ((p == HUMAN_KING) || (p == CPU_KING))
	{
		//a king is two tokens, one on the other
		int h = ImageHeight(img + SQ_Y(s));
		Token3D(img, s, -h / 6);
		Token3D(img, s, h / 6);
	}
	else
		Token3D(img, s, 0);
}

void DrawBoard3D()
{
	int* shown = board;
	if (cpuState == CPU_THINKING)
		shown = shownBoard;
	DrawImageScreen(IMG_BOARD3D, 0, 0);
	//where the picked piece can go: a faint token
	if ((playerNr == PLAYER_HUMAN) && (gameResult == RESULT_PLAYING) && (picked != NO_SQUARE))
	{
		int[16] targets;
		int n = Targets(targets);
		for (int i = 0; i < n; i++)
		{
			set_multiply_color(make_color_rgba(255, 255, 255, 110));
			Token3D(IMG_TOKENCREAM0, targets[i], 0);
			set_multiply_color(color_white);
			Outline3D(targets[i], make_color_rgb(120, 220, 120));
		}
	}
	//back to front, so the pieces in front stand over the ones behind them
	for (int s = 0; s < 64; s++)
		if (shown[s] != SQ_EMPTY)
			DrawPiece3D(shown[s], s);
	if ((playerNr == PLAYER_HUMAN) && (gameResult == RESULT_PLAYING))
	{
		if (picked != NO_SQUARE)
			Outline3D(picked, make_color_rgb(120, 220, 120));
		Outline3D(SQ(cursorX, cursorY), make_color_rgb(255, 230, 60));
	}
}

//whose turn it is and the last 4 moves, on the table above the board
void DrawInfo3D()
{
	if (playerNr == PLAYER_HUMAN)
		DrawImageScreen(IMG_PLAYER, 14, 10);
	else
		DrawImageScreen(IMG_CPU, 14, 10);
	int start = 0;
	if (madeMoveCount > 4)
		start = madeMoveCount - 4;
	int[20] text;
	int[8] num;
	for (int i = start; i < madeMoveCount; i++)
	{
		int x = 136 + (i - start) * 124;
		itoa(madeMoves[i][0] + 1, num, 10);
		strcpy(text, num);
		strcat(text, ",");
		itoa(madeMoves[i][1] + 1, num, 10);
		strcat(text, num);
		strcat(text, ">");
		itoa(madeMoves[i][2] + 1, num, 10);
		strcat(text, num);
		strcat(text, ",");
		itoa(madeMoves[i][3] + 1, num, 10);
		strcat(text, num);
		int back = color_white;
		int fore = color_black;
		if (madeMoves[i][4] != PLAYER_HUMAN)
		{
			back = color_black;
			fore = color_white;
		}
		set_multiply_color(back);
		draw_filled_rectangle(x, 22, x + 109, 48);
		set_drawing_scale(1.0, 1.0);
		PrintScreen(x + 20, 26, text, fore);
	}
}

//a banner (the result, or asking to quit) in the middle of the screen
void DrawBanner3D(int img)
{
	DrawImageScreen(img, (screen_width - ImageWidth(img)) / 2, (screen_height - ImageHeight(img)) / 2 + 20);
}

void Game()
{
	if (GameState == GSGameInit)
	{
		GameInit();
		GameState = GSGame;
	}

	if (gameResult != RESULT_PLAYING)
	{
		if ((gamepad_button_a() == 1) || (gamepad_button_b() == 1) || (gamepad_button_start() == 1))
		{
			PlaySound(SND_SELECT);
			GameState = GSTitleScreenInit;
		}
	}
	else if (confirmingQuit)
	{
		if (gamepad_button_a() == 1)
		{
			PlaySound(SND_SELECT);
			GameState = GSTitleScreenInit;
		}
		else if ((gamepad_button_b() == 1) || (gamepad_button_start() == 1))
			confirmingQuit = false;
	}
	else if ((gamepad_button_b() == 1) && (playerNr == PLAYER_HUMAN) && (picked != NO_SQUARE) && !continuing)
		picked = NO_SQUARE;
	else if ((gamepad_button_b() == 1) || (gamepad_button_start() == 1))
	{
		PlaySound(SND_SELECT);
		confirmingQuit = true;
	}
	else if (playerNr == PLAYER_HUMAN)
		HumanInput();
	else
		CpuUpdate();

	clear_screen(color_black);
	int banner = -1;
	if (gameResult == RESULT_PLAYING)
	{
		if (confirmingQuit)
			banner = IMG_CONFIRMQUIT;
	}
	else if (gameResult == RESULT_DRAW)
		banner = IMG_DRAW;
	else if (gameResult == RESULT_PLAYERWIN)
		banner = IMG_PLAYERWINS;
	else
		banner = IMG_CPUWINS;
	if (BoardStyle == BOARD_3D)
	{
		DrawBoard3D();
		DrawInfo3D();
		if (banner >= 0)
			DrawBanner3D(banner);
		return;
	}
	DrawBoard();
	DrawSelector();
	DrawPanel();
	if (banner >= 0)
		DrawImage(banner, 4, 76);
}

#endif
