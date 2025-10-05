// Copyright @ Ken Arigo - VFS 2025-2026


// Most Recent: Bet.h and Bet.cpp -> figuring out efficient logic to solve betting win lose logic

#include "Utils.h"
#include "Dice.h"
#include "Bet.h"
#include "BackAlleyGame.h"
#include "Display.h";
#include <stdlib.h>

String currencySign = "$";
String dealerName = "Rowan Atkinson";
String dummy;

static void BackAlleyEncounter()
{
	system("cls");
	pln("You're walking down a dark alley...");
	pln("");
	pln("You: Are you sure this is the right place?");
	pln("Friend: Of course, I told you I was here last week! I made a fortune off this place.");
	pln("You: Is the guy sketchy? There's no way someone's just out here offering thousands off a Back Alley Gambling Ring");
	pln("Friend: You'll never believe who it is.");
	pln("You: You mean I know him?");
	pln("Friend: ...");
	pln("");
	p("Press Enter to walk around the corner");
	getline(dummy);
	system("cls");
	pln("You walk around the corner to see an English man in a brown suit..");
	pln("He turns around... is that... Mr. Bean!?");
	p("Press Enter to continue");
	getline(dummy);
	pln("He gestures to 3 crates laid out. 2 to sit on, one with three dice laying atop it.");
	p("Press Enter to see the rules");
	getline(dummy);
	pln("");
	Display::Rules();
	getline(dummy);
	pln("He gives you a devious and overly animatic smile as you both sit down to play...");
	getline(dummy);
}

int main() 
{
Start:
	BackAlleyEncounter();
	BackAlleyGame* newGame = new BackAlleyGame();
	String input;
	int inputInt;
	String line;
	int wager;
	String wagerS;
	GameState gameState = PLAYING;
	String endGameMessage;
	String throwAway;
	// Display Options
DisplayOptions:
	system("cls");
	Display::MainHUD(*newGame);
	Display::Options();
	// Choose Bet Type or Leave the Game
	p("Which Bet would you like to try?: ");
	getline(input);
	pln("");
	try 
	{
		// Error handling checks to make sure the input is an Int from 1-6
		inputInt = std::stoi(input);
		if (inputInt < 1 || inputInt > 6) throw 505;
		
	}
	catch(...)
	{
		p("That's not one of the options! Press Enter to try again");
		getline(dummy); // Just reads enter
		goto DisplayOptions;
	}

	switch (inputInt)
	{
	case 1: // BIG
		newGame->SetCurrentBet(BIG);
		break;
	case 2: // SMALL
		newGame->SetCurrentBet(SMALL);
		break;
	case 3: // ODD
		newGame->SetCurrentBet(ODD);
		break;
	case 4: // EVEN
		newGame->SetCurrentBet(EVEN);
		break;
	case 5: // DOUBLES
		input = "";
		inputInt = 0;
	OptionsDoubles:
		
		system("cls");
		Display::MainHUD(*newGame);
		Display::OptionsDoubles();

		p("Which doubles would you like to bet on?: ");
		getline(input);
		try
		{
			inputInt = std::stoi(input);
			if (inputInt < 1 || inputInt > 6) throw;
		}
		catch (...)
		{
			pln("That's not one of the options! Press Enter to try again");
			getline(dummy); // Just reads enter
			goto OptionsDoubles;
		}

		newGame->SetSpecificBet(inputInt);
		newGame->SetCurrentBet(SPECIFICDOUBLES);

		break;
	case 6: // TRIPLES
		input = "";
		inputInt = 0;
	OptionsTriples:
		system("cls");
		Display::MainHUD(*newGame);
		Display::OptionsTriples();

		p("Which triples would you like to bet on?: ");
		getline(input);
		try
		{
			inputInt = std::stoi(input);
			if (inputInt < 1 || inputInt > 7) throw;
		}
		catch(...)
		{
			pln("That's not one of the options! Press Enter to try again");
			getline(dummy); // Just reads enter
			goto OptionsTriples;
		}

		newGame->SetSpecificBet(inputInt);
		newGame->SetCurrentBet(SPECIFICTRIPLES);

		break;
	case 7: // SPECIFIC TOTAL
		input = "";
		inputInt = 0;
	OptionsSpecificTotal:
		system("cls");
		Display::MainHUD(*newGame);
		Display::OptionsSpecificTotals();

		p("Which Total would you like to bet on?: ");
		getline(input);
		try
		{
			inputInt = std::stoi(input);
			if (inputInt < 1 || inputInt > 8) throw;
		}
		catch (...)
		{
			pln("That's not one of the options! Press Enter to try again");
			getline(dummy); // Just reads enter
			goto OptionsSpecificTotal;
		}

		switch (inputInt)
		{
		case 1:
			newGame->SetCurrentBet(FOURSEVENTEEN);
			break;
		case 2:
			newGame->SetCurrentBet(FIVESIXTEEN);
			break;
		case 3:
			newGame->SetCurrentBet(SIXFIFTEEN);
			break;
		case 4:
			newGame->SetCurrentBet(SEVENFOURTEEN);
			break;
		case 5:
			newGame->SetCurrentBet(EIGHTTHIRTEEN);
			break;
		case 6:
			newGame->SetCurrentBet(NINETWELVE);
			break;
		case 7:
			newGame->SetCurrentBet(TENELEVEN);
			break;
		case 8:
			newGame->SetCurrentBet(ANYTRIPLES);
			break;
		}

		break;
	}

	// Choose amount to Bet
Betting:
	system("cls");
	Display::MainHUD;
	pln("Betting on: " << newGame->GetCurrentBet());
	p("How much would you like to bet?: ");
	getline(wagerS);

	try
	{
		wager = std::stoi(wagerS);
		if (wager > newGame->GetMoney()) throw;
	}
	catch (...)
	{
		pln("Entered bet is more than your balance or an invalid input. Press Enter to try again.");
		getline(dummy); // Just reads enter
		goto Betting;
	}
	
	// Roll Dice and resolve the bet, show to the player
	newGame->playerDice.Roll();
	Bet::CalcBet(*newGame, wager);
	getline(dummy);
	
	// Check for game over conditions (money < 0 or money > 100000)
	if (newGame->GetMoney() <= 0)
	{
		gameState = LOSE;
		endGameMessage = "You've lost all your money!";
	}
	else if (newGame->GetMoney() > 100000)
	{
		gameState = WIN;
		endGameMessage = "You've won with over $100000!";
	}
	// Start the next round if there's no game over condition
	if (gameState == PLAYING) goto DisplayOptions;
	else
	{
	GameComplete:
		system("cls");
		Display::MainHUD;
		p(endGameMessage << "Would you like to play again? (Y/N): ");
		getline(input);
		if (input == "y" || input == "Y") goto Restart;
		else if (input == "n" || input == "N") goto End;
		else 
		{
			pln("Please respond with Y or N! Press enter to try again.");
			getline(dummy);
			goto GameComplete;
		}
	}
Restart:
	delete newGame;
	goto Start;
End:
	system("cls");
	pln("Thanks for playing! :)");
	getline(dummy);
} 

