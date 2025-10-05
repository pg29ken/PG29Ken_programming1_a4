#pragma once

#include "BackAlleyGame.h"

BackAlleyGame::BackAlleyGame()
{
    mMoney = 200;
    mSpecificBet = 0;
}

int BackAlleyGame::GetMoney()
{
    return mMoney;
}

void BackAlleyGame::SetMoney(int newTotal)
{
    mMoney = newTotal;
}

void BackAlleyGame::AddMoney(int moneyToAdd)
{
    mMoney += moneyToAdd;
}

void BackAlleyGame::SubtractMoney(int moneyToSubtract)
{
    mMoney -= moneyToSubtract;
}

String BackAlleyGame::GetDealerName()
{
    return mDealerName;
}

void BackAlleyGame::SetDealerName(String newDealerName)
{
    mDealerName = newDealerName;
}

void BackAlleyGame::SetSpecificBet(int bettingOn)
{
    mSpecificBet = bettingOn;
}

int BackAlleyGame::GetSpecificBet()
{
    return mSpecificBet;
}

BetType BackAlleyGame::GetCurrentBet()
{
    return mCurrentBet;
}

void BackAlleyGame::SetCurrentBet(BetType NewCurrentBet)
{
    mCurrentBet = NewCurrentBet;
}
