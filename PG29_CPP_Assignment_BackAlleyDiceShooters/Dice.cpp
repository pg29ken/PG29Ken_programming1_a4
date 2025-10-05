#pragma once

#include "Dice.h"
#include <cstdlib>

Dice::Dice()
{
	Roll(); // Rolls on instantiate so dice and total never have uninitialized values
}

int Dice::GetTotal()
{
	return total;
}

int Dice::GetDice1()
{
	return dice1;
}

int Dice::GetDice2()
{
	return dice2;
}

int Dice::GetDice3()
{
	return dice3;
}

void Dice::Roll()
{ // Set all dice to a random value from 1-6
	dice1 = rand() % 6 + 1;
	dice2 = rand() % 6 + 1;
	dice3 = rand() % 6 + 1;
	total = dice1 + dice2 + dice3;
}
