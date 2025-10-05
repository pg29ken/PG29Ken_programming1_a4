#pragma once

#include <iostream>
#include <string>

#define p(x) std::cout << x 
#define pln(x) std::cout << x << std::endl
#define pempty(x) std::cout << std::endl
#define String std::string 
#define get(x) std::cin >> x 
#define getline(x) std::getline(std::cin, x) 

enum BetType {
	BIG,
	SMALL,
	ODD,
	EVEN,
	SPECIFICTRIPLES,
	SPECIFICDOUBLES,
	ANYTRIPLES,
	FOURSEVENTEEN,
	FIVESIXTEEN,
	SIXFIFTEEN,
	SEVENFOURTEEN,
	EIGHTTHIRTEEN,
	NINETWELVE,
	TENELEVEN
};

enum GameState {
	PLAYING,
	WIN,
	LOSE
};
