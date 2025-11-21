#include "io.h"

#include <iostream>

int ReadNumber()
{
	std::cout << "Enter a number: " << '\n';
	int number;
	std::cin >> number;
	return number;
}

void WriteAnswer(int input)
{
	std::cout << "The answer is: " << input << '\n';
}