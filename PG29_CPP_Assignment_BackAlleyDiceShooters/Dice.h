#pragma once

#include "Utils.h"

class Dice {

	// Constructor & Destructor
public:
	Dice();
	~Dice() {};

	// Private Members
private:
	int dice1 = 1;
	int dice2 = 1;
	int dice3 = 1;
	int total;

	// Public Functions
public:
	// Getters 
	int GetTotal();
	int GetDice1();
	int GetDice2();
	int GetDice3();

	// Main Funcs
	void Roll(); // Set all dice to random values from 1-6 (inclusive)
};