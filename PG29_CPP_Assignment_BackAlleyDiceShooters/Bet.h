#pragma once

#include "Utils.h"
#include "BackAlleyGame.h"
#include "Display.h";

// Looked at Stack Overflow and it suggested that namespaces are better than using a class with static functions
namespace Bet {
	void CalcBet(BackAlleyGame& game, int& wager);
	bool TotalBasedBet(BackAlleyGame& game,  int& wager, int& multiplier);
	bool DiceBasedBet(BackAlleyGame& game,  int& wager, int& multiplier);
	bool CheckDoubles(BackAlleyGame& game);
	bool CheckTriples(BackAlleyGame& game);
};