#ifndef AI_H
#define AI_H

#include "misc.h"
#include "time.h"
#include "board.h"

// ===========================================================================
// The computer player, the Playdate version's (ccomputerai.cpp): minimax with alpha-beta, the
// difficulty being how many turns it looks ahead after its own (1 to 4), and the same board value: the
// pieces and kings each side has, how far the pieces got and where the kings stand, and, with the jump
// heuristic, how many pieces of each side can take or move.
//
// Past its depth it follows the takes there are to make (up to CAPTURE_PLIES further), so it does not
// walk into an exchange just beyond what it sees; of the equally good turns it picks one at random; and
// when it is ahead it does not go back to a position the game has had.
//
// The Playdate version builds its lists of turns in vectors. Here every list goes onto one stack of turns
// asked for once. The Playdate version thinks one of its own possible turns through a frame; here it
// thinks as long as the frame has time for, stops in the middle of a turn when it has to and goes on the
// next frame, so the game never stops answering the buttons or drawing, however long it thinks
// ===========================================================================

#define VALUE_MIN -2147483647
#define VALUE_MAX 2147483647

//every list of turns of the search, one after the other, and its own turns
#define STACK_TURNS 800
#define ROOT_TURNS 128

Turn* aiStack = NULL;
Turn* rootTurns = NULL;
int stackTop = 0;
int rootCount = 0;
int rootNext = 0;
int bestValue = 0;
int bestIndex = -1;
int searchDepth = 3;
bool useJumps = false;
//the pieces each side has on the board being searched, kept up to date as turns are tried and taken back
int humanLeft = 0;
int cpuLeft = 0;

//how far a king is from the middle: worth most there
int[64] kingPlace;
//how far a piece of each side got
int[64] cpuPawnPlace;
int[64] humanPawnPlace;

void AiMakeTables()
{
	for (int s = 0; s < 64; s++)
	{
		int x = SQ_X(s);
		int y = SQ_Y(s);
		int k;
		if ((y >= 3) && (y <= 4))
		{
			if ((x <= 1) || (x >= 6))
				k = 3;
			else
				k = 4;
		}
		else if (y < 3)
			k = y;
		else
			k = 7 - y;
		kingPlace[s] = k;
		cpuPawnPlace[s] = y;
		humanPawnPlace[s] = 7 - y;
	}
}

//The board's value, good for the computer high: the Playdate version's EvaluateBord (the pieces and
//kings, how far the men got, where the kings stand and, with the jump heuristic, how many pieces of each
//side can take or move), with what this version adds: men still guarding their own back row, trading
//down when ahead, and in an ending the kings of the side that is ahead closing in on the other side's
//pieces, so it hunts them down rather than going back and forth
int[12] evalCpuSquares;
int[12] evalHumanSquares;

//how far apart two squares are, in king steps
int Distance(int a, int b)
{
	int dx = abs(SQ_X(a) - SQ_X(b));
	int dy = abs(SQ_Y(a) - SQ_Y(b));
	if (dx > dy)
		return dx;
	return dy;
}

//how close a king is to the nearest of some pieces (high is close)
int Closeness(int king, int* squares, int count)
{
	int best = 14;
	for (int i = 0; i < count; i++)
	{
		int d = Distance(king, squares[i]);
		if (d < best)
			best = d;
	}
	return 14 - best;
}

int Evaluate()
{
	int value = 0;
	int humanPawns = 0;
	int humanKings = 0;
	int cpuPawns = 0;
	int cpuKings = 0;
	int humanJumps = 0;
	int humanMoves = 0;
	int cpuJumps = 0;
	int cpuMoves = 0;
	int nCpu = 0;
	int nHuman = 0;
	for (int n = 0; n < 32; n++)
	{
		int s = darkSquares[n];
		int p = board[s];
		if (p == SQ_EMPTY)
			continue;
		if (p == HUMAN_PAWN)
		{
			humanPawns++;
			value -= humanPawnPlace[s];
			//guarding the back row
			if (SQ_Y(s) == 7)
				value -= 4;
		}
		else if (p == HUMAN_KING)
		{
			humanKings++;
			value -= kingPlace[s];
		}
		else if (p == CPU_PAWN)
		{
			cpuPawns++;
			value += cpuPawnPlace[s];
			if (SQ_Y(s) == 0)
				value += 4;
		}
		else
		{
			cpuKings++;
			value += kingPlace[s];
		}
		if (pieceOwners[p] == PLAYER_CPU)
		{
			if (nCpu < 12)
			{
				evalCpuSquares[nCpu] = s;
				nCpu++;
			}
		}
		else if (nHuman < 12)
		{
			evalHumanSquares[nHuman] = s;
			nHuman++;
		}
		if (useJumps)
		{
			if (SquareCanJump(s))
			{
				if (pieceOwners[p] == PLAYER_HUMAN)
					humanJumps++;
				else
					cpuJumps++;
			}
			else if (SquareCanMove(s))
			{
				if (pieceOwners[p] == PLAYER_HUMAN)
					humanMoves++;
				else
					cpuMoves++;
			}
		}
	}
	//a king that flies is worth three men, one that does not two
	int kingValue = 80;
	if (ruleFlying)
		kingValue = 120;
	value += (cpuPawns - humanPawns) * 40 + (cpuKings - humanKings) * kingValue;
	if (useJumps)
	{
		if (humanJumps > 0)
			value -= humanJumps * 3;
		else
			value -= humanMoves;
		if (cpuJumps > 0)
			value += cpuJumps * 3;
		else
			value += cpuMoves;
	}
	//the side that is ahead trades down, and in an ending its kings go after the other side's pieces
	int material = (cpuPawns * 2 + cpuKings * 3) - (humanPawns * 2 + humanKings * 3);
	int total = cpuPawns + cpuKings + humanPawns + humanKings;
	if (material > 0)
		value += (24 - total) * 3;
	else if (material < 0)
		value -= (24 - total) * 3;
	//giveaway: the other way round, losing pieces is good
	if (ruleGiveaway)
		return -value;
	if (total <= 10)
	{
		for (int i = 0; i < nCpu; i++)
			if ((material > 0) && IsKing(board[evalCpuSquares[i]]))
				value += Closeness(evalCpuSquares[i], evalHumanSquares, nHuman) * 2;
		for (int i = 0; i < nHuman; i++)
			if ((material < 0) && IsKing(board[evalHumanSquares[i]]))
				value -= Closeness(evalHumanSquares[i], evalCpuSquares, nCpu) * 2;
	}
	return value;
}


//The search, as the Playdate version's Max and Min but without calling itself: every position being
//looked at keeps its own entry in these, so the search can stop when the frame's time is used up and go
//on where it was the next frame. depth is what is left to look ahead, the turns its list on the stack of
//turns from base, count of them, the one being tried and the pieces it took, alpha and beta as usual, and
//whose turn it is
#define MAX_PLY 16
int[MAX_PLY] nodeBase;
int[MAX_PLY] nodeCount;
int[MAX_PLY] nodeNext;
int[MAX_PLY] nodeTaken;
int[MAX_PLY] nodeAlpha;
int[MAX_PLY] nodeBeta;
int[MAX_PLY] nodeDepth;
int[MAX_PLY] nodeCpu;
int nodeTop = -1;
//the value of a position worked out at once, without an entry of its own
int leafValue = 0;
//the value of the computer's turn being thought through, when it is known
int rootValue = 0;
bool rootRunning = false;

//Starts looking at the position on the board: true when it has turns to think through (it gets an
//entry), false when its value is known at once (leafValue)
//how many moves further than its depth the search follows a run of takes
#define CAPTURE_PLIES 6

bool OpenNode(int depth, int alpha, int beta, bool cpu)
{
	if (GameEndedWith(humanLeft, cpuLeft))
	{
		leafValue = Evaluate();
		return false;
	}
	int base = stackTop;
	int player = PLAYER_HUMAN;
	if (cpu)
		player = PLAYER_CPU;
	//Past its depth the search goes on while the side to move has a take to make (it has to make it), so
	//it never judges a board in the middle of an exchange
	if ((depth <= 0) && ((depth <= -CAPTURE_PLIES) || !PlayerCanTake(player)))
	{
		leafValue = Evaluate();
		return false;
	}
	int n = GenerateTurns(player, &aiStack[base], STACK_TURNS - base);
	if (n == 0)
	{
		leafValue = Evaluate();
		return false;
	}
	stackTop = base + n;
	nodeTop++;
	nodeBase[nodeTop] = base;
	nodeCount[nodeTop] = n;
	nodeNext[nodeTop] = 0;
	nodeAlpha[nodeTop] = alpha;
	nodeBeta[nodeTop] = beta;
	nodeDepth[nodeTop] = depth;
	nodeCpu[nodeTop] = cpu;
	return true;
}

void ChildDone(int v);

//the position on top is done, worth v: back to the one before it
void CloseNode(int v)
{
	stackTop = nodeBase[nodeTop];
	nodeTop--;
	if (nodeTop < 0)
	{
		rootValue = v;
		rootRunning = false;
		return;
	}
	ChildDone(v);
}

//The turn the position on top was trying is worth v: taken back, and alpha or beta moved. When the
//rest of its turns can not change its value it is done
void ChildDone(int v)
{
	int k = nodeTop;
	UndoTurn(&aiStack[nodeBase[k] + nodeNext[k]]);
	if (nodeCpu[k])
	{
		humanLeft += nodeTaken[k];
		if (v > nodeAlpha[k])
			nodeAlpha[k] = v;
		if (nodeAlpha[k] > nodeBeta[k])
		{
			CloseNode(nodeBeta[k]);
			return;
		}
	}
	else
	{
		cpuLeft += nodeTaken[k];
		if (v < nodeBeta[k])
			nodeBeta[k] = v;
		if (nodeBeta[k] < nodeAlpha[k])
		{
			CloseNode(nodeAlpha[k]);
			return;
		}
	}
	nodeNext[k]++;
}

//the search goes on until it is done (true) or the frame has this many cycles left
#define AI_CYCLES_PER_FRAME 190000

//How long it may think, in frames (AiStep is called once a frame). It looks at its turns 1 turn deep,
//then 2, and so on up to its difficulty's depth (iterative deepening), the best of each round looked at
//first in the next; after AI_DEEPEN_FRAMES (a fifth of AI_HARD_FRAMES: a round takes several times as long
//as the one before, so one that would not end in time is not started) it starts no new round, and after
//AI_HARD_FRAMES it gives the round it is in up and plays what the last whole round found
#define AI_DEEPEN_FRAMES (AI_HARD_FRAMES / 5)
#define AI_HARD_FRAMES 480
int aiFrames = 0;
bool aiGiveUp = false;

//Takes back every turn the search has on the board, giving the turn of its own being looked at up
void AbandonSearch()
{
	for (int k = nodeTop - 1; k >= 0; k--)
		UndoTurn(&aiStack[nodeBase[k] + nodeNext[k]]);
	nodeTop = -1;
	stackTop = 0;
	rootRunning = false;
}

bool RunSearch()
{
	while (rootRunning)
	{
		if (aiFrames > AI_HARD_FRAMES)
		{
			AbandonSearch();
			aiGiveUp = true;
			return true;
		}
		if (get_cycle_counter() > AI_CYCLES_PER_FRAME)
			return false;
		int k = nodeTop;
		if (nodeNext[k] >= nodeCount[k])
		{
			//every turn tried: the best the side to move can get
			if (nodeCpu[k])
				CloseNode(nodeAlpha[k]);
			else
				CloseNode(nodeBeta[k]);
			continue;
		}
		Turn* t = &aiStack[nodeBase[k] + nodeNext[k]];
		int taken = BitCount(t->taken);
		nodeTaken[k] = taken;
		ApplyTurn(t);
		if (nodeCpu[k])
			humanLeft -= taken;
		else
			cpuLeft -= taken;
		if (!OpenNode(nodeDepth[k] - 1, nodeAlpha[k], nodeBeta[k], !nodeCpu[k]))
			ChildDone(leafValue);
	}
	return true;
}

//The board as it was when the computer started thinking: the search tries its turns on the board
//itself and can stop in the middle of a frame, so this is what is drawn while it thinks
int[64] shownBoard;

// ---------------------------------------------------------------------------
// The positions of the game so far, for not going round in circles: after every turn the board's hash
// is kept, and when it is ahead the computer does not go back to a position it has seen
// ---------------------------------------------------------------------------

#define HISTORY_SIZE 400
int[HISTORY_SIZE] historyHash;
int historyCount = 0;

int BoardHash()
{
	int h = 0;
	for (int n = 0; n < 32; n++)
		h = h * 7 + board[darkSquares[n]] + 1;
	return h;
}

void ResetHistory()
{
	historyCount = 0;
}

void AddHistory()
{
	if (historyCount >= HISTORY_SIZE)
	{
		for (int i = 0; i < HISTORY_SIZE - 100; i++)
			historyHash[i] = historyHash[i + 100];
		historyCount = HISTORY_SIZE - 100;
	}
	historyHash[historyCount] = BoardHash();
	historyCount++;
}

int TimesSeen(int h)
{
	int n = 0;
	for (int i = 0; i < historyCount; i++)
		if (historyHash[i] == h)
			n++;
	return n;
}

//the value every one of its own turns got in the round being thought, and in the last whole round (to
//pick between the equally good ones), the best of that round and how deep it was
int[ROOT_TURNS] rootValues;
int[ROOT_TURNS] doneValues;
int doneBest = 0;
int doneDepth = 0;
int roundDepth = 1;

//a new round: every turn of its own to look at again, one turn deeper
void StartRound(int depth)
{
	roundDepth = depth;
	rootNext = 0;
	rootRunning = false;
	nodeTop = -1;
	bestIndex = -1;
	bestValue = VALUE_MIN;
	for (int i = 0; i < rootCount; i++)
		rootValues[i] = VALUE_MIN;
}

//A round is done: its values kept, and its best turn put first, to be looked at first in the next
void EndRound()
{
	if (bestIndex > 0)
	{
		Turn t = rootTurns[bestIndex];
		int v = rootValues[bestIndex];
		for (int i = bestIndex; i > 0; i--)
		{
			rootTurns[i] = rootTurns[i - 1];
			rootValues[i] = rootValues[i - 1];
		}
		rootTurns[0] = t;
		rootValues[0] = v;
		bestIndex = 0;
	}
	for (int i = 0; i < rootCount; i++)
		doneValues[i] = rootValues[i];
	doneBest = bestValue;
	doneDepth = roundDepth;
}

//thinking about its turn on the board as it is
void AiStart(int depth, bool jumpHeuristic)
{
	memcpy(shownBoard, board, 64);
	if (aiStack == NULL)
	{
		aiStack = malloc(sizeof(Turn) * (STACK_TURNS + ROOT_TURNS));
		rootTurns = &aiStack[STACK_TURNS];
		AiMakeTables();
	}
	searchDepth = depth;
	useJumps = jumpHeuristic;
	stackTop = 0;
	rootCount = GenerateTurns(PLAYER_CPU, rootTurns, ROOT_TURNS);
	aiFrames = 0;
	aiGiveUp = false;
	doneDepth = 0;
	StartRound(1);
}

//Thinks on, as much as fits in what is left of the frame. True when it is done: then AiResult says
//whether it had a turn to make, and which
bool AiStep()
{
	aiFrames++;
	while (!aiGiveUp)
	{
		if (rootNext >= rootCount)
		{
			//a round done: another, deeper, while there is time for it
			EndRound();
			if ((roundDepth >= searchDepth) || (aiFrames > AI_DEEPEN_FRAMES) || (rootCount <= 1))
				return true;
			StartRound(roundDepth + 1);
		}
		Turn* t = &rootTurns[rootNext];
		if (!rootRunning)
		{
			if (get_cycle_counter() > AI_CYCLES_PER_FRAME)
				return false;
			CountPieces();
			humanLeft = countHuman;
			cpuLeft = countCpu;
			ApplyTurn(t);
			humanLeft -= BitCount(t->taken);
			//The best so far (one below it) as the floor of the search: a turn that can not reach it is
			//given up as soon as that is certain, and a turn as good as the best gets its true value, to
			//pick between the equally good ones
			int lowest = VALUE_MIN;
			if (bestIndex >= 0)
				lowest = bestValue - 1;
			nodeTop = -1;
			rootRunning = OpenNode(roundDepth, lowest, VALUE_MAX, false);
			if (!rootRunning)
				rootValue = leafValue;
		}
		if (!RunSearch())
			return false;
		if (aiGiveUp)
		{
			//the round given up: the turn being looked at taken back, and the last whole round's best
			//played (the first turn when not even the first round is done)
			UndoTurn(t);
			if (doneDepth == 0)
			{
				for (int i = 0; i < rootCount; i++)
					doneValues[i] = VALUE_MIN;
				doneValues[0] = 0;
				doneBest = 0;
			}
			return true;
		}
		//ahead, it does not go back to a position the game has had
		int seen = TimesSeen(BoardHash());
		if ((seen > 0) && (Evaluate() > 0))
			rootValue -= 40 * seen;
		UndoTurn(t);
		rootValues[rootNext] = rootValue;
		if ((bestIndex < 0) || (rootValue > bestValue))
		{
			bestValue = rootValue;
			bestIndex = rootNext;
		}
		rootNext++;
	}
	return true;
}

//The turn picked: one of the best of the last whole round, at random, so it does not play the same game
//every time
bool AiResult(Turn* best)
{
	if (rootCount == 0)
		return false;
	int count = 0;
	for (int i = 0; i < rootCount; i++)
		if (doneValues[i] == doneBest)
			count++;
	if (count == 0)
	{
		*best = rootTurns[0];
		return true;
	}
	int pick = rand() % count;
	for (int i = 0; i < rootCount; i++)
		if (doneValues[i] == doneBest)
		{
			if (pick == 0)
			{
				*best = rootTurns[i];
				return true;
			}
			pick--;
		}
	*best = rootTurns[0];
	return true;
}

#endif
