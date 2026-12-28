#ifndef BOARD_H
#define BOARD_H

#include "math.h"

// ===========================================================================
// The board and the rules: 8 by 8 squares, the pieces on the dark ones, where (x + y) is odd. The
// computer starts on the top 3 rows and moves down, the player on the bottom 3 and moves up.
//
// The rules are the variant picked before a game, out of these (the Playdate version plays the first):
// - English draughts / American checkers: men move and take forward only, kings move one square, a man
//   reaching the far row is crowned and that ends his move; any take may be chosen
// - Russian draughts: men also take backwards, kings fly (move and take any distance along a diagonal),
//   a man reaching the far row while taking is crowned at once and goes on taking as a king
// - Brazilian draughts (the international rules on 8 by 8): men also take backwards, kings fly, the take
//   that takes the most pieces has to be made, a man is only crowned if his move ends on the far row
// - Pool checkers: men also take backwards, kings fly, a man is only crowned if his move ends on the far
//   row; any take may be chosen
// - Spanish draughts: men move and take forward only, kings fly, the take that takes the most pieces
//   has to be made, and of those the one that takes the most kings
// - Czech draughts: men move and take forward only, kings fly, when a king can take a king has to
// - Thai draughts: 8 men each on 2 rows, men move and take forward only, kings fly but a king taking lands
//   right behind the piece, the pieces taken go at once; any take may be chosen
// - German draughts (Dame): men move and take forward only, kings fly but a king taking lands right behind
//   the piece; any take may be chosen
// A flying king takes a piece from afar and lands on any empty square behind it (in Thai and German
// draughts right behind it), but when it can take again from some of those squares it has to land on one of them.
// In all of them taking is compulsory, a piece that took goes on taking while it can, the pieces taken
// stay on the board until the move is done (so they block, and can not be jumped twice), and a side with
// no pieces left, or no move to make, loses; one piece each that can not take is a draw.
//
// The squares are numbered 0 to 63, y * 8 + x. The 32 dark ones are also numbered 0 to 31 (square / 2),
// which is the bit a turn sets for each piece it takes
// ===========================================================================

#define SQ_EMPTY 0
#define HUMAN_PAWN 1
#define HUMAN_KING 2
#define CPU_PAWN 3
#define CPU_KING 4
//a piece taken in the move being worked out: it stays where it is until the move is done
#define SQ_TAKEN 5

#define PLAYER_HUMAN 1
#define PLAYER_CPU 2

#define NO_SQUARE -1

#define SQ(x, y) (((y) << 3) | (x))
#define SQ_X(s) ((s) & 7)
#define SQ_Y(s) ((s) >> 3)
#define DARK_BIT(s) (1 << ((s) >> 1))
#define IS_DARK(x, y) ((((x) + (y)) & 1) != 0)

// ---------------------------------------------------------------------------
// The variants
// ---------------------------------------------------------------------------

#define VARIANT_ENGLISH 0
#define VARIANT_RUSSIAN 1
#define VARIANT_BRAZILIAN 2
#define VARIANT_POOL 3
#define VARIANT_SPANISH 4
#define VARIANT_CZECH 5
#define VARIANT_THAI 6
#define VARIANT_GERMAN 7
#define VARIANTS 8

//what a man that reaches the far row while taking does: his move ends, he goes on taking as a king, or
//he goes on taking as a man (and is only crowned if his move ends there)
#define CROWN_STOPS 0
#define CROWN_GOES_ON_AS_KING 1
#define CROWN_AT_END 2

//for every variant: men take backwards, kings fly, the take with the most pieces has to be made, of
//those the one with the most kings, a king has to take when one can, and the crowning
int[VARIANTS] variantMenBack = { 0, 1, 1, 1, 0, 0, 0, 0 };
int[VARIANTS] variantFlying = { 0, 1, 1, 1, 1, 1, 1, 1 };
int[VARIANTS] variantMostPieces = { 0, 0, 1, 0, 1, 0, 0, 0 };
int[VARIANTS] variantMostKings = { 0, 0, 0, 0, 1, 0, 0, 0 };
int[VARIANTS] variantKingFirst = { 0, 0, 0, 0, 0, 1, 0, 0 };
int[VARIANTS] variantCrown = { CROWN_STOPS, CROWN_GOES_ON_AS_KING, CROWN_AT_END, CROWN_AT_END, CROWN_STOPS, CROWN_STOPS, CROWN_STOPS, CROWN_STOPS };
//Thai draughts: a flying king taking lands right behind the piece, the pieces taken go at once (so a king
//can go back over the square of one), and every side starts with 8 men on 2 rows
int[VARIANTS] variantLandNext = { 0, 0, 0, 0, 0, 0, 1, 1 };
int[VARIANTS] variantRemoveNow = { 0, 0, 0, 0, 0, 0, 1, 0 };
int[VARIANTS] variantRows = { 3, 3, 3, 3, 3, 3, 2, 3 };
//turns in a row (both sides') without a take or a man moved that make a draw, as the variants' rules
//have it: English 40 moves each, Russian, Brazilian and Czech 15, Spanish 20 each, Pool 25, Thai 16
//(German: none found, 40 each)
int[VARIANTS] variantDrawTurns = { 80, 30, 30, 50, 40, 30, 32, 80 };

//the rules being played (SetVariant)
int ruleMenBack = 0;
int ruleFlying = 0;
int ruleMostPieces = 0;
int ruleMostKings = 0;
int ruleKingFirst = 0;
int ruleCrown = CROWN_STOPS;
int ruleLandNext = 0;
int ruleRemoveNow = 0;
int ruleRows = 3;
int ruleDrawTurns = 80;
//Giveaway, on top of any variant: whoever loses all their pieces, or has no move left, wins
bool ruleGiveaway = false;

void SetVariant(int v)
{
	ruleLandNext = variantLandNext[v];
	ruleRemoveNow = variantRemoveNow[v];
	ruleRows = variantRows[v];
	ruleDrawTurns = variantDrawTurns[v];
	ruleMenBack = variantMenBack[v];
	ruleFlying = variantFlying[v];
	ruleMostPieces = variantMostPieces[v];
	ruleMostKings = variantMostKings[v];
	ruleKingFirst = variantKingFirst[v];
	ruleCrown = variantCrown[v];
}

// ---------------------------------------------------------------------------
// The board
// ---------------------------------------------------------------------------

//the pieces, board[SQ(x, y)]
int[64] board;
//whose piece it is: PLAYER_HUMAN, PLAYER_CPU or 0 (a taken piece is nobody's: it can not be jumped
//again)
int[6] pieceOwners = { 0, PLAYER_HUMAN, PLAYER_HUMAN, PLAYER_CPU, PLAYER_CPU, 0 };
//the diagonals a piece moves along: forward only for a man (down for the computer, which is diagonals
//0 and 1, up for the player, 2 and 3), all four for a king
int[6] pieceDirs = { 0, 12, 15, 3, 15, 0 };
int[8] dirBits = { 1, 2, 4, 8, 16, 32, 64, 128 };

//the four diagonals
int[4] dirX = { -1, 1, 1, -1 };
int[4] dirY = { 1, 1, -1, -1 };

//For every square and diagonal the square next to it and the one a jump lands on, NO_SQUARE off the
//board, and the dark squares in order: the search looks these up rather than working out the board's
//edges and colours every time
int[64][4] stepTo;
int[64][4] jumpTo;
int[32] darkSquares;
//the bit of every dark square number
int[32] bitOf;

//A whole turn: a piece from one square to another, the pieces it took on the way (and which of them
//were kings, to put them back) and whether it was crowned
struct Turn
{
	int from;
	int to;
	int crowned;
	int taken;
	int takenKings;
};

void MakeTables()
{
	int n = 0;
	for (int s = 0; s < 64; s++)
	{
		int x = SQ_X(s);
		int y = SQ_Y(s);
		if (IS_DARK(x, y))
		{
			darkSquares[n] = s;
			n++;
		}
		for (int d = 0; d < 4; d++)
		{
			int sx = x + dirX[d];
			int sy = y + dirY[d];
			int jx = x + 2 * dirX[d];
			int jy = y + 2 * dirY[d];
			stepTo[s][d] = NO_SQUARE;
			jumpTo[s][d] = NO_SQUARE;
			if ((sx >= 0) && (sx < 8) && (sy >= 0) && (sy < 8))
				stepTo[s][d] = SQ(sx, sy);
			if ((jx >= 0) && (jx < 8) && (jy >= 0) && (jy < 8))
				jumpTo[s][d] = SQ(jx, jy);
		}
	}
	for (int b = 0; b < 32; b++)
		bitOf[b] = 1 << b;
}

void BoardReset()
{
	MakeTables();
	for (int y = 0; y < 8; y++)
		for (int x = 0; x < 8; x++)
		{
			int p = SQ_EMPTY;
			if (IS_DARK(x, y))
			{
				if (y < ruleRows)
					p = CPU_PAWN;
				else if (y > 7 - ruleRows)
					p = HUMAN_PAWN;
			}
			board[SQ(x, y)] = p;
		}
}

bool OnBoard(int x, int y)
{
	return (x >= 0) && (x < 8) && (y >= 0) && (y < 8);
}

bool IsKing(int piece)
{
	return (piece == HUMAN_KING) || (piece == CPU_KING);
}

bool IsMan(int piece)
{
	return (piece == HUMAN_PAWN) || (piece == CPU_PAWN);
}

//the far row of a player's men
int CrownRow(int player)
{
	if (player == PLAYER_HUMAN)
		return 0;
	return 7;
}

int KingOf(int piece)
{
	if (piece == HUMAN_PAWN)
		return HUMAN_KING;
	if (piece == CPU_PAWN)
		return CPU_KING;
	return piece;
}

//the diagonals a piece takes along
int TakeDirs(int piece)
{
	if (IsKing(piece) || ruleMenBack)
		return 15;
	return pieceDirs[piece];
}

//whether the piece at s is the other side's, and can be taken
bool Takeable(int s, int player)
{
	int owner = pieceOwners[board[s]];
	return (owner != 0) && (owner != player);
}

//a take the piece on square s can make
bool SquareCanJump(int s)
{
	int piece = board[s];
	int player = pieceOwners[piece];
	int dirs = TakeDirs(piece);
	bool flies = IsKing(piece) && ruleFlying;
	for (int d = 0; d < 4; d++)
	{
		if ((dirs & dirBits[d]) == 0)
			continue;
		if (flies)
		{
			int x = SQ_X(s) + dirX[d];
			int y = SQ_Y(s) + dirY[d];
			while (OnBoard(x, y) && (board[SQ(x, y)] == SQ_EMPTY))
			{
				x += dirX[d];
				y += dirY[d];
			}
			if (!OnBoard(x, y) || !Takeable(SQ(x, y), player))
				continue;
			x += dirX[d];
			y += dirY[d];
			if (OnBoard(x, y) && (board[SQ(x, y)] == SQ_EMPTY))
				return true;
			continue;
		}
		int to = jumpTo[s][d];
		if (to == NO_SQUARE)
			continue;
		if (board[to] != SQ_EMPTY)
			continue;
		if (Takeable(stepTo[s][d], player))
			return true;
	}
	return false;
}

//a step the piece on square s can make
bool SquareCanMove(int s)
{
	int dirs = pieceDirs[board[s]];
	for (int d = 0; d < 4; d++)
	{
		if ((dirs & dirBits[d]) == 0)
			continue;
		int to = stepTo[s][d];
		if ((to != NO_SQUARE) && (board[to] == SQ_EMPTY))
			return true;
	}
	return false;
}

bool PieceCanJump(int x, int y)
{
	return (pieceOwners[board[SQ(x, y)]] != 0) && SquareCanJump(SQ(x, y));
}

//whether any of the player's pieces can take, and whether the player can move at all
bool PlayerCanTake(int player)
{
	for (int n = 0; n < 32; n++)
	{
		int s = darkSquares[n];
		if ((pieceOwners[board[s]] == player) && SquareCanJump(s))
			return true;
	}
	return false;
}

bool PlayerCanMove(int player)
{
	for (int n = 0; n < 32; n++)
	{
		int s = darkSquares[n];
		if ((pieceOwners[board[s]] == player) && (SquareCanJump(s) || SquareCanMove(s)))
			return true;
	}
	return false;
}

// ---------------------------------------------------------------------------
// The turns a player can make
// ---------------------------------------------------------------------------

//the turns being written by GenerateTurns
Turn* genOut;
int genCount;
int genMax;

void Emit(int from, int to, int crowned, int taken, int takenKings)
{
	if (genCount >= genMax)
		return;
	Turn* t = &genOut[genCount];
	genCount++;
	t->from = from;
	t->to = to;
	t->crowned = crowned;
	t->taken = taken;
	t->takenKings = takenKings;
}

void Jumps(int from, int s, int player, int taken, int takenKings, int crowned);

//One take of the piece at s: over the piece at over, landing on to. Made on the board (the piece taken
//stays, marked taken), the takes after it looked for, and taken back
void JumpTo(int from, int s, int over, int to, int player, int taken, int takenKings, int crowned)
{
	int piece = board[s];
	int victim = board[over];
	int bit = bitOf[over >> 1];
	int kings = takenKings;
	if (IsKing(victim))
		kings = takenKings | bit;
	board[s] = SQ_EMPTY;
	//taken: gone at once in Thai draughts, else there until the move is done
	if (ruleRemoveNow)
		board[over] = SQ_EMPTY;
	else
		board[over] = SQ_TAKEN;
	board[to] = piece;
	if (IsMan(piece) && (SQ_Y(to) == CrownRow(player)))
	{
		if (ruleCrown == CROWN_STOPS)
			Emit(from, to, 1, taken | bit, kings);
		else if (ruleCrown == CROWN_GOES_ON_AS_KING)
		{
			board[to] = KingOf(piece);
			Jumps(from, to, player, taken | bit, kings, 1);
		}
		else
			Jumps(from, to, player, taken | bit, kings, crowned);
	}
	else
		Jumps(from, to, player, taken | bit, kings, crowned);
	board[to] = SQ_EMPTY;
	board[over] = victim;
	board[s] = piece;
}

//Every run of takes of the piece now at s, which started at from: each take is made on the board, the
//next ones looked for from where it lands, and taken back. A run ends when the piece can not take again
//(or, in English draughts and the like, when a man is crowned)
void Jumps(int from, int s, int player, int taken, int takenKings, int crowned)
{
	int piece = board[s];
	int dirs = TakeDirs(piece);
	bool flies = IsKing(piece) && ruleFlying;
	int before = genCount;
	bool any = false;
	for (int d = 0; d < 4; d++)
	{
		if ((dirs & dirBits[d]) == 0)
			continue;
		if (flies)
		{
			//over the empty squares to the first piece, then any empty square behind it
			int x = SQ_X(s) + dirX[d];
			int y = SQ_Y(s) + dirY[d];
			while (OnBoard(x, y) && (board[SQ(x, y)] == SQ_EMPTY))
			{
				x += dirX[d];
				y += dirY[d];
			}
			if (!OnBoard(x, y) || !Takeable(SQ(x, y), player))
				continue;
			int over = SQ(x, y);
			x += dirX[d];
			y += dirY[d];
			//the empty squares behind it it can land on; when it can take again from some of them it has
			//to land on one of those
			int firstLand = SQ(x, y);
			int lands = 0;
			int goOn = 0;
			int victim = board[over];
			board[s] = SQ_EMPTY;
			board[over] = SQ_TAKEN;
			while (OnBoard(x, y) && (board[SQ(x, y)] == SQ_EMPTY))
			{
				int to = SQ(x, y);
				board[to] = piece;
				if (SquareCanJump(to))
					goOn = goOn | dirBits[lands];
				board[to] = SQ_EMPTY;
				lands++;
				//Thai draughts: right behind the piece only
				if (ruleLandNext)
					break;
				x += dirX[d];
				y += dirY[d];
			}
			board[over] = victim;
			board[s] = piece;
			int to = firstLand;
			for (int i = 0; i < lands; i++)
			{
				if ((goOn == 0) || ((goOn & dirBits[i]) != 0))
				{
					any = true;
					JumpTo(from, s, over, to, player, taken, takenKings, crowned);
				}
				to += dirX[d] + 8 * dirY[d];
			}
			continue;
		}
		int to = jumpTo[s][d];
		if (to == NO_SQUARE)
			continue;
		if (board[to] != SQ_EMPTY)
			continue;
		if (!Takeable(stepTo[s][d], player))
			continue;
		any = true;
		JumpTo(from, s, stepTo[s][d], to, player, taken, takenKings, crowned);
	}
	if (!any && (taken != 0))
	{
		//a man that ends his move on the far row is crowned
		if (IsMan(piece) && (SQ_Y(s) == CrownRow(player)))
			crowned = 1;
		Emit(from, s, crowned, taken, takenKings);
	}
}

int BitCount(int bits)
{
	int n = 0;
	while (bits != 0)
	{
		bits = bits & (bits - 1);
		n++;
	}
	return n;
}

//Keeps only the takes the variant lets a player make out of the genCount written: the ones taking the
//most pieces (and of those the most kings), or the kings' when a king can take
void FilterTakes()
{
	if (ruleKingFirst)
	{
		bool king = false;
		for (int i = 0; i < genCount; i++)
			if (IsKing(board[genOut[i].from]))
				king = true;
		if (king)
		{
			int n = 0;
			for (int i = 0; i < genCount; i++)
				if (IsKing(board[genOut[i].from]))
				{
					genOut[n] = genOut[i];
					n++;
				}
			genCount = n;
		}
	}
	if (ruleMostPieces)
	{
		int most = 0;
		for (int i = 0; i < genCount; i++)
			most = max(most, BitCount(genOut[i].taken));
		int n = 0;
		for (int i = 0; i < genCount; i++)
			if (BitCount(genOut[i].taken) == most)
			{
				genOut[n] = genOut[i];
				n++;
			}
		genCount = n;
	}
	if (ruleMostKings)
	{
		int most = 0;
		for (int i = 0; i < genCount; i++)
			most = max(most, BitCount(genOut[i].takenKings));
		int n = 0;
		for (int i = 0; i < genCount; i++)
			if (BitCount(genOut[i].takenKings) == most)
			{
				genOut[n] = genOut[i];
				n++;
			}
		genCount = n;
	}
}

//Every turn the player can make into out, at most max of them: every whole run of takes when there is
//one to make (it has to be made then, those the variant allows), else every step. The number written
int GenerateTurns(int player, Turn* out, int max)
{
	genOut = out;
	genCount = 0;
	genMax = max;
	for (int n = 0; n < 32; n++)
	{
		int s = darkSquares[n];
		if ((pieceOwners[board[s]] == player) && SquareCanJump(s))
			Jumps(s, s, player, 0, 0, 0);
	}
	if (genCount > 0)
	{
		FilterTakes();
		return genCount;
	}
	for (int n = 0; n < 32; n++)
	{
		int s = darkSquares[n];
		int piece = board[s];
		if (pieceOwners[piece] != player)
			continue;
		if (IsKing(piece) && ruleFlying)
		{
			//a flying king to any empty square along a diagonal
			for (int d = 0; d < 4; d++)
			{
				int x = SQ_X(s) + dirX[d];
				int y = SQ_Y(s) + dirY[d];
				while (OnBoard(x, y) && (board[SQ(x, y)] == SQ_EMPTY))
				{
					Emit(s, SQ(x, y), 0, 0, 0);
					x += dirX[d];
					y += dirY[d];
				}
			}
			continue;
		}
		int dirs = pieceDirs[piece];
		for (int d = 0; d < 4; d++)
		{
			if ((dirs & dirBits[d]) == 0)
				continue;
			int to = stepTo[s][d];
			if ((to != NO_SQUARE) && (board[to] == SQ_EMPTY))
			{
				int crowned = 0;
				if (IsMan(piece) && (SQ_Y(to) == CrownRow(player)))
					crowned = 1;
				Emit(s, to, crowned, 0, 0);
			}
		}
	}
	return genCount;
}

void ApplyTurn(Turn* t)
{
	int piece = board[t->from];
	int taken = t->taken;
	board[t->from] = SQ_EMPTY;
	for (int n = 0; (n < 32) && (taken != 0); n++)
		if ((taken & bitOf[n]) != 0)
		{
			board[darkSquares[n]] = SQ_EMPTY;
			taken = taken ^ bitOf[n];
		}
	if (t->crowned != 0)
		piece = KingOf(piece);
	board[t->to] = piece;
}

void UndoTurn(Turn* t)
{
	int piece = board[t->to];
	int taken = t->taken;
	if (t->crowned != 0)
	{
		if (piece == HUMAN_KING)
			piece = HUMAN_PAWN;
		else
			piece = CPU_PAWN;
	}
	board[t->to] = SQ_EMPTY;
	board[t->from] = piece;
	//what was taken was the other side's
	int pawn = HUMAN_PAWN;
	int king = HUMAN_KING;
	if (pieceOwners[piece] == PLAYER_HUMAN)
	{
		pawn = CPU_PAWN;
		king = CPU_KING;
	}
	for (int n = 0; (n < 32) && (taken != 0); n++)
		if ((taken & bitOf[n]) != 0)
		{
			if ((t->takenKings & bitOf[n]) != 0)
				board[darkSquares[n]] = king;
			else
				board[darkSquares[n]] = pawn;
			taken = taken ^ bitOf[n];
		}
}

// ---------------------------------------------------------------------------
// The squares of a turn, for showing it a take at a time and for the player picking them
// ---------------------------------------------------------------------------

int findPathLen;

//the empty squares a piece can land on or fly over: empty, the square the turn started from (it is left),
//or in Thai draughts the square of a piece it took already (they go at once); left: the pieces not taken yet
bool LandOn(Turn* t, int s, int left)
{
	if ((board[s] == SQ_EMPTY) || (s == t->from))
		return true;
	if (ruleRemoveNow && IS_DARK(SQ_X(s), SQ_Y(s)))
	{
		int bit = bitOf[s >> 1];
		return ((t->taken & bit) != 0) && ((left & bit) == 0);
	}
	return false;
}

//The path of a run of takes, looked for again: takes of only the turn's pieces (the ones already taken
//block) that end where it does with all of them taken. king: whether the piece is a king by now
bool FindPath(Turn* t, int s, int left, int* path, int n, bool king, int player)
{
	path[n] = s;
	if (left == 0)
	{
		if (s != t->to)
			return false;
		findPathLen = n + 1;
		return true;
	}
	if (n >= 14)
		return false;
	for (int d = 0; d < 4; d++)
	{
		int x = SQ_X(s) + dirX[d];
		int y = SQ_Y(s) + dirY[d];
		if (king && ruleFlying)
		{
			while (OnBoard(x, y) && LandOn(t, SQ(x, y), left))
			{
				x += dirX[d];
				y += dirY[d];
			}
		}
		if (!OnBoard(x, y))
			continue;
		int over = SQ(x, y);
		int bit = bitOf[over >> 1];
		if (!IS_DARK(x, y) || ((left & bit) == 0))
			continue;
		x += dirX[d];
		y += dirY[d];
		while (OnBoard(x, y) && LandOn(t, SQ(x, y), left ^ bit))
		{
			int to = SQ(x, y);
			bool k = king;
			if (!k && (ruleCrown == CROWN_GOES_ON_AS_KING) && (SQ_Y(to) == CrownRow(player)))
				k = true;
			if (FindPath(t, to, left ^ bit, path, n + 1, k, player))
				return true;
			if (!(king && ruleFlying) || ruleLandNext)
				break;
			x += dirX[d];
			y += dirY[d];
		}
	}
	return false;
}

//The squares a turn goes through, its first and last included; the number of them
int TurnPath(Turn* t, int* path)
{
	path[0] = t->from;
	path[1] = t->to;
	if (t->taken == 0)
		return 2;
	findPathLen = 2;
	int piece = board[t->from];
	if (!FindPath(t, t->from, t->taken, path, 0, IsKing(piece), pieceOwners[piece]))
	{
		path[0] = t->from;
		path[1] = t->to;
		return 2;
	}
	return findPathLen;
}

int countHuman;
int countCpu;

void CountPieces()
{
	countHuman = 0;
	countCpu = 0;
	for (int n = 0; n < 32; n++)
	{
		int owner = pieceOwners[board[darkSquares[n]]];
		if (owner == PLAYER_HUMAN)
			countHuman++;
		else if (owner == PLAYER_CPU)
			countCpu++;
	}
}

//no pieces left for a side, or one each and neither can take (the Playdate version's GameEnded), for
//a board with this many pieces on each side
bool GameEndedWith(int human, int cpu)
{
	if ((human == 0) || (cpu == 0))
		return true;
	//in giveaway one piece each goes on: each wants to lose it
	if (ruleGiveaway)
		return false;
	return (human == 1) && (cpu == 1) && !PlayerCanTake(PLAYER_HUMAN) && !PlayerCanTake(PLAYER_CPU);
}

bool GameEnded()
{
	CountPieces();
	return GameEndedWith(countHuman, countCpu);
}

#endif
