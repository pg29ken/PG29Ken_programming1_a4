#pragma once

#include "Utils.h"
#include "Dice.h"

class BackAlleyGame {
	//Constructors & Destructors
public:
	BackAlleyGame();
	~BackAlleyGame() {};

	//Private Variables
private:
	int mMoney;
	String mDealerName;
	int mSpecificBet;
	BetType mCurrentBet;

	//Public Functions
public:
	//Getters Setters
	
	// mMoney
	int GetMoney();
	void SetMoney(int newTotal);
	void AddMoney(int moneyToAdd);
	void SubtractMoney(int moneyToSubtract);

	// mDealerName
	String GetDealerName();
	void SetDealerName(String newDealerName);

	//mSpecificBet
	void SetSpecificBet(int bettingOn);
	int GetSpecificBet();

	// mCurrentBet
	BetType GetCurrentBet();
	void SetCurrentBet(BetType NewCurrentBet);

	// Public Members

	Dice playerDice;
};