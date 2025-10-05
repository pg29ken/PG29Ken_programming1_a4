#pragma once

#include "Bet.h"
#include <stdlib.h>
#include "Display.h";


void Bet::CalcBet(BackAlleyGame& game, int& wager)
{
	int multiplier = 1;
	// Figure out an efficient way to check the statements to determine logic for bets
	if (game.GetCurrentBet() != BetType::SPECIFICTRIPLES && game.GetCurrentBet() != BetType::SPECIFICDOUBLES && game.GetCurrentBet() != BetType::ANYTRIPLES)
	{
		if (TotalBasedBet(game, wager, multiplier))
		{
			pln("Winning!");
			goto WinBet;
		}
		else
		{
			pln("Losing!");
			goto LoseBet;
		}
	}
	else
	{
		if (DiceBasedBet(game, wager, multiplier))
		{
			goto WinBet;
		}
		else goto LoseBet;
	}

	// Keeping these as labels instead of functions to use local variable 'multiplier' which doesn't need to exist outside of bet calculations
WinBet:
	game.AddMoney(wager * multiplier);
	//system("cls");
	Display::MainHUD(game);

	p("You won $" << wager * multiplier << "!");
	return;

LoseBet:
	game.SubtractMoney(wager);
	//system("cls");
	Display::MainHUD(game);
	p("You lost $" << wager << "!");
	return;
}

bool Bet::TotalBasedBet(BackAlleyGame& game, int& wager, int& multiplier)
{
	if (CheckTriples(game)) return false; // Exit on triples
	// Checks Wins for BIG SMALL ODD EVEN THREEDICETOTAL
	// using returns instead of breaks because its redundant to check the rest of the function if its game.GetCurrentBet() condition is false
	switch (game.GetCurrentBet())
	{
	case BetType::BIG:
		if (game.playerDice.GetTotal() >= 11)
		{
			return true;
		}
		return false;
	case BetType::SMALL:
		if (game.playerDice.GetTotal() <= 10) return true;
		return false;
		break;
	case BetType::ODD:
		if (game.playerDice.GetTotal() % 2 != 0) return true;
		return false;
		break;
	case BetType::EVEN:
		if (game.playerDice.GetTotal() % 2 == 0) return true;
		return false;
		break;
	case BetType::FOURSEVENTEEN:
		if (game.playerDice.GetTotal() == 4 || game.playerDice.GetTotal() == 17) return true;
		multiplier = 60;
		return false;
		break;
	case BetType::FIVESIXTEEN:
		if (game.playerDice.GetTotal() == 5 || game.playerDice.GetTotal() == 16) return true;
		multiplier = 30;
		return false;
		break;
	case BetType::SIXFIFTEEN:
		if (game.playerDice.GetTotal() == 6 || game.playerDice.GetTotal() == 15) return true;
		multiplier = 18;
		return false;
		break;
	case BetType::SEVENFOURTEEN:
		if (game.playerDice.GetTotal() == 7 || game.playerDice.GetTotal() == 14) return true;
		multiplier = 12;
		return false;
		break;
	case BetType::EIGHTTHIRTEEN:
		if (game.playerDice.GetTotal() == 8 || game.playerDice.GetTotal() == 13) return true;
		multiplier = 8;
		return false;
		break;
	case BetType::NINETWELVE:
		if (game.playerDice.GetTotal() == 9 || game.playerDice.GetTotal() == 12) return true;
		multiplier = 7;
		return false;
		break;
	case BetType::TENELEVEN:
		if (game.playerDice.GetTotal() == 10 || game.playerDice.GetTotal() == 11) return true;
		multiplier = 6;
		return false;
		break;
	}
	return false;
}

bool Bet::DiceBasedBet(BackAlleyGame& game, int& wager, int& multiplier)
{
	switch (game.GetCurrentBet())
	{
	case BetType::ANYTRIPLES:
		if (CheckTriples(game))
		{
			multiplier = 30;
			return true;
		}
		return false;
	case BetType::SPECIFICTRIPLES:
		if (CheckTriples(game)) // Checks if dice are triples
		{
			if (game.playerDice.GetDice1() == game.GetSpecificBet()) // Only Checks one dice because triples have been confirmed already
			{
				multiplier = 180;
				return true;
			}
		}
		return false;
	case BetType::SPECIFICDOUBLES:
		if (!CheckTriples(game) && CheckDoubles(game))
		{
			multiplier = 10;
			return true;
		}
		return false;

	}
	return false;
}

bool Bet::CheckDoubles(BackAlleyGame& game)
{
	if (game.playerDice.GetDice1() == game.playerDice.GetDice2() && game.playerDice.GetDice1() == game.GetSpecificBet()) return true;
	if (game.playerDice.GetDice1() == game.playerDice.GetDice3() && game.playerDice.GetDice1() == game.GetSpecificBet()) return true;
	if (game.playerDice.GetDice2() == game.playerDice.GetDice3() && game.playerDice.GetDice2() == game.GetSpecificBet()) return true;
	return false;
}

bool Bet::CheckTriples(BackAlleyGame& game)
{
	return (game.playerDice.GetDice1() == game.playerDice.GetDice2() && game.playerDice.GetDice1() == game.playerDice.GetDice3());
}