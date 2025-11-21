#include "IntArray.h"

#include <array>
#include <algorithm>
#include <bitset>
#include <cassert>
#include <cctype>
#include <chrono>
#include <cstdarg>
#include <cstring>
#include <deque>
#include <fstream>
#include <functional>
#include <iostream>
#include <map>
#include <numeric>
#include <queue>
#include <random>
#include <set>
#include <sstream>
#include <stack>
#include <string>
#include <utility>
#include <vector>

int64_t powint(int64_t base, int exp)
{
	assert(exp >= 0 && "Powint: exp parameter has negative value");

	int64_t result = 1;
	while (exp)
	{
		if (exp & 1)
			result *= base;
		exp >>= 1;
		base *= base;
	}

	return result;
}

bool isEven(int num)
{
	return num % 2 == 0;
}

/* Returns true if the difference between a and b is less than absEpsilon, or within relEpsilon percent
of the larger of a and b */
bool approximatelyEqualAbsRel(double a, double b, double absEpsilon, double relEpsilon)
{
	// Check if the numbers are really close -- needed when comparing numbers near zero
	double diff = std::abs(a - b);
	if (diff <= absEpsilon)
		return true;

	// Otherwise fall back to Knuth's algorithm
	return diff <= (std::max(std::abs(a), std::abs(b)) * relEpsilon);
}

// Rotates left the bits by 1
std::bitset<4> rotl(std::bitset<4> bits)
{
	return (bits << 1) | (bits >> 3);
}

// Bitmasks: the i-th element represents the i-th bit
constexpr uint8_t masks[8] = {
	0b0000'0001, 0b0000'0010, 0b0000'0100, 0b0000'1000,
	0b0001'0000, 0b0010'0000, 0b0100'0000, 0b1000'0000
};

void printBitState(uint8_t flags, int index)
{
	std::cout << "bit " << index << " is " << ((flags & masks[index]) ? "on\n" : "off\n");
}

void bitTests()
{
	std::uint8_t flags = 0b0000'0101;

	// Testing a bit
	printBitState(flags, 0);
	printBitState(flags, 1);

	// Setting a bit
	flags |= masks[1]; // turn on bit 1
	printBitState(flags, 1);

	// Setting multiple bits at once
	flags |= (masks[4] | masks[5]);   // turn bits 4 and 5 on at the same time
	printBitState(flags, 4);
	printBitState(flags, 5);

	// Resetting a bit
	flags &= ~masks[2]; // turn off bit 2
	printBitState(flags, 2);

	// Flipping a bit
	flags ^= masks[2];  // flip bit 2
	printBitState(flags, 2);
	flags ^= masks[2];  // flip bit 2
	printBitState(flags, 2);

	// Flip multiple bits simultaneously
	flags ^= (masks[4] | masks[5]);
	printBitState(flags, 4);
	printBitState(flags, 5);
}

void extractRGBA32(uint32_t hex)
{
	constexpr uint32_t redBits = 0xFF00'0000;
	constexpr uint32_t blueBits = 0x00FF'0000;
	constexpr uint32_t greenBits = 0x0000'FF00;
	constexpr uint32_t alphaBits = 0x0000'00FF;

	// Use bitwise AND to isolate red pixels
	// then right shift the value into lower 8 bits
	uint8_t red = static_cast<uint8_t>((hex & redBits) >> 24);
	uint8_t blue = static_cast<uint8_t>((hex & blueBits) >> 16);
	uint8_t green = static_cast<uint8_t>((hex & greenBits) >> 8);
	uint8_t alpha = static_cast<uint8_t>((hex & alphaBits) >> 0);

	std::cout << "Your color contains: \n";
	std::cout << std::hex; // print the following values in hex
	std::cout << static_cast<int>(red) << " red\n";
	std::cout << static_cast<int>(blue) << " blue\n";
	std::cout << static_cast<int>(green) << " green\n";
	std::cout << static_cast<int>(alpha) << " alpha\n";
}

void print()
{
	std::cout << " there\n";
}

namespace foo::goo	// since C++17
{
	void print()
	{
		std::cout << "Hello";
	}

	void printHelloThere()
	{
		print();
		::print();
	}
}

// ===================== //
int partition(std::vector<int>& arr, int left, int right)
{
	// Value that will essentially be the next pivot after partitioning the array
	int temp = arr[left];
	while (left < right)
	{
		// Decrement right until a value that is <= temp is found
		while (left < right && arr[right] > temp)
			--right;

		if (left < right)
		{
			// Values <= temp should be to its left in the array
			arr[left] = arr[right];
			++left;

			// Increment left until a value that is greater than temp is found
			while (left < right && arr[left] <= temp)
				++left;

			if (left < right)
			{
				// Values > temp should be to its right in the array
				arr[right] = arr[left];
				--right;
			}
		}
	}

	// We calculated the index which is in the "middle": only elements <= temp are to its left 
	// and only elements > temp are to its right 
	// (i.e., the array is of the form [ 5, 3, 1, 2, *5*, 6, 8, 10, 7, 6] where idx = 4 in this example)
	int idx = left;
	arr[idx] = temp;
	return idx;
}

void quickSort(std::vector<int>& arr, int left, int right)
{
	std::cout << "quickSort(arr, " << left + 1 << ", " << right + 1 << ")\n";
	int idx = partition(arr, left, right);
	std::cout << "Partition index: " << idx + 1 << '\n';
	if (idx > left + 1)
		quickSort(arr, left, idx - 1);
	if (idx < right - 1)
		quickSort(arr, idx + 1, right);
}

void printVector(const std::vector<int>& vector)
{
	std::cout << "Elements: ";
	for (auto num : vector)
		std::cout << num << ", ";
	std::cout << '\n';
}

int gcd(int num1, int num2)
{
	int remainder = num1 % num2;
	while (remainder != 0)
	{
		num1 = num2;
		num2 = remainder;
		remainder = num1 % num2;
	}
	return num2;
}

struct BSTNode
{
	int value;
	BSTNode* left;
	BSTNode* right;

	BSTNode() = default;
	BSTNode(int val)
		: value(val), left(nullptr), right(nullptr) {}
	BSTNode(int val, BSTNode* left, BSTNode* right)
		: value(val), left(left), right(right) {}
};

void preorder(BSTNode* node)
{
	if (!node)
		return;

	std::cout << node->value << ", ";
	preorder(node->left);
	preorder(node->right);
}

void expOptimized(int base, int exp, int& called)
{
	++called;
	std::cout << "Current exponent: " << exp << '\n';
	if (exp == 1)
		return;

	if (exp % 2 == 0)
		expOptimized(base, exp / 2, called);
	else
		expOptimized(base, (exp - 1) / 2, called);
}

//// Non-constant global variables
//int g_X;                // defines non-initialized global variable (zero initialized by default)
//int g_X{};              // defines explicitly zero-initialized global variable
//int g_X{ 1 };           // defines explicitly initialized global variable
//
//// Const global variables
//const int g_Y;			// error: const variables must be initialized
//const int g_Y = 2;		// defines initialized global constant
//
//// Constexpr global variables
//constexpr int g_Y;		// error: constexpr variables must be initialized
//constexpr int g_Y = 3;	// defines initialized global const
//
//static int g_XX; // non-constant globals have external linkage by default, but can be given internal linkage via the static keyword
//
//const int g_YY = 1;	// internal linkage by default
//constexpr int g_ZZ = 1;	// internal linkage by default

//extern const int g_Y = 3;	// const global with external linkage

// non-constant
int g_x; // variable definition (can have initializer if desired)
extern int g_x; // forward declaration (no initializer)

// constant
extern const int g_y{ 1 }; // variable definition (const requires initializers)
extern const int g_y; // forward declaration (no initializer)

int kthSmallestElement(std::vector<int>& vector, int left, int right, int k)
{
	std::cout << "kthSmallestElement(x, " << left + 1 << ", " << right + 1 << ", " << k << ")\n";
	if (left == right)
		return vector[left];

	int idx = partition(vector, left, right);
	if (k == idx - left + 1)
		return vector[idx];
	else if (k < idx - left + 1)
		return kthSmallestElement(vector, left, idx - 1, k);
	else
		return kthSmallestElement(vector, idx + 1, right, k - (idx - left + 1));
}

/* Abbreviated function template */
consteval auto compileTime(auto value)
{
	return value;
}

constexpr int greater(int x, int y)
{
	return (x > y ? x : y);
}

namespace v1
{
	void doSomething()
	{
		std::cout << "v1\n";
	}
}

//inline namespace v2
//{
//	void doSomething()
//	{
//		std::cout << "v2\n";
//	}
//}

bool passOrFail()
{
	static int s_Counter = 0;
	s_Counter++;

	return s_Counter <= 3;
}

int calculate(int lhs, int rhs, char op)
{
	switch (op)
	{
	case '+':
		return lhs + rhs;
	case '-':
		return lhs - rhs;
	case '*':
		return lhs * rhs;
	case '/':
		return lhs / rhs;
	case '%':
		return lhs % rhs;
	default:
		std::cerr << "Error: invalid operator\n";
		return 0;
	}
}

void ignoreLine()
{
	std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

double getDouble()
{
	while (true)
	{
		std::cout << "Enter a double value: ";
		double x;
		std::cin >> x;

		if (!std::cin)	// has a previous extraction failed?
		{
			// Yep -> handle the failure
			std::cin.clear();	// put us back in 'normal' operation mode
			ignoreLine();	// and remove bad input
		}
		else    // our extraction succeeded
		{
			ignoreLine();
			return x;
		}
	}
}

char getOperator()
{
	// Loop until user enters a valid input
	while (true)
	{
		std::cout << "Enter one of the following: +, -, *, or /: ";
		char operation;
		std::cin >> operation;

		// Check whether the user entered meaningful input
		switch (operation)
		{
		case '+':
		case '-':
		case '*':
		case '/':
			return operation;	// return it to the caller
		default:	// otherwise tell the user what went wrong
			std::cerr << "Oops, that input is invalid. Please try again.\n";
		}
	}	// and try again
}

void printResult(double x, char operation, double y)
{
	switch (operation)
	{
	case '+':
		std::cout << x << " + " << y << " is " << x + y << '\n';
		break;
	case '-':
		std::cout << x << " - " << y << " is " << x - y << '\n';
		break;
	case '*':
		std::cout << x << " * " << y << " is " << x * y << '\n';
		break;
	case '/':
		std::cout << x << " / " << y << " is " << x / y << '\n';
		break;
	default: // Being robust means handling unexpected parameters as well, even though getOperator() guarantees operation is valid in this particular program
		std::cerr << "Something went wrong: printResult() got an invalid operator.\n";
	}
}

bool isPrime(int x)
{
	// Non-positive numbers or 1 are not prime
	if (x <= 1)
		return false;

	// Only check until the square root of x
	double sqrtX = std::sqrt(x);
	for (int i = 2; i <= sqrtX; i++)
	{
		// A number evenly divides x => not a prime
		if (x % i == 0)
			return false;
	}

	// Didn't find any divisors => prime
	return true;
}

int readGuess(int i)
{
	while (true)
	{
		std::cout << "Guess #" << i << ": ";

		int guess;
		std::cin >> guess;

		// The extraction failed
		if (std::cin.fail())
		{
			std::cin.clear();
			ignoreLine();
			continue;
		}

		// The guess was out of bounds
		if (guess < 1 || guess > 100)
		{
			ignoreLine();
			continue;
		}

		// Handles extraneous inputs, such as '67wqrf'
		ignoreLine();
		return guess;
	}
}

bool hiLoGame(int guesses, int target)
{
	// Loop through the number of guesses
	for (int i = 1; i < guesses; ++i)
	{
		int guess = readGuess(i);

		// Check if the guess is lower or higher than the target
		if (guess < target)
			std::cout << "Your guess is too low.\n";
		else if (guess > target)
			std::cout << "Your guess is too high.\n";
		else
			return true;	// guessed correctly -> won
	}

	return false;
}

bool playAgain()
{
	// Ask the user if they want to play again
	while (true)
	{
		std::cout << "Would you like to play again (y/n)?";
		char option;
		std::cin >> option;

		switch (option)
		{
		case 'y': return true;
		case 'n': return false;
		default:
			ignoreLine();
		}
	}
}

auto max(auto x, auto y)
{
	return (x > y) ? x : y;
}

auto sub(auto x, auto y)
{
	return x - y;
}

void printByValue(std::string val)
{
	std::cout << val << '\n';
}

void printByReference(const std::string& ref)
{
	std::cout << ref << '\n';
}

void printByAddress(const std::string* ptr)
{
	std::cout << *ptr << '\n';
}

void nullify(int*& ptr2)
{
	ptr2 = nullptr;
}

//const std::string& getProgramName()
//{
//	const std::string programName = "Calculator";
//
//	return programName;
//}

//std::string& getRef();

//const std::string& getConstRef();

//std::string* getPtr();

const std::string* const getConstPtr()
{
	const std::string* const ptr = new std::string("sdfasdf");
	return ptr;
}

enum Color
{
	black, // assigned 0
	red, // assigned 1
	blue, // assigned 2
	green, // assigned 3
	white, // assigned 4
	cyan, // assigned 5
	yellow, // assigned 6
	magenta, // assigned 7
};

namespace monster
{
	enum MonsterType : std::uint8_t
	{
		orc,
		goblin,
		troll,
		ogre,
		skeleton,
	};
}

constexpr std::string_view getColor(Color color)
{
	switch (color)
	{
	case black:
		return "black";
	case red:
		return "black";
	case blue:
		return "blue";
	default:
		return "???";
	}
}

enum class Pet
{
	cat,
	dog,
	pig,
	whale,
};

constexpr auto operator+(Pet p) noexcept
{
	return static_cast<std::underlying_type_t<Pet>>(p);
}

enum class Animal
{
	pig,
	chicken,
	goat,
	cat,
	dog,
	duck
};

constexpr std::string_view getAnimalName(Animal animal)
{
	switch (animal)
	{
	case Animal::pig:
		return "pig";
	case Animal::chicken:
		return "chicken";
	case Animal::goat:
		return "goat";
	case Animal::cat:
		return "cat";
	case Animal::dog:
		return "dog";
	case Animal::duck:
		return "duck";

	default:
		return "Error: not an animal.";
	}
}

void printNumberOfLegs(Animal animal)
{
	std::cout << "A " << getAnimalName(animal) << " has ";
	switch (animal)
	{
	case Animal::duck:
	case Animal::chicken:
		std::cout << 2;
		break;

	case Animal::pig:
	case Animal::goat:
	case Animal::cat:
	case Animal::dog:
		std::cout << 4;
		break;

	default:
		std::cout << "Error: not an animal.";
		break;
	}

	std::cout << " legs.\n";
}

struct Employee
{
	int id;
	int age;
	double wage;
};

struct Rectangle
{
	double length;
	double width;
};

void printEmployee(const Employee& employee)
{
	std::cout << "ID:    " << employee.id << '\n';
	std::cout << "Age:   " << employee.age << '\n';
	std::cout << "Wage:  " << employee.wage << '\n';
}

//struct Point3d
//{
//	double x;
//	double y;
//	double z;
//};
//
//Point3d getZeroPoint()
//{
//	return { 0.0, 0.0, 0.0 };
//}

struct Company
{
	int numberOfEmployees;
	Employee CEO;
};

struct Advertising
{
	int adsShown;
	double adsClicked;
	double avgEarningsPerAd;
};

Advertising getAdvertising()
{
	std::cout << "Enter the number of ads shown: ";
	int shown;
	std::cin >> shown;

	std::cout << "Enter the number of ads clicked: ";
	double clicked;
	std::cin >> clicked;

	std::cout << "Enter average earning from each ad clicked: ";
	double earning;
	std::cin >> earning;

	return { shown, clicked, earning };
}

void printAd(const Advertising& ad)
{
	std::cout << "Number of ads shown: " << ad.adsShown << '\n';
	std::cout << "Number of ads clicked: " << ad.adsClicked << '\n';
	std::cout << "Average earning from each ad clicked: " << ad.avgEarningsPerAd << '\n';

	std::cout << "Total earnings: $" << (ad.adsShown * ad.adsClicked / 100 * ad.avgEarningsPerAd) << '\n';
}

struct Fraction
{
	int numerator;
	int denominator;
};

Fraction readFraction()
{
	std::cout << "Enter a value for the numerator: ";
	int num;
	std::cin >> num;

	std::cout << "Enter a value for the denominator: ";
	int den;
	std::cin >> den;

	std::cout << '\n';

	return { num, den };
}

Fraction multiplyFractions(const Fraction& lhs, const Fraction& rhs)
{
	return { lhs.numerator * rhs.numerator, lhs.denominator * rhs.denominator };
}

void printFraction(const Fraction& frac)
{
	std::cout << frac.numerator << "/" << frac.denominator;
}

template<typename T, typename U>
struct Pair
{
	T first;
	U second;
};

template <typename T, typename U>
void print(std::pair<T, U> p)
{
	std::cout << '[' << p.first << ", " << p.second << ']';
}

//template<typename T>
//constexpr T max(Pair<T> p)
//{
//	return (p.first > p.second ? p.first : p.second);
//}

// Implicitly done in C++20
//template<typename T, typename U>
//Pair(T, U) -> Pair<T, U>;

// Different types of monsters
enum class MonsterType
{
	ogre,
	dragon,
	orc,
	giant_spider,
	slime,
};

// Overload the << operator to output the type of a monster
std::ostream& operator<<(std::ostream& os, MonsterType type)
{
	switch (type)
	{
	case MonsterType::ogre:
		os << "Ogre";
		break;
	case MonsterType::dragon:
		os << "Dragon";
		break;
	case MonsterType::orc:
		os << "Orc";
		break;
	case MonsterType::giant_spider:
		os << "Giant Spider";
		break;
	case MonsterType::slime:
		os << "Slime";
		break;
	default:
		os << "???";
		break;
	}

	return os;
}

// Represents a single monster
struct Monster
{
	MonsterType type;
	std::string name;
	int health;
};

// Print a monster's stats
void printMonster(const Monster& monster)
{
	std::cout << "This " << monster.type << " is named " << monster.name << " and has " << monster.health << " health.\n";
}

template <typename T>
struct Triad
{
	T first;
	T second;
	T third;
};

template <typename T>
void print(const Triad<T>& triad)
{
	std::cout << '[' << triad.first << ", " << triad.second << ", " << triad.third << ']';
}

void passValue(int value)
{

}

void passArray(int primes[5])
{
	primes[0] = 11;
	primes[2] = 2;
}

//void printSize(int array[])
//{
//	std::cout << std::size(array) << '\n';	// error
//}

constexpr int daysInYear = 365;

namespace animals
{
	enum Animals
	{
		chicken,
		dog,
		cat,
		elephant,
		duck,
		snake,
		max_animals,
	};
}

std::string_view askForName()
{
	std::cout << "What's your name?\n";

	// USe a std::string, because std::cin needs to modify it
	std::string name;
	std::cin >> name;

	std::string_view view = name;

	std::cout << "Hello " << view << '\n';

	return view;
}

bool isVowel(char ch)
{
	switch (ch)
	{
	case 'A':
	case 'a':
	case 'E':
	case 'e':
	case 'I':
	case 'i':
	case 'O':
	case 'o':
	case 'U':
	case 'u':
		return true;
	default:
		return false;
	}
}

int* findValue(int* begin, int* end, int value)
{
	for (int* i = begin; i != end; ++i)
	{
		if ((*i) == value)
		{
			return i;
		}
	}

	return end;
}

const char* getName()
{
	return "Alex";
}

std::string* readNames(int length)
{
	std::string* names = new std::string[length];
	for (int i = 0; i < length; i++)
	{
		std::cout << "Enter name " << '#' << i + 1 << ": ";
		std::string name;
		std::getline(std::cin >> std::ws, name);

		names[i] = name;
	}

	return names;
}

void printNames(std::string* names, int length)
{
	std::cout << "\nHere is your sorted list: \n";
	for (int i = 0; i < length; i++)
	{
		std::cout << "Name #" << i + 1 << ": " << names[i] << '\n';
	}
}

//int sumArray(const int array[])
//{
//	int sum = 0;
//	for (auto number : array)	// array already decayed to a pointer
//	{
//		sum += number;
//	}
//
//	return sum;
//}

void printLength(const std::array<double, 5>& arr)
{
	std::cout << "length: " << arr.size() << '\n';
}

template <typename T, std::size_t size>
void printArray(const std::array<T, size>& arr)
{
	for (auto element : arr)
		std::cout << element << ' ';
	std::cout << '\n';
}

struct House
{
	int number;
	int stories;
	int roomsPerStory;
};

bool containsNut(std::string_view str)
{
	return (str.find("nut") != std::string_view::npos);
}

void sortCustom(int* begin, int* end, bool (*comparisonFcn)(int, int))
{
	for (auto startElement = begin; startElement != end - 1; ++startElement)
	{
		auto smallestElement = startElement;
		for (auto currentElement = std::next(startElement); currentElement != end; ++currentElement)
		{
			if (comparisonFcn(*currentElement, *smallestElement))
			{
				smallestElement = currentElement;
			}
		}

		std::swap(*startElement, *smallestElement);
	}
}

enum ItemType
{
	health_potion,
	torch,
	arrow,
	max_items
};

using Inventory = std::array<int, ItemType::max_items>;

int countTotalItems(const Inventory& items)
{
	return std::reduce(items.begin(), items.end());
}

struct Student
{
	std::string name{};
	int grade{};
};

std::vector<Student> getStudents()
{
	std::cout << "How many students would you like to enter? ";
	int numStudents;
	std::cin >> numStudents;
	std::vector<Student> students(numStudents);

	for (int i = 0; i < numStudents; i++)
	{
		std::string name;
		std::cin >> name;

		int grade;
		std::cin >> grade;

		students[i] = { name, grade };
	}

	return students;
}

void printStudents(const std::vector<Student>& students)
{
	for (const auto& student : students)
	{
		std::cout << student.name << " got a grade of " << student.grade << '\n';
	}
}

bool compareStudents(const Student& a, const Student& b)
{
	return a.grade > b.grade;
}

void swapInts(int& a, int& b)
{
	int temp = a;
	a = b;
	b = temp;
}

void printCString(const char* string)
{
	while (*string != '\0')
	{
		std::cout << *string;

		++string;
	}
}

/* Constants */
constexpr int g_NumCardsInDeck = 52;

constexpr int g_MaxScore = 21;
constexpr int g_MinDealerScore = 17;

/* Enums */
enum class CardRank
{
	two,
	three,
	four,
	five,
	six,
	seven,
	eight,
	nine,
	ten,
	jack,
	queen,
	king,
	ace,

	num_ranks
};

enum class CardSuit
{
	club,
	diamond,
	heart,
	spade,

	num_suits
};

/* Represents a card in a normal deck. */
struct Card
{
	CardRank rank;
	CardSuit suit;
};

/* Aliases */
using Deck = std::array<Card, g_NumCardsInDeck>;

void printCard(const Card& card)
{
	switch (card.rank)
	{
	case CardRank::two:			std::cout << '2';	break;
	case CardRank::three:		std::cout << '3';	break;
	case CardRank::four:		std::cout << '4';	break;
	case CardRank::five:		std::cout << '5';	break;
	case CardRank::six:			std::cout << '6';	break;
	case CardRank::seven:		std::cout << '7';	break;
	case CardRank::eight:		std::cout << '8';	break;
	case CardRank::nine:		std::cout << '9';	break;
	case CardRank::ten:			std::cout << 'T';	break;
	case CardRank::jack:		std::cout << 'J';	break;
	case CardRank::queen:		std::cout << 'Q';	break;
	case CardRank::king:		std::cout << 'K';	break;
	case CardRank::ace:			std::cout << 'A';	break;
	default:
		std::cout << '?';
		break;
	}

	switch (card.suit)
	{
	case CardSuit::club:		std::cout << 'C';	break;
	case CardSuit::heart:		std::cout << 'H';	break;
	case CardSuit::diamond:		std::cout << 'D';	break;
	case CardSuit::spade:		std::cout << 'S';	break;
	default:
		std::cout << '?';
		break;
	}
}

/* Returns an array representing a deck with all 52 types of card in it. */
Deck createDeck()
{
	Deck deck{};

	int deckIdx = 0;
	for (int i = 0; i < static_cast<int>(CardSuit::num_suits); ++i)
	{
		for (int j = 0; j < static_cast<int>(CardRank::num_ranks); ++j)
		{
			deck[deckIdx].suit = static_cast<CardSuit>(i);
			deck[deckIdx].rank = static_cast<CardRank>(j);
			++deckIdx;
		}
	}

	return deck;
}

/* Prints a deck to the console separated by a whitespace. */
void printDeck(const Deck& deck)
{
	for (const auto& card : deck)
	{
		printCard(card);
		std::cout << ' ';
	}
	std::cout << '\n';
}

void shuffleDeck(Deck& deck)
{
	// static, because we only need to seed it once, then use that upon every call
	static std::mt19937 mt{ static_cast<std::mt19937::result_type>(std::time(nullptr)) };

	std::shuffle(deck.begin(), deck.end(), mt);
}

/* Returns the value of a given card
(e.g., 2 -> 2; Jack -> 10; Queen -> 10; Ace -> 11). */
int getCardValue(const Card& card)
{
	switch (card.rank)
	{
	case CardRank::two:			return 2;
	case CardRank::three:		return 3;
	case CardRank::four:		return 4;
	case CardRank::five:		return 5;
	case CardRank::six:			return 6;
	case CardRank::seven:		return 7;
	case CardRank::eight:		return 8;
	case CardRank::nine:		return 9;
	case CardRank::ten:			return 10;
	case CardRank::jack:		return 10;
	case CardRank::queen:		return 10;
	case CardRank::king:		return 10;
	case CardRank::ace:			return 11;
	default:
		assert(false && "should not be reached");
		return 0;
	}
}

int readNumber()
{
	std::cout << "Enter a number: ";
	int number;
	std::cin >> number;

	return number;
}

char readOperation()
{
	std::cout << "Enter an operation ('+', '-', '*', '/'): ";
	char op;
	std::cin >> op;
	return op;
}

int add2(int a, int b)
{
	return a + b;
}

int subtract2(int a, int b)
{
	return a - b;
}

int multiply2(int a, int b)
{
	return a * b;
}

int divide2(int a, int b)
{
	return a / b;
}

using ArithmeticFunction = std::function<int(int, int)>;

ArithmeticFunction getArithmeticFunction(char op)
{
	switch (op)
	{
	case '+':
		return add2;
	case '-':
		return subtract2;
	case '*':
		return multiply2;
	case '/':
		return divide2;
	default:
		return nullptr;
	}
}

int fibonacci(int count)
{
	// We'll use a static std::vector to cache calculated results
	static std::vector results{ 0, 1 };

	// If we've already seen this count, the use the cached result
	if (count < static_cast<int>(std::size(results)))
		return results[count];

	// Otherwise calculate the new result and add it
	results.push_back(fibonacci(count - 1) + fibonacci(count - 2));
	return results[count];
}

int64_t factorial(int64_t n)
{
	if (n == 0i64 || n == 1i64)
		return 1i64;
	return n * factorial(n - 1i64);
}

//double findAverage(int count, double ...)
//{
//	int sum = 0;
//
//	std::va_list list;
//
//	va_start(list, count);
//
//	for (double arg = 0; arg < count; ++arg)
//	{
//		sum += va_arg(list, double);
//	}
//	va_end(list);
//
//	return static_cast<double>(sum) / count;
//}

void repeat(int repetitions, const std::function<void(int)>& fn)
{
	for (int i = 0; i < repetitions; i++)
	{
		fn(i);
	}
}

struct Student2
{
	std::string name;
	int points;
};

struct Season
{
	std::string_view name;
	double averageTemperature;
};

struct CEnemy
{

};

auto makeWalrus(const std::string& name)
{
	return [&]() {
		std::cout << "I am a walrus, my name is " << name << '\n';
	};
}

void myInvoke(const std::function<void()>& func)
{
	func();
}

constexpr int minMult = 2;
constexpr int maxMult = 4;
constexpr int maxFailRange = 4;

int getRandomInt(int min, int max)
{
	static std::mt19937 mt(static_cast<std::mt19937::result_type>(std::time(nullptr)));

	return std::uniform_int_distribution{ min, max }(mt);
}

/* Find the closest value to @guess in @numbers. */
int findClosestNumber(const std::vector<int>& numbers, int guess)
{
	return *std::min_element(numbers.begin(), numbers.end(), [=](int a, int b) {
		return (std::abs(a - guess) < std::abs(b - guess));
		});
}

/* Generates the already multiplied squares. */
std::vector<int> generateNumbers(int start, int count, int multiplier)
{
	std::vector<int> numbers;
	numbers.reserve(count);
	for (int i = start; i < start + count; ++i)
	{
		numbers.push_back((i * i) * multiplier);
	}

	return numbers;
}

int readInput()
{
	int guess;
	std::cin >> guess;
	return guess;
}

bool findAndRemove(std::vector<int>& numbers, int guess)
{
	auto found = std::find(numbers.begin(), numbers.end(), guess);
	if (found == numbers.end())
	{
		return false;
	}
	{
		numbers.erase(found);
		return true;
	}
}

bool playGame(std::vector<int>& numbers, int count, int multiplier)
{
	std::cout << "I generated " << count << " square numbers. Do you know what each number is after multiplying it by " << multiplier << "?\n";
	while (true)
	{
		int guess = readInput();

		if (findAndRemove(numbers, guess))
		{
			// The guess was in the list and is now removed.
			if (numbers.empty())
			{
				// All the numbers have been correctly guessed.
				std::cout << "Nice! You found all numbers, good job!";
				return true;
			}

			std::cout << "Nice! " << numbers.size() << " numbers left.\n";
		}
		else
		{
			// The guess is not in the list, player loses.
			std::cout << guess << " is wrong! ";

			// If a number within a distance of 'maxFailRange' exists in the list, prompt the player.
			int closest = findClosestNumber(numbers, guess);
			if (std::abs(closest - guess) <= maxFailRange)
			{
				std::cout << "Try " << closest << " next time.\n";
			}

			return false;
		}
	}
}

int binarySearch(const int* array, int target, int min, int max)
{
	while (min <= max)
	{
		int center = std::midpoint(min, max);
		if (array[center] < target)
			min = center + 1;
		else if (array[center] > target)
			max = center - 1;
		else
			return center;
	}

	return -1;
}

int binarySearch2(const int* array, int target, int min, int max)
{
	if (min > max)
		return -1;

	int center = std::midpoint(min, max);
	if (array[center] < target)
		return binarySearch2(array, target, center + 1, max);
	else if (array[center] > target)
		return binarySearch2(array, target, min, center - 1);
	else
		return center;
}

class DataClass
{
public:
	int m_year;
	int m_month;
	int m_day;
};

class IntPair
{
public:
	void set(int first, int second)
	{
		m_first = first;
		m_second = second;
	}

	void print()
	{
		std::cout << "Pair(" << m_first << ", " << m_second << ")\n";
	}
public:
	int m_first;
	int m_second;
};

class Point3d
{
public:
	void setValues(int x, int y, int z)
	{
		m_x = x;
		m_y = y;
		m_z = z;
	}

	void print()
	{
		std::cout << '<' << m_x << ", " << m_y << ", " << m_z << '>';
	}

	bool isEqual(const Point3d& other)
	{
		return m_x == other.m_x && m_y == other.m_y && m_z == other.m_z;
	}
private:
	int m_x, m_y, m_z;
};

class Stack
{
public:
	bool push(int value)
	{
		// The stack is full, can't push
		if (m_size == m_maxSize)
			return false;

		// Set the next free element to value, then increment the size
		m_array[m_size++] = value;

		return true;
	}

	int pop()
	{
		assert(m_size > 0 && "The stack is empty, can't pop.");

		return m_array[--m_size];
	}

	void reset()
	{
		m_size = 0;
	}

	void print()
	{
		std::cout << "( ";
		for (int i = 0; i < m_size; i++)
		{
			std::cout << m_array[i] << ' ';
		}
		std::cout << ")\n";
	}
private:
	static constexpr int m_maxSize = 10;
	std::array<int, m_maxSize> m_array{};

	int m_size = 0;
};

class Ball
{
public:
	Ball(std::string_view color = "black", double radius = 10.0)
		: m_color(color), m_radius(radius)
	{

	}

	Ball(double radius)
		: m_color("black"), m_radius(radius)
	{

	}

	void print()
	{
		std::cout << "color: " << m_color << ", radius: " << m_radius << '\n';
	}
private:
	std::string m_color;
	double m_radius;
};

class RGBA
{
public:
	RGBA() : m_red(0), m_green(0), m_blue(0), m_alpha(0)
	{

	}

	RGBA(uint8_t red = 0, uint8_t green = 0, uint8_t blue = 0, uint8_t alpha = 255)
		: m_red(red), m_green(green), m_blue(blue), m_alpha(alpha)
	{

	}

	void print()
	{
		std::cout << "r=" << static_cast<int>(m_red)
			<< " g=" << static_cast<int>(m_green)
			<< " b=" << static_cast<int>(m_blue)
			<< " a=" << static_cast<int>(m_alpha);
	}
private:
	uint8_t m_red, m_green, m_blue, m_alpha;
};

class Employee2
{
private:
	int m_id{};
	std::string m_name{};

public:
	Employee2(int id = 0, std::string_view name = "") :
		m_id{ id }, m_name{ name }
	{
		std::cout << "Employee " << m_name << " created.\n";
	}

	// Use a delegating constructor to minimize redundant code
	Employee2(std::string_view name) : Employee2{ 0, name }
	{ }
};

class IntArray
{
public:
	IntArray(int length)
	{
		assert(length > 0);

		m_array = new int[static_cast<size_t>(length)];
		m_length = length;
	}
	~IntArray()
	{
		delete[] m_array;
	}

	void setValue(int index, int value)
	{
		m_array[index] = value;
	}
	int getValue(int index)
	{
		return m_array[index];
	}

	int getLength() const
	{
		return m_length;
	}

private:
	int* m_array;
	int m_length;
};

class Calc
{
public:
	Calc() : m_value(0)
	{

	}

	Calc& add(int value) { m_value += value; return *this; }
	Calc& sub(int value) { m_value -= value; return *this; }
	Calc& mult(int value) { m_value *= value; return *this; }

	int getValue() const { return m_value; }
private:
	int m_value;
};

class Whatever
{
public:
	static inline int s_nconstValue = 4;
	static constexpr double s_value = 2.2;
	static constexpr std::array<int, 3> s_array{ 1, 2, 3 };

};

class IDGenerator
{
public:
	static int getNextID();

private:
	static int s_nextID;
};

int IDGenerator::s_nextID = 1;

int IDGenerator::getNextID() { return s_nextID++; }

class Accumulator
{
public:
	void add(int value) { m_value += value; }

	friend void reset(Accumulator& accumulator);
private:
	int m_value = 0;
};

class Storage
{
public:
	Storage(int nValue, double dValue)
		: m_nValue(nValue), m_dValue(dValue)
	{

	}

	friend class Display;
private:
	int m_nValue;
	double m_dValue;
};

class Display
{
public:
	Display(bool displayIntFirst)
		: m_displayIntFirst(displayIntFirst)
	{

	}

	void displayItem(const Storage& storage)
	{
		if (m_displayIntFirst)
			std::cout << storage.m_nValue << ' ' << storage.m_dValue << '\n';
		else // display double first
			std::cout << storage.m_dValue << ' ' << storage.m_nValue << '\n';
	}
private:
	bool m_displayIntFirst;
};

void reset(Accumulator& accumulator)
{
	accumulator.m_value = 0;
}

class Vector3d;

class Point3d2
{
private:
	double m_x{};
	double m_y{};
	double m_z{};

public:
	Point3d2(double x = 0.0, double y = 0.0, double z = 0.0)
		: m_x{ x }, m_y{ y }, m_z{ z }
	{

	}

	void print() const
	{
		std::cout << "Point(" << m_x << " , " << m_y << " , " << m_z << ")\n";
	}

	void moveByVector(const Vector3d& v);
};

class Vector3d
{
private:
	double m_x{};
	double m_y{};
	double m_z{};

public:
	Vector3d(double x = 0.0, double y = 0.0, double z = 0.0)
		: m_x{ x }, m_y{ y }, m_z{ z }
	{

	}

	void print() const
	{
		std::cout << "Vector(" << m_x << " , " << m_y << " , " << m_z << ")\n";
	}

	friend void Point3d2::moveByVector(const Vector3d& v);
};

void Point3d2::moveByVector(const Vector3d& v)
{
	m_x += v.m_x;
	m_y += v.m_y;
	m_z += v.m_z;
}

class Fruit
{
public:
	enum FruitType
	{
		apple,
		banana,
		cherry
	};

public:
	Fruit(FruitType type)
		: m_type(type), m_percentageEaten(0)
	{

	}

	FruitType getType() const { return m_type; }
	int getPercentageEaten() const { return m_percentageEaten; }


private:
	FruitType m_type;
	int m_percentageEaten;
};

class Timer
{
public:
	void reset()
	{
		m_beg = Clock::now();
	}

	double elapsed() const
	{
		return std::chrono::duration_cast<Second>(Clock::now() - m_beg).count();
	}

private:
	using Clock = std::chrono::steady_clock;
	using Second = std::chrono::duration<double, std::ratio<1>>;

	std::chrono::time_point<Clock> m_beg{ Clock::now() };
};

class Point2d
{
public:
	Point2d(double x = 0.0, double y = 0.0)
		: m_x(x), m_y(y) {}

	void print() const
	{
		std::cout << "Point2d(" << m_x << ", " << m_y << ")\n";
	}

	friend double distanceFrom(const Point2d&, const Point2d&);
private:
	double m_x;
	double m_y;
};

double distanceFrom(const Point2d& p1, const Point2d& p2)
{
	return std::sqrt((p1.m_x - p2.m_x) * (p1.m_x - p2.m_x) + (p1.m_y - p2.m_y) * (p1.m_y - p2.m_y));
}

class HelloWorld
{
private:
	char* m_data{};

public:
	HelloWorld()
	{
		m_data = new char[14];
		const char* init{ "Hello, World!" };
		for (int i = 0; i < 14; ++i)
			m_data[i] = init[i];
	}

	~HelloWorld()
	{
		delete[] m_data;
	}

	void print() const
	{
		std::cout << m_data << '\n';
	}

};

class Monster2
{
public:
	enum class Type
	{
		dragon,
		goblin,
		ogre,
		orc,
		skeleton,
		troll,
		vampire,
		zombie,

		max_monster_types
	};

public:
	Monster2(Type type, std::string_view name, std::string_view roar, int hitPoints)
		: m_type(type), m_name(name), m_roar(roar), m_hitPoints(hitPoints)
	{

	}

	std::string_view getTypeString() const
	{
		switch (m_type)
		{
		case Monster2::Type::dragon:
			return "dragon";
		case Monster2::Type::goblin:
			return "goblin";
		case Monster2::Type::ogre:
			return "ogre";
		case Monster2::Type::orc:
			return "orc";
		case Monster2::Type::skeleton:
			return "skeleton";
		case Monster2::Type::troll:
			return "troll";
		case Monster2::Type::vampire:
			return "vampire";
		case Monster2::Type::zombie:
			return "zombie";
		default:
			return "???";
		}
	}

	void print() const
	{
		std::cout << m_name << " the " << getTypeString() << " has " << m_hitPoints << " hit points and says " << m_roar;
	}

private:
	Type m_type;

	std::string m_name;

	std::string m_roar;

	int m_hitPoints;
};

class MonsterGenerator
{
public:
	static Monster2 generateMonster()
	{
		Monster2::Type maxType = Monster2::Type::max_monster_types;

		Monster2::Type type = static_cast<Monster2::Type>(getRandomNumber(0, static_cast<int>(maxType) - 1));
		int hitPoints = getRandomNumber(1, 100);

		static constexpr std::array s_names{ "Blarg", "Moog", "Pksh", "Tyrn", "Mort", "Hans" };
		static constexpr std::array s_roars{ "*ROAR*", "*peep*", "*squeal*", "*whine*", "*hum*", "*burp*" };

		auto name = s_names[getRandomNumber(0, static_cast<int>(s_names.size() - 1))];
		auto roar = s_roars[getRandomNumber(0, static_cast<int>(s_roars.size() - 1))];

		return { type, name, roar, hitPoints };
	}

	static int getRandomNumber(int min, int max)
	{
		static constexpr double fraction = 1.0 / (static_cast<double>(RAND_MAX + 1.0));
		return static_cast<int>(std::rand() * fraction * (max - min + 1) + min);
	}
};

namespace chapter13
{
	class Card
	{
	public:
		enum Suit
		{
			club,
			diamond,
			heart,
			spade,

			max_suits
		};

		enum Rank
		{
			rank_2,
			rank_3,
			rank_4,
			rank_5,
			rank_6,
			rank_7,
			rank_8,
			rank_9,
			rank_10,
			rank_jack,
			rank_queen,
			rank_king,
			rank_ace,

			max_ranks
		};
	public:
		Card() = default;
		Card(Rank rank, Suit suit)
			: m_rank(rank), m_suit(suit) {}

		void print() const
		{
			switch (m_rank)
			{
			case rank_2:      std::cout << '2';   break;
			case rank_3:      std::cout << '3';   break;
			case rank_4:      std::cout << '4';   break;
			case rank_5:      std::cout << '5';   break;
			case rank_6:      std::cout << '6';   break;
			case rank_7:      std::cout << '7';   break;
			case rank_8:      std::cout << '8';   break;
			case rank_9:      std::cout << '9';   break;
			case rank_10:     std::cout << 'T';   break;
			case rank_jack:   std::cout << 'J';   break;
			case rank_queen:  std::cout << 'Q';   break;
			case rank_king:   std::cout << 'K';   break;
			case rank_ace:    std::cout << 'A';   break;
			default:
				std::cout << '?';
				break;
			}

			switch (m_suit)
			{
			case club:       std::cout << 'C';   break;
			case diamond:    std::cout << 'D';   break;
			case heart:      std::cout << 'H';   break;
			case spade:      std::cout << 'S';   break;
			default:
				std::cout << '?';
				break;
			}
		}

		int value() const
		{
			switch (m_rank)
			{
			case rank_2:        return 2;
			case rank_3:        return 3;
			case rank_4:        return 4;
			case rank_5:        return 5;
			case rank_6:        return 6;
			case rank_7:        return 7;
			case rank_8:        return 8;
			case rank_9:        return 9;
			case rank_10:       return 10;
			case rank_jack:     return 10;
			case rank_queen:    return 10;
			case rank_king:     return 10;
			case rank_ace:      return 11;
			default:
				assert(false && "should never happen");
				return 0;
			}
		}
	private:
		Rank m_rank;
		Suit m_suit;
	};


	class Deck
	{
	public:
		using DeckType = std::array<Card, 52>;
		using Index = DeckType::size_type;

	public:
		Deck()
		{
			Index index{ 0 };
			for (int suit{ 0 }; suit < static_cast<int>(Card::max_suits); ++suit)
			{
				for (int rank{ 0 }; rank < static_cast<int>(Card::max_ranks); ++rank)
				{
					m_deck[index++] = { static_cast<Card::Rank>(rank), static_cast<Card::Suit>(suit) };
				}
			}
		}

		void print() const
		{
			for (const auto& card : m_deck)
			{
				card.print();
				std::cout << ' ';
			}
			std::cout << '\n';
		}

		void shuffle()
		{
			static std::mt19937 mt{ static_cast<std::mt19937::result_type>(std::time(nullptr)) };

			std::shuffle(m_deck.begin(), m_deck.end(), mt);

			m_cardIndex = 0;	// start at the top
		}

		const Card& dealCard()
		{
			return m_deck[m_cardIndex++];
		}
	private:
		DeckType m_deck{};

		Index m_cardIndex = 0;
	};

	// Maximum score before losing.
	constexpr int g_maximumScore = 21;

	// Minimum score that the dealer has to have.
	constexpr int g_minimumDealerScore = 17;

	class Player
	{
	public:
		int drawCard(Deck& deck)
		{
			int value = deck.dealCard().value();
			m_score += value;
			return value;
		}

		bool isBust() const
		{
			return m_score > g_maximumScore;
		}

		int score() const
		{
			return m_score;
		}

	private:
		int m_score{};
	};

	bool playerWantsHit()
	{
		while (true)
		{
			std::cout << "(h) to hit, or (s) to stand: ";

			char ch{};
			std::cin >> ch;

			switch (ch)
			{
			case 'h':
				return true;
			case 's':
				return false;
			}
		}
	}

	// Returns true if the player went bust. False otherwise.
	bool playerTurn(Deck& deck, Player& player)
	{
		while (true)
		{
			if (player.isBust())
			{
				// This can happen even before the player had a choice if they drew 2 aces.
				std::cout << "You busted!\n";
				return true;
			}
			else
			{
				if (playerWantsHit())
				{
					int playerCard = player.drawCard(deck);
					std::cout << "You were dealt a " << playerCard << " and now have " << player.score() << '\n';
				}
				else
				{
					// The player didn't go bust.
					return false;
				}
			}
		}
	}

	// Returns true if the dealer went bust. False otherwise.
	bool dealerTurn(Deck& deck, Player& dealer)
	{
		// Draw cards until we reach the minimum value.
		while (dealer.score() < g_minimumDealerScore)
		{
			int dealerCard = dealer.drawCard(deck);
			std::cout << "The dealer turned up a " << dealerCard << " and now has " << dealer.score() << '\n';
		}

		// If the dealer's score is too high, they went bust.
		if (dealer.isBust())
		{
			std::cout << "The dealer busted!\n";
			return true;
		}

		return false;
	}

	bool playBlackjack(Deck& deck)
	{
		// Create the dealer and give them 1 card.
		Player dealer;
		dealer.drawCard(deck);

		// The dealer's card is face up, the player can see it.
		std::cout << "The dealer is showing: " << dealer.score() << '\n';

		// Create the player and give them 2 cards.
		Player player;
		player.drawCard(deck);

		std::cout << "You have: " << player.score() << '\n';

		if (playerTurn(deck, player))
		{
			// The player went bust.
			return false;
		}

		if (dealerTurn(deck, dealer))
		{
			// The dealer went bust, the player wins.
			return true;
		}

		return (player.score() > dealer.score());
	}
}

namespace chapter14
{
	class Fraction
	{
	public:
		Fraction(int numerator = 0, int denominator = 1)
			: m_numerator(numerator), m_denominator(denominator)
		{
			reduce();
		}

		Fraction(const Fraction& fraction)
			: m_numerator(fraction.m_numerator), m_denominator(fraction.m_denominator)
		{
			std::cout << "Copy constructor called\n";
		}

		Fraction& operator=(const Fraction& fraction)
		{
			if (this == &fraction)
				return *this;

			m_numerator = fraction.m_numerator;
			m_denominator = fraction.m_denominator;

			return *this;
		}

		void reduce()
		{
			int gcd = std::gcd(m_numerator, m_denominator);
			if (gcd)
			{
				m_numerator /= gcd;
				m_denominator /= gcd;
			}
		}

		friend Fraction operator*(const Fraction& f1, const Fraction& f2);
		friend Fraction operator*(const Fraction& f, int scale);
		friend Fraction operator*(int scale, const Fraction& f);

		friend std::ostream& operator<<(std::ostream& os, const Fraction& frac);
		friend std::istream& operator>>(std::istream& is, Fraction& frac);

		friend bool operator==(const Fraction& f1, const Fraction& f2);
		friend bool operator!=(const Fraction& f1, const Fraction& f2);

		friend bool operator<(const Fraction& f1, const Fraction& f2);
		friend bool operator>(const Fraction& f1, const Fraction& f2);

		friend bool operator<=(const Fraction& f1, const Fraction& f2);
		friend bool operator>=(const Fraction& f1, const Fraction& f2);

	private:
		int m_numerator;
		int m_denominator;
	};

	bool operator==(const Fraction& f1, const Fraction& f2)
	{
		return (f1.m_numerator == f2.m_numerator) && (f1.m_denominator == f2.m_denominator);
	}

	bool operator!=(const Fraction& f1, const Fraction& f2)
	{
		return !(operator==(f1, f2));
	}

	bool operator<(const Fraction& f1, const Fraction& f2)
	{
		return (f1.m_numerator * f2.m_denominator < f2.m_numerator * f1.m_denominator);
	}

	bool operator>(const Fraction& f1, const Fraction& f2)
	{
		return operator<(f2, f1);
	}

	bool operator<=(const Fraction& f1, const Fraction& f2)
	{
		return !(operator>(f1, f2));
	}

	bool operator>=(const Fraction& f1, const Fraction& f2)
	{
		return !(operator<(f1, f2));
	}

	Fraction operator*(const Fraction& f1, const Fraction& f2)
	{
		return { f1.m_numerator * f2.m_numerator, f1.m_denominator * f2.m_denominator };
	}

	Fraction operator*(const Fraction& f, int scale)
	{
		return { f.m_numerator * scale, f.m_denominator };
	}

	Fraction operator*(int scale, const Fraction& f)
	{
		return f * scale;
	}

	std::ostream& operator<<(std::ostream& os, const Fraction& frac)
	{
		os << frac.m_numerator << '/' << frac.m_denominator;
		return os;
	}

	std::istream& operator>>(std::istream& is, Fraction& frac)
	{
		is >> frac.m_numerator;

		is.ignore(std::numeric_limits<std::streamsize>::max(), '/');

		is >> frac.m_denominator;

		frac.reduce();

		return is;
	}


	class Point
	{
	public:
		Point(double x = 0.0, double y = 0.0, double z = 0.0)
			: m_x(x), m_y(y), m_z(z) {}

		friend std::ostream& operator<<(std::ostream& os, const Point& point);
		friend std::istream& operator>>(std::istream& os, Point& point);

		Point operator+() const;
		Point operator-() const;

		// Returns true if the point is set at the origin, false otherwise.
		bool operator!() const;

		double getX() const { return m_x; }
		double getY() const { return m_y; }
		double getZ() const { return m_z; }

	private:
		double m_x, m_y, m_z;
	};

	Point Point::operator+() const
	{
		return *this;
	}

	Point Point::operator-() const
	{
		return Point(-m_x, -m_y, -m_z);
	}

	bool Point::operator!() const
	{
		return (m_x == 0.0 && m_y == 0.0 && m_z == 0.0);
	}

	std::ostream& operator<<(std::ostream& os, const Point& point)
	{
		// Since operator<< is a friend of the Point class, we can access Point's members directly.
		os << "Point(" << point.m_x << ", " << point.m_y << ", " << point.m_z << ')';

		return os;
	}

	std::istream& operator>>(std::istream& is, Point& point)
	{
		// Since operator>> is a friend of the Point class, we can access Point's members directly.
		// note that parameter point must be non-const so we can modify the class members with the input values
		is >> point.m_x;
		is >> point.m_y;
		is >> point.m_z;

		return is;
	}

	Point operator+(const Point& p1, const Point& p2)
	{
		return Point(
			p1.getX() + p2.getX(),
			p1.getY() + p2.getY(),
			p1.getZ() + p2.getZ());
	}

	Point operator-(const Point& p1, const Point& p2)
	{
		return Point(
			p1.getX() - p2.getX(),
			p1.getY() - p2.getY(),
			p1.getZ() - p2.getZ());
	}


	class Car
	{
	public:
		Car(std::string_view make, std::string_view model)
			: m_make(make), m_model(model)
		{
		}

		friend bool operator==(const Car& c1, const Car& c2);
		friend bool operator!=(const Car& c1, const Car& c2);

	private:
		std::string m_make;
		std::string m_model;
	};


	bool operator== (const Car& c1, const Car& c2)
	{
		return (c1.m_make == c2.m_make &&
			c1.m_model == c2.m_model);
	}

	bool operator!= (const Car& c1, const Car& c2)
	{
		return (c1.m_make != c2.m_make ||
			c1.m_model != c2.m_model);
	}


	class Digit
	{
	public:
		Digit(int digit = 0)
			: m_digit(digit)
		{
		}

		Digit& operator++();
		Digit& operator--();

		Digit operator++(int);
		Digit operator--(int);

		friend std::ostream& operator<<(std::ostream& out, const Digit& digit);
	private:
		int m_digit{};
	};

	Digit& Digit::operator++()
	{
		if (m_digit == 9)
			m_digit = 0;
		else
			++m_digit;

		return *this;
	}

	Digit& Digit::operator--()
	{
		if (m_digit == 0)
			m_digit = 9;
		else
			--m_digit;

		return *this;
	}

	Digit Digit::operator++(int)
	{
		Digit temp = *this;

		++(*this);

		return temp;
	}

	Digit Digit::operator--(int)
	{
		Digit temp = *this;

		--(*this);

		return temp;
	}

	std::ostream& operator<<(std::ostream& out, const Digit& d)
	{
		out << d.m_digit;
		return out;
	}

	class IntList
	{
	public:
		IntList() = default;

		int& operator[](int index);
		int operator[](int index) const;

	private:
		int m_list[10]{};
	};

	int& IntList::operator[](int index)
	{
		return m_list[index];
	}

	int IntList::operator[](int index) const
	{
		return m_list[index];
	}

	struct StudentGrade
	{
		std::string name;
		char grade;
	};

	class GradeMap
	{
	public:
		char& operator[](std::string_view name)
		{
			auto found = std::find_if(m_map.begin(), m_map.end(),
				[&name](const StudentGrade& student)
				{
					return student.name == name;
				});

			if (found != m_map.end())
				return found->grade;
			else
				m_map.push_back({ std::string(name) });

			return m_map.back().grade;
		}
	private:
		std::vector<StudentGrade> m_map;
	};


	class Matrix
	{
	public:
		double& operator()(int row, int col);
		double operator()(int row, int col) const;
		void operator()();

	private:
		double m_data[4][4]{};
	};

	double& Matrix::operator()(int row, int col)
	{
		assert(col >= 0 && col < 4);
		assert(row >= 0 && row < 4);

		return m_data[row][col];
	}

	double Matrix::operator()(int row, int col) const
	{
		assert(col >= 0 && col < 4);
		assert(row >= 0 && row < 4);

		return m_data[row][col];
	}

	void Matrix::operator()()
	{
		for (int row = 0; row < 4; row++)
		{
			for (int col = 0; col < 4; col++)
			{
				m_data[row][col] = 0.0;
			}
		}
	}

	class Accumulator
	{
	public:
		int operator()(int i) { return m_counter += i; }
	private:
		int m_counter = 0;
	};

	class Cents
	{
	public:
		Cents(int cents = 0)
			: m_cents(cents) {}

		int getCents() const { return m_cents; }
		void setCents(int cents) { m_cents = cents; }

		friend bool operator<(const Cents& c1, const Cents& c2)
		{
			return c1.m_cents < c2.m_cents;
		}

		friend std::ostream& operator<<(std::ostream& os, const Cents& c)
		{
			os << c.m_cents;
			return os;
		}
	private:
		int m_cents;
	};

	template<typename T>
	const T& max(const T& x, const T& y)
	{
		return (x < y) ? y : x;
	}

	class String
	{
	public:
		String() = default;

		String(const String& other)
		{
			deepCopy(other);
		}

		String& operator=(const String& other)
		{
			// Check for self-assignment
			if (this != &other)
			{
				deepCopy(other);
			}

			return *this;
		}

		String(const char* source = "")
		{
			assert(source);

			m_length = static_cast<int>(std::strlen(source));

			m_data = new char[m_length];

			for (int i = 0; i < m_length; i++)
				m_data[i] = source[i];
		}

		~String()
		{
			delete[] m_data;
		}

		char* getString() const { return m_data; }
		int getLength() const { return m_length; }

	private:
		void deepCopy(const String& source)
		{
			// Deallocate any value that this string is holding
			delete[] m_data;

			// Not a pointer, can shallow copy it
			m_length = source.m_length;

			// m_data is a pointer, so we need to deep copy it if non-null
			if (source.m_data)
			{
				// Allocate new memory for our copy
				m_data = new char[m_length];

				// Copy
				for (int i = 0; i < m_length; i++)
					m_data[i] = source.m_data[i];
			}
			else
				m_data = nullptr;
		}

	private:
		char* m_data;
		int m_length;
	};

	class Average
	{
	public:
		Average() = default;

		Average& operator+=(int value)
		{
			m_sum += value;
			++m_count;

			return *this;
		}

		friend std::ostream& operator<<(std::ostream& os, const Average& average)
		{
			os << static_cast<double>(average.m_sum) / average.m_count;
			return os;
		}
	private:
		int32_t m_sum;
		int8_t m_count;
	};

	class IntArray
	{
	public:
		IntArray(size_t size)
			: m_size(size)
		{
			assert(size > 0 && "Size of array should be positive");
			m_data = new int[m_size];
		}

		IntArray(const IntArray& other)
		{
			deepCopy(other);
		}

		IntArray& operator=(const IntArray& source)
		{
			if (this != &source)
				deepCopy(source);

			return *this;
		}

		~IntArray()
		{
			delete[] m_data;
		}

		int& operator[](int index)
		{
			assert(index >= 0 && index < m_size);
			return m_data[index];
		}
		int operator[](int index) const
		{
			assert(index >= 0 && index < m_size);
			return m_data[index];
		}

		friend std::ostream& operator<<(std::ostream& os, const IntArray& arr)
		{
			for (int i = 0; i < static_cast<int>(arr.m_size); i++)
			{
				os << arr.m_data[i] << ' ';
			}

			return os;
		}

	private:
		void deepCopy(const IntArray& source)
		{
			delete[] m_data;

			m_size = source.m_size;

			if (source.m_data)
			{
				m_data = new int[m_size];
				for (int i = 0; i < m_size; ++i)
					m_data[i] = source.m_data[i];
			}
			else
				m_data = nullptr;
		}

	private:
		int* m_data;

		size_t m_size;
	};

	class FixedPoint2
	{
	public:
		FixedPoint2(int16_t nonfrac, int8_t frac)
			: m_nonfrac(nonfrac), m_frac(frac)
		{
			if (m_nonfrac < 0 || m_frac < 0)
			{
				if (m_nonfrac > 0)
					m_nonfrac = -m_nonfrac;
				if (m_frac > 0)
					m_frac = -m_frac;
			}
		}

		FixedPoint2(double d)
			: m_nonfrac(static_cast<int16_t>(d)),
			m_frac(static_cast<int8_t>(std::round(d * 100) - m_nonfrac * 100))
		{

		}

		FixedPoint2 operator-() const
		{
			return FixedPoint2(
				static_cast<int16_t>(-m_nonfrac),
				static_cast<int8_t>(-m_frac)
			);
		}

		friend bool operator==(const FixedPoint2& a, const FixedPoint2& b)
		{
			return a.m_nonfrac == b.m_nonfrac
				&& a.m_frac == b.m_frac;
		}

		operator double() const
		{
			return m_nonfrac + static_cast<double>(m_frac) / 100;
		}

	private:
		int16_t m_nonfrac;

		int8_t m_frac;
	};

	FixedPoint2 operator+(const FixedPoint2& a, const FixedPoint2& b)
	{
		return FixedPoint2(static_cast<double>(a) + static_cast<double>(b));
	}

	std::ostream& operator<<(std::ostream& os, const FixedPoint2& fp)
	{
		os << static_cast<double>(fp);
		return os;
	}

	std::istream& operator>>(std::istream& is, FixedPoint2& fp)
	{
		double d;
		is >> d;
		fp = FixedPoint2(d);

		return is;
	}
}

namespace chapter15
{
	class Point2d
	{
	public:
		Point2d()
			: m_x(0), m_y(0) {}

		Point2d(int x, int y)
			: m_x(x), m_y(y) {}

		friend std::ostream& operator<<(std::ostream& os, const Point2d& point)
		{
			os << '(' << point.m_x << ", " << point.m_y << ')';
			return os;
		}

		void setPoint(int x, int y)
		{
			m_x = x;
			m_y = y;
		}

	private:
		int m_x;
		int m_y;
	};

	/*class Creature
	{
	public:
		Creature(std::string_view name, const Point2d& location)
			: m_name(name), m_location(location) {}

		friend std::ostream& operator<<(std::ostream& os, const Creature& creature)
		{
			os << creature.m_name << " is at " << creature.m_location;
			return os;
		}

		void moveTo(int x, int y)
		{
			m_location.setPoint(x, y);
		}

	private:
		std::string m_name;

		Point2d m_location;
	};*/

	class Teacher
	{
	public:
		Teacher(const std::string& name)
			: m_name(name) {}

		const std::string& getName() const { return m_name; }
	private:
		std::string m_name;
	};

	class Department
	{
	public:
		Department() {}

		void add(const Teacher& teacher)
		{
			m_teachers.push_back(teacher);
		}

		friend std::ostream& operator<<(std::ostream& os, const Department& dept)
		{
			os << "Department: ";

			for (const auto& t : dept.m_teachers)
			{
				os << t.get().getName() << ' ';
			}

			os << '\n';

			return os;
		}
	private:
		std::vector<std::reference_wrapper<const Teacher>> m_teachers;
	};

	class Patient;

	class Doctor
	{
	public:
		Doctor(const std::string& name)
			: m_name(name) {}

		void addPatient(Patient& patient);

		friend std::ostream& operator<<(std::ostream& os, const Doctor& doctor);

		const std::string& getName() const { return m_name; }

	private:
		std::string m_name;
		std::vector<std::reference_wrapper<const Patient>> m_patients;
	};

	class Patient
	{
	public:
		Patient(const std::string& name)
			: m_name(name) {}

		friend std::ostream& operator<<(std::ostream& os, const Patient& patient);

		const std::string& getName() const { return m_name; }

		friend void Doctor::addPatient(Patient& patient);
	private:
		void addDoctor(const Doctor& doctor)
		{
			m_doctors.push_back(doctor);
		}

	private:
		std::string m_name;
		std::vector<std::reference_wrapper<const Doctor>> m_doctors;
	};

	void Doctor::addPatient(Patient& patient)
	{
		m_patients.push_back(patient);

		patient.addDoctor(*this);
	}

	std::ostream& operator<<(std::ostream& os, const Doctor& doctor)
	{
		if (doctor.m_patients.empty())
		{
			os << doctor.m_name << " has no patients right now";
			return os;
		}

		os << doctor.m_name << " is seeing patients: ";
		for (const auto& patient : doctor.m_patients)
			os << patient.get().getName() << ' ';

		return os;
	}

	std::ostream& operator<<(std::ostream& os, const Patient& patient)
	{
		if (patient.m_doctors.empty())
		{
			os << patient.m_name << " has no doctors right now";
			return os;
		}

		os << patient.m_name << " is seeing doctors: ";
		for (const auto& doctor : patient.m_doctors)
			os << doctor.get().getName() << ' ';

		return os;
	}

	class Course
	{
	public:
		Course(const std::string& name, const Course* prerequisite = nullptr)
			: m_name(name), m_prerequisite(prerequisite) {}
	private:
		std::string m_name;
		const Course* m_prerequisite;
	};

	class Car
	{
	public:
		Car(const std::string& name, int id)
			: m_name(name), m_id(id) {}

		const std::string& getName() const { return m_name; }
		int getId() const { return m_id; }

	private:
		std::string m_name;
		int m_id;
	};

	class CarLot
	{
	public:
		CarLot() = delete;

		static Car* getCar(int id)
		{
			for (int i = 0; i < 4; i++)
			{
				if (s_carLot[i].getId() == id)
				{
					return &s_carLot[i];
				}
			}

			return nullptr;
		}

	private:
		static Car s_carLot[4];
	};

	Car CarLot::s_carLot[4]{ { "Prius", 4 }, { "Corolla", 17 }, { "Accord", 84 }, { "Matrix", 62 } };

	class Driver
	{
	public:
		Driver(const std::string& name, int carId)
			: m_name(name), m_carId(carId) {}

		const std::string& getName() const { return m_name; }
		int getCarId() const { return m_carId; }

	private:
		std::string m_name;
		int m_carId;
	};
}

namespace chapter16
{
	class Person
	{
	public:
		Person(std::string_view name = "", int age = 0)
			: m_name(name), m_age(age) {}

		const std::string& getName() const { return m_name; }
		int getAge() const { return m_age; }

	public:
		std::string m_name;
		int m_age;
	};

	class BaseballPlayer : public Person
	{
	public:
		BaseballPlayer(std::string_view name = "", int age = 0,
			double battingAverage = 0.0, int homeRuns = 0)
			: Person(name, age),
			m_battingAverage(battingAverage), m_homeRuns(homeRuns) {}

	private:
		double m_battingAverage;
		int m_homeRuns;
	};

	class Employee : public Person
	{
	public:
		Employee(double hourlySalary = 0.0, long employeeId = 0)
			: m_hourlySalary(hourlySalary), m_employeeId(employeeId) {}

		void printNameAndSalary() const
		{
			std::cout << m_name << ": " << m_hourlySalary << '\n';
		}

	private:
		double m_hourlySalary;
		long m_employeeId;
	};

	class Supervisor : public Employee
	{
	public:
		long m_overseesIds[5];
	};

	class Base
	{
	public:
		Base(int id = 0)
			: m_id(id) {}

		int getId() const { return m_id; }

	private:
		int m_id;
	};

	class Derived : public Base
	{
	public:
		Derived(double cost = 0.0, int id = 0)
			: Base(id), m_cost(cost) {}

		double getCost() const { return m_cost; }

	private:
		double m_cost;
	};

	class Fruit
	{
	public:
		Fruit(std::string_view name, std::string_view color)
			: m_name(name), m_color(color) {}

		const std::string& getName() const { return m_name; }
		const std::string& getColor() const { return m_color; }

	private:
		std::string m_name;
		std::string m_color;
	};

	class Apple : public Fruit
	{
	public:
		Apple(std::string_view name, std::string_view color, double fiber)
			: Fruit(name, color), m_fiber(fiber) {}

		double getFiber() const { return m_fiber; }

	private:
		double m_fiber;
	};

	class Banana : public Fruit
	{
	public:
		Banana(std::string_view name, std::string_view color)
			: Fruit(name, color) {}
	};

	std::ostream& operator<<(std::ostream& os, const Apple& apple)
	{
		os << "Apple(" << apple.getName() << ", " << apple.getColor() << ", " << apple.getFiber() << ')';
		return os;
	}

	std::ostream& operator<<(std::ostream& os, const Banana& banana)
	{
		os << "Banana(" << banana.getName() << ", " << banana.getColor() << ')';
		return os;
	}

	class Base2
	{
	public:
		Base2(int value)
			: m_value(value) {}

		void identify() const { std::cout << "I am a Base\n"; }

	protected:
		void printValue() const { std::cout << m_value; }

	protected:
		int m_value;
	};

	class Derived2 : public Base2
	{
	public:
		Derived2(int value)
			: Base2(value) {}

		void identify() const { std::cout << "I am a Derived\n"; }

		int getValue() const { return m_value; }

		using Base2::printValue;
	};

	class Person2
	{
	private:
		std::string m_name;
		int m_age{};

	public:
		Person2(std::string_view name, int age)
			: m_name{ name }, m_age{ age }
		{
		}

		const std::string& getName() const { return m_name; }
		int getAge() const { return m_age; }
	};

	class Employee2
	{
	private:
		std::string m_employer;
		double m_wage{};

	public:
		Employee2(std::string_view employer, double wage)
			: m_employer{ employer }, m_wage{ wage }
		{
		}

		const std::string& getEmployer() const { return m_employer; }
		double getWage() const { return m_wage; }
	};

	class Teacher : public Person2, public Employee2
	{
	public:
		Teacher(std::string_view name, int age, std::string_view employer, double wage, int teachesGrade)
			: Person2(name, age), Employee2(employer, wage), m_teachesGrade(teachesGrade) {}

	private:
		int m_teachesGrade;
	};

	struct Point2d
	{
		int x;
		int y;
	};

	class Box
	{
	public:
		void setTopLeft(Point2d point) { m_topLeft = point; }
		void setBottomRight(Point2d point) { m_bottomRight = point; }

	private:
		Point2d m_topLeft;
		Point2d m_bottomRight;
	};

	class Label
	{
	public:
		void setText(std::string_view str) { m_text = str; }
		void setFontSize(int fontSize) { m_fontSize = fontSize; }

	private:
		std::string m_text;
		int m_fontSize;
	};

	class Button : public Box, public Label
	{

	};

	/* Curiously Recurring Template Pattern(CRTP) */

	template <class T>
	class Mixin
	{

	};

	class Derived3 : public Mixin<Derived3>
	{

	};

	/* Diamond problem */

	class PoweredDevice
	{

	};

	class Scanner : public PoweredDevice
	{

	};

	class Printer : public PoweredDevice
	{

	};

	class Copier : public Scanner, public Printer
	{

	};

	class Creature
	{
	public:
		Creature(std::string_view name, char symbol, int health, int damage, int gold)
			: m_name(name),
			m_symbol(symbol),
			m_health(health),
			m_damage(damage),
			m_gold(gold) {}

		void reduceHealth(int amount)
		{
			m_health -= amount;
		}

		bool isDead() const
		{
			return m_health <= 0;
		}

		void addGold(int amount)
		{
			m_gold += amount;
		}

		const std::string& getName() const { return m_name; }
		char getSymbol() const { return m_symbol; }
		int getHealth() const { return m_health; }
		int getDamage() const { return m_damage; }
		int getGold() const { return m_gold; }

	protected:
		std::string m_name;
		char m_symbol;

		int m_health;
		int m_damage;
		int m_gold;
	};

	class Player : public Creature
	{
	public:
		Player(std::string_view name)
			: Creature(name, '@', 10, 1, 0), m_level(1) {}

		void levelUp()
		{
			++m_level;
			++m_damage;
		}

		int getLevel() const { return m_level; }

		bool hasWon() const
		{
			return m_level >= 20;
		}

	private:
		int m_level;
	};

	int getRandomNumber(int min, int max)
	{
		static constexpr double fraction = 1.0 / (RAND_MAX + 1.0);
		return min + static_cast<int>((max - min + 1) * (std::rand() * fraction));
	}

	class Monster : public Creature
	{
	public:
		enum class Type
		{
			dragon,
			orc,
			slime,
			max_types
		};

	public:
		Monster(Type type)
			: Creature(getDefaultCreature(type)) {}

		static Monster getRandomMonster()
		{
			int typeInt = getRandomNumber(0, static_cast<int>(Type::max_types) - 1);
			return Monster(static_cast<Type>(typeInt));
		}

		static const Creature& getDefaultCreature(Type type)
		{
			static const std::array<Creature, static_cast<size_t>(Type::max_types)> monsterData{
				{
					{ "dragon", 'D', 20, 4, 100 },
					{ "orc", 'o', 4, 2, 25 },
					{ "slime", 's', 20, 4, 100 }
				}
			};

			return monsterData.at(static_cast<size_t>(type));
		}
	};

	void attackMonster(Player& player, Monster& monster)
	{
		// The player can only attack if alive
		if (player.isDead())
			return;

		// The player attacked the monster
		std::cout << "You hit the " << monster.getName() << " for " << player.getDamage() << " damage.\n";
		monster.reduceHealth(player.getDamage());

		if (monster.isDead())
		{
			// The monster is dead, display player info and loot it
			player.levelUp();
			player.addGold(monster.getGold());

			std::cout << "You killed the " << monster.getName() << ".\n";
			std::cout << "You are now level " << player.getLevel() << ".\n";
			std::cout << "You found " << monster.getGold() << "gold.\n";
		}
	}

	void attackPlayer(Monster& monster, Player& player)
	{
		if (monster.isDead())
			return;

		player.reduceHealth(monster.getDamage());
		std::cout << "The " << monster.getName() << " hit you for " << monster.getDamage() << " damage.\n";
	}

	void fightMonster(Player& player, Monster& monster)
	{
		std::cout << "You have encountered a " << monster.getName() << " (" << monster.getSymbol() << ").\n";
		while (!(monster.isDead() || player.isDead()))
		{
			// The player must choose between running and fighting the monster ahead
			std::cout << "(R)un or (F)ight: ";
			char choice;
			std::cin >> choice;
			if (choice == 'R' || choice == 'r')
			{
				// The player has a 50% chance of escaping
				if (std::rand() % 2 == 0)
				{
					// The player ran away
					std::cout << "You successfully fled.\n";
					return;
				}
				else
				{
					// The player couldn't bail
					std::cout << "You failed to flee..\n";
					attackPlayer(monster, player);
					continue;
				}
			}

			if (choice == 'F' || choice == 'f')
			{
				attackMonster(player, monster);
				attackPlayer(monster, player);
			}

		}
	}
}

namespace chapter18
{
	class Base
	{
	public:
		Base(int value)
			: m_value(value) {}

		virtual std::string_view getName() const { return "Base"; }
		int getValue() const { return m_value; }

	protected:
		int m_value;
	};

	class Derived : public Base
	{
	public:
		Derived(int value)
			: Base(value) {}

		std::string_view getName() const override { return "Derived"; }
	};

	class Animal
	{
	public:
		Animal(std::string_view name)
			: m_name(name) {}

		std::string_view getName() const { return m_name; }
		virtual std::string_view speak() const = 0;

		virtual ~Animal() = default;

	protected:
		std::string m_name;
	};

	std::string_view Animal::speak() const
	{
		return "buzz";
	}

	class Dragonfly : public Animal
	{
	public:
		Dragonfly(std::string_view name)
			: Animal(name) {}

		std::string_view speak() const override
		{
			return Animal::speak();
		}
	};

	class Cat : public Animal
	{
	public:
		Cat(std::string_view name)
			: Animal(name) {}

		std::string_view speak() const override { return "Meow"; }
	};

	class Dog : public Animal
	{
	public:
		Dog(std::string_view name)
			: Animal(name) {}

		std::string_view speak() const override { return "Woof"; }
	};

	class Cow : public Animal
	{
	public:
		Cow(std::string_view name)
			: Animal(name) {}

		std::string_view speak() const override { return "Moo"; }
	};

	void report(const Animal& animal)
	{
		std::cout << animal.getName() << " says " << animal.speak() << '\n';
	}

	class A
	{
	public:
		virtual std::string_view getName1(int x) { return "A"; }
		virtual std::string_view getName2(int x) { return "A"; }
		virtual std::string_view getName3(int x) { return "A"; }
	};

	class B final : public A
	{
	public:
		std::string_view getName3(int x) override final { return "B"; }
	};

	//class C : public B
	//{
	//public:
	//	//std::string_view getName3(int x) override { return "C"; }
	//};

	class C
	{
	public:
		virtual C* getThis() { std::cout << "called C::getThis()\n"; return this; }
		void printType() { std::cout << "returned a C\n"; }
	};

	class D : public C
	{
	public:
		D* getThis() override { std::cout << "called D::getThis()"; return this; }
		void printType() { std::cout << "returned a D\n"; }
	};

	class DestBase
	{
	public:
		virtual ~DestBase()
		{
			std::cout << "Calling ~DestBase()\n";
		}
	};

	class DestDerived : public DestBase
	{
	public:
		DestDerived(int length)
			: m_array(new int[length]) {}

		virtual ~DestDerived()
		{
			std::cout << "Calling ~DestDerived()\n";
			delete[] m_array;
		}

	private:
		int* m_array;
	};

	class Base2
	{
	public:
		std::string_view sayHi() const { return "Hi"; }

		virtual std::string_view getName() const { return "Base2"; }

		virtual int getValue() const = 0;
	};

	class IErrorLog
	{
	public:
		virtual bool openLog(std::string_view filename) = 0;
		virtual bool closeLog() = 0;

		virtual bool writeError(std::string_view errorMessage) = 0;

		virtual ~IErrorLog() {}
	};

	class PoweredDevice
	{
	public:
		PoweredDevice(int power)
		{
			std::cout << "PoweredDevice: " << power << '\n';
		}
	};

	class Scanner : virtual public PoweredDevice
	{
	public:
		Scanner(int scanner, int power)
			: PoweredDevice{ power }
		{
			std::cout << "Scanner: " << scanner << '\n';
		}
	};

	class Printer : virtual public PoweredDevice
	{
	public:
		Printer(int printer, int power)
			: PoweredDevice{ power }
		{
			std::cout << "Printer: " << printer << '\n';
		}
	};

	class Copier : public Scanner, public Printer
	{
	public:
		Copier(int scanner, int printer, int power)
			: PoweredDevice{ power },
			Scanner{ scanner, power }, Printer{ printer, power }
		{
		}
	};

	class Base3
	{
	public:
		Base3(int value)
			: m_value(value) {}

		virtual ~Base3() = default;

	protected:
		int m_value;
	};

	class Derived3 : public Base3
	{
	public:
		Derived3(int value, std::string_view name)
			: Base3(value), m_name(name) {}

		const std::string& getName() const { return m_name; }

	protected:
		std::string m_name;
	};

	Base3* getObject(bool returnDerived)
	{
		if (returnDerived)
			return new Derived3(1, "Apple");
		else
			return new Base3(2);
	}

	class Base4
	{
	public:
		friend std::ostream& operator<<(std::ostream& os, const Base4& b)
		{
			return b.print(os);
		}

		virtual std::ostream& print(std::ostream& os) const
		{
			os << "Base";
			return os;
		}
	};

	class Derived4 : public Base4
	{
	public:
		std::ostream& print(std::ostream& os) const override
		{
			os << "Derived";
			return os;
		}
	};

	class Shape abstract
	{
	public:
		virtual std::ostream& print(std::ostream& os) const = 0;
		friend std::ostream& operator<<(std::ostream& os, const Shape& shape)
		{
			return shape.print(os);
		}

		virtual ~Shape() = default;
	};

	class Point
	{
	public:
		Point() = default;

		Point(int x, int y)
			: m_x(x), m_y(y) {}

		friend std::ostream& operator<<(std::ostream& os, const Point& p)
		{
			os << "Point(" << p.m_x << ", " << p.m_y << ')';
			return os;
		}

	private:
		int m_x;
		int m_y;
	};

	class Triangle : public Shape
	{
	public:
		Triangle(const Point& p1, const Point& p2, const Point& p3)
		{
			m_vertices[0] = p1;
			m_vertices[1] = p2;
			m_vertices[2] = p3;
		}

		std::ostream& print(std::ostream& os) const override
		{
			os << "Triangle(" << m_vertices[0] << ", " << m_vertices[1] << ", " << m_vertices[2] << ')';
			return os;
		}

	private:
		Point m_vertices[3];
	};

	class Circle : public Shape
	{
	public:
		Circle(const Point& center, int radius)
			: m_center(center), m_radius(radius) {}

		std::ostream& print(std::ostream& os) const override
		{
			os << "Circle(" << m_center << ", " << "radius " << m_radius << ')';
			return os;
		}

		int getRadius() const { return m_radius; }

	private:
		Point m_center;

		int m_radius;
	};

	int getLargestRadius(const std::vector<Shape*>& shapes)
	{
		int maxRadius = 0;
		for (const auto* shape : shapes)
		{
			auto circle = dynamic_cast<const Circle*>(shape);
			if (circle)
			{
				maxRadius = std::max(maxRadius, circle->getRadius());
			}
		}

		return maxRadius;
	}
}

namespace chapter19
{
	template<typename T>
	class Array
	{
	private:
		int m_length{};
		T* m_data{};

	public:

		Array(int length)
		{
			assert(length > 0);
			m_data = new T[length]{};
			m_length = length;
		}

		// We don't want to allow copies of IntArray to be created.
		Array(const Array&) = delete;
		Array& operator=(const Array&) = delete;

		~Array()
		{
			delete[] m_data;
		}

		void erase()
		{
			delete[] m_data;
			// We need to make sure we set m_data to 0 here, otherwise it will
			// be left pointing at deallocated memory!
			m_data = nullptr;
			m_length = 0;
		}

		T& operator[](int index)
		{
			assert(index >= 0 && index < m_length);
			return m_data[index];
		}

		int getLength() const;
	};

	template<typename T>
	int Array<T>::getLength() const
	{
		return m_length;
	}

	template <typename T>
	class Storage
	{
	public:
		Storage(T value)
			: m_value(value) {}

		~Storage() {}

		void print()
		{
			std::cout << m_value << '\n';
		}

	private:
		T m_value{};
	};

	template <>
	Storage<char*>::Storage(char* value)
	{
		if (!value)
			return;

		int length = 0;
		while (value[length] != '\0')
			++length;
		++length;

		m_value = new char[length];

		for (int i = 0; i < length; i++)
			m_value[i] = value[i];
	}

	template <>
	void Storage<double>::print()
	{
		std::cout << std::scientific << m_value << '\n';
	}

	template <>
	Storage<char*>::~Storage()
	{
		delete[] m_value;
	}

	template <typename T>
	class Storage8
	{
	public:
		void set(int index, const T& value)
		{
			m_array[index] = value;
		}

		const T& get(int index) const
		{
			return m_array[index];
		}

	private:
		T m_array[8];
	};

	template <>
	class Storage8<bool>
	{
	public:
		void set(int index, bool value)
		{
			auto mask = 1 << index;

			if (value)
				m_data |= mask;
			else
				m_data &= ~mask;
		}

		bool get(int index)
		{
			auto mask = 1 << index;
			return m_data & mask;
		}
	private:
		std::uint8_t m_data{};
	};

	template <typename T, int size>
	class StaticArray_Base
	{
	public:
		T* getArray();

		T& operator[](int index)
		{
			return m_array[index];
		}

		void print()
		{
			for (int i = 0; i < size; i++)
				std::cout << m_array[i] << ' ';
			std::cout << '\n';
		}

		virtual ~StaticArray_Base() = default;
	protected:
		T m_array[size]{};
	};

	template <typename T, int size>
	class StaticArray : public StaticArray_Base<T, size>
	{

	};

	template <int size>
	class StaticArray<double, size> : public StaticArray_Base<double, size>
	{
	public:
		void print()
		{
			for (int i = 0; i < size; i++)
				std::cout << std::scientific << this->m_array[i] << ' ';
			std::cout << '\n';
		}
	};

	template <typename T>
	class Storage<T*>
	{
	public:
		Storage(T* value)
			: m_value(new T(*value)) {}

		~Storage()
		{
			delete m_value;
		}

		void print() const
		{
			std::cout << *m_value << '\n';
		}

	private:
		T* m_value;
	};

	template <typename T>
	class Pair1
	{
	public:
		Pair1(T first, T second)
			: m_first(first), m_second(second) {}

		T first() const
		{
			return m_first;
		}

		T second() const
		{
			return m_second;
		}

	private:
		T m_first;
		T m_second;
	};

	template <typename T1, typename T2>
	class Pair
	{
	public:
		Pair(const T1& first, const T2& second)
			: m_first(first), m_second(second) {}

		const T1& first() const
		{
			return m_first;
		}

		const T2& second() const
		{
			return m_second;
		}

	private:
		T1 m_first;
		T2 m_second;
	};

	template <typename T2>
	class StringValuePair : public Pair<std::string, T2>
	{
	public:
		StringValuePair(const std::string& first, const T2& second)
			: Pair<std::string, T2>(first, second) {}
	};
}

namespace chapter20
{
	//void D()
	//{
	//	std::cout << "Start D\n";
	//	std::cout << "D throwing int exception\n";

	//	throw - 1;

	//	std::cout << "End D\n";
	//}

	//void C()
	//{
	//	std::cout << "Start C\n";
	//	D();
	//	std::cout << "End C\n";
	//}

	//void B()
	//{
	//	std::cout << "Start B\n";

	//	C();

	//	try
	//	{
	//	}
	//	catch (int) // not caught: exception not thrown within try
	//	{
	//		std::cerr << "B caught int exception\n";
	//	}

	//	std::cout << "End B\n";
	//}

	//void A()
	//{
	//	std::cout << "Start A\n";

	//	try
	//	{
	//		B();
	//	}
	//	catch (int)
	//	{
	//		std::cerr << "A caught int exception\n";
	//	}

	//	std::cout << "End A\n";
	//}

	class ArrayException : public std::exception
	{
	public:
		ArrayException(std::string_view error)
			: m_error(error) {}

		const char* what() const noexcept override { return m_error.c_str(); }

	private:
		std::string m_error;
	};

	class IntArray
	{
	public:
		IntArray() = default;

		int getLength() const { return 3; }

		int& operator[](const int index)
		{
			if (index < 0 || index >= getLength())
				throw ArrayException("Invalid index");

			return m_data[index];
		}

	private:
		int m_data[3];
	};

	class Base
	{
	public:
		Base() {}

		virtual void print() { std::cout << "Base"; }
	};

	class Derived : public Base
	{
	public:
		Derived() {}

		void print() override { std::cout << "Derived"; }
	};

	class A
	{
	public:
		A(int x)
			: m_x(x)
		{
			if (x <= 0)
				throw 1;
		}

	private:
		int m_x;
	};

	class B : public A
	{
	public:
		B(int x) try : A(x)
		{

		}
		catch (...)
		{
			std::cerr << "Exception caught\n";

			throw;
		}
	};

	class Person
	{
	public:
		Person(std::string_view name, int age)
			: m_name(name), m_age(age) {}

		~Person() = default;

	private:
		std::string m_name;
		int m_age;
	};

	class Doomed
	{
	public:
		~Doomed()
		{
			std::cout << "Doomed destructed\n";
		}
	};

	void thrower()
	{
		std::cout << "Throwing exception\n";
		throw 1;
	}

	void pt()
	{
		std::cout << "pt (potentially throwing) called\n";
		Doomed doomed;
		thrower();
		std::cout << "This never prints\n";
	}

	void nt() noexcept
	{
		std::cout << "nt (noexcept) called\n";
		Doomed doomed;
		thrower();
		std::cout << "This never prints\n";
	}

	void tester(int cas) noexcept
	{
		std::cout << "tester (noexcept) case called\n";
		try
		{
			(cas == 1) ? pt() : nt();
		}
		catch (...)
		{
			std::cout << "tester caught exception\n";
		}
	}

	void foo() { throw - 1; }
	void boo() {}
	void goo() noexcept {}
	struct S {};

	constexpr bool b1 = noexcept(5 + 3);
	constexpr bool b2 = noexcept(foo());
	constexpr bool b3 = noexcept(boo());
	constexpr bool b4 = noexcept(goo());
	constexpr bool b5 = noexcept(S());

	class Fraction
	{
	public:
		Fraction(int numerator, int denominator)
			: m_numerator(numerator), m_denominator(denominator)
		{
			if (denominator == 0)
				throw std::runtime_error("Invalid denominator");
		}

		friend std::ostream& operator<<(std::ostream& os, const Fraction& f)
		{
			os << f.m_numerator << '/' << f.m_denominator;
			return os;
		}
	private:
		int m_numerator;
		int m_denominator;
	};
}

namespace chapterM
{
	template <typename T>
	class AutoPtr1
	{
	public:
		AutoPtr1(T* ptr = nullptr)
			: m_ptr(ptr) {}

		~AutoPtr1()
		{
			delete m_ptr;
		}

		T& operator*() const { return *m_ptr; }
		T* operator->() const { return m_ptr; }

	private:
		T* m_ptr;
	};

	template <typename T>
	class AutoPtr2
	{
	public:
		AutoPtr2(T* ptr = nullptr)
			: m_ptr(ptr) {}

		AutoPtr2(AutoPtr2& a)
		{
			m_ptr = a.m_ptr;
			a.m_ptr = nullptr;
		}

		AutoPtr2& operator=(AutoPtr2& a)
		{
			if (this == &a)
				return *this;

			delete m_ptr;
			m_ptr = a.m_ptr;
			a.m_ptr = nullptr;
			return *this;
		}

		~AutoPtr2()
		{
			delete m_ptr;
		}

		bool isNull() const { return m_ptr == nullptr; }

		T& operator*() const { return *m_ptr; }
		T* operator->() const { return m_ptr; }
	private:
		T* m_ptr;
	};

	class Resource
	{
	public:
		Resource() { std::cout << "Resource acquired\n"; }
		~Resource() { std::cout << "Resource destroyed\n"; }

		friend std::ostream& operator<<(std::ostream& out, const Resource& res)
		{
			out << "I am a resource";
			return out;
		}
	};

	class Fraction
	{
	private:
		int m_numerator;
		int m_denominator;
	public:
		Fraction(int numerator = 0, int denominator = 1) :
			m_numerator{ numerator }, m_denominator{ denominator }
		{
		}

		friend std::ostream& operator<<(std::ostream& out, const Fraction& f1)
		{
			out << f1.m_numerator << '/' << f1.m_denominator;
			return out;
		}
	};

	template <typename T>
	class AutoPtr3
	{
	public:
		AutoPtr3(T* ptr = nullptr)
			: m_ptr(ptr) {}

		AutoPtr3(const AutoPtr3& a)
		{
			m_ptr = new T;
			*m_ptr = *a.m_ptr;
		}

		AutoPtr3& operator=(const AutoPtr3& a)
		{
			if (this == &a)
				return *this;

			delete m_ptr;

			m_ptr = new T;
			*m_ptr = *a.m_ptr;

			return *this;
		}

		~AutoPtr3()
		{
			delete m_ptr;
		}

		bool isNull() const { return m_ptr == nullptr; }

		T& operator*() const { return *m_ptr; }
		T* operator->() const { return m_ptr; }
	private:
		T* m_ptr;
	};

	AutoPtr3<Resource> generateResource()
	{
		AutoPtr3<Resource> res(new Resource);
		return res;
	}

	template <typename T>
	class AutoPtr4
	{
	public:
		AutoPtr4(T* ptr = nullptr)
			: m_ptr(ptr) {}

		AutoPtr4(const AutoPtr4& a)
		{
			m_ptr = new T;
			*m_ptr = *a.m_ptr;
		}

		AutoPtr4(AutoPtr4&& a) noexcept
			: m_ptr(a.m_ptr)
		{
			a.m_ptr = nullptr;
		}

		AutoPtr4& operator=(const AutoPtr4& a)
		{
			// Self-assignment detection
			if (&a == this)
				return *this;

			// Release any resource we're holding
			delete m_ptr;

			// Copy the resource
			m_ptr = new T;
			*m_ptr = *a.m_ptr;

			return *this;
		}

		AutoPtr4& operator=(AutoPtr4&& a) noexcept
		{
			// Self-assignment detection
			if (&a == this)
				return *this;

			// Release any resource we're holding
			delete m_ptr;

			// Transfer ownership of a.m_ptr to m_ptr
			m_ptr = a.m_ptr;
			a.m_ptr = nullptr;

			return *this;
		}

		~AutoPtr4()
		{
			delete m_ptr;
		}
	private:
		T* m_ptr;
	};

	AutoPtr4<Resource> generateResourceOpt()
	{
		AutoPtr4<Resource> res(new Resource());
		return res;
	}

	template <typename T>
	class AutoPtr5
	{
	public:
		AutoPtr5(T* ptr = nullptr)
			: m_ptr(ptr) {}

		AutoPtr5(const AutoPtr5&) = delete;

		AutoPtr5(AutoPtr5&& a) noexcept
			: m_ptr(a.m_ptr)
		{
			a.m_ptr = nullptr;
		}

		AutoPtr5& operator=(const AutoPtr5&) = delete;

		AutoPtr5& operator=(AutoPtr5&& a) noexcept
		{
			// Self-assignment detection
			if (&a == this)
				return *this;

			// Release any resource we're holding
			delete m_ptr;

			// Transfer ownership of a.m_ptr to m_ptr
			m_ptr = a.m_ptr;
			a.m_ptr = nullptr;

			return *this;
		}

		~AutoPtr5()
		{
			delete m_ptr;
		}
	private:
		T* m_ptr;
	};

	template <typename T>
	class DynamicArray
	{
	private:
		T* m_array;
		int m_length;

	public:
		DynamicArray(int length)
			: m_array(new T[length]), m_length(length)
		{
		}

		~DynamicArray()
		{
			delete[] m_array;
		}

		DynamicArray(const DynamicArray& arr) = delete;

		DynamicArray& operator=(const DynamicArray& arr) = delete;

		DynamicArray(DynamicArray&& arr) noexcept
			: m_array(arr.m_array), m_length(arr.m_length)
		{
			arr.m_length = 0;
			arr.m_array = nullptr;
		}

		DynamicArray& operator=(DynamicArray&& arr) noexcept
		{
			if (&arr == this)
				return *this;

			delete[] m_array;

			m_length = arr.m_length;
			m_array = arr.m_array;

			arr.m_length = 0;
			arr.m_array = nullptr;

			return *this;
		}

		int getLength() const { return m_length; }
		T& operator[](int index) { return m_array[index]; }
		const T& operator[](int index) const { return m_array[index]; }
	};

	class Timer
	{

	public:
		void reset()
		{
			m_beg = Clock::now();
		}

		double elapsed() const
		{
			return std::chrono::duration_cast<Second>(Clock::now() - m_beg).count();
		}
	private:
		using Clock = std::chrono::high_resolution_clock;
		using Second = std::chrono::duration<double, std::ratio<1>>;

		std::chrono::time_point<Clock> m_beg = Clock::now();
	};

	DynamicArray<int> cloneArrayAndDouble(const DynamicArray<int>& arr)
	{
		DynamicArray<int> dbl(arr.getLength());
		for (int i = 0; i < arr.getLength(); i++)
			dbl[i] = arr[i] * 2;

		return dbl;
	}

	template <class T>
	void swapCopy(T& a, T& b)
	{
		T tmp(std::move(a));
		a = std::move(b);
		b = std::move(tmp);
	}

	class MoveClass
	{
	public:
		MoveClass() = default;

		MoveClass(int resource)
			: m_resource(new int(resource)) {}

		// Copy constructor
		MoveClass(const MoveClass& that)
		{
			if (that.m_resource != nullptr)
				m_resource = new int(*that.m_resource);
		}

		// Move constructor
		MoveClass(MoveClass&& that) noexcept
			: m_resource(that.m_resource)
		{
			that.m_resource = nullptr;
		}

		~MoveClass()
		{
			std::cout << "destroying " << *this << '\n';

			delete m_resource;
		}

		friend std::ostream& operator<<(std::ostream& os, const MoveClass& moveClass)
		{
			os << "MoveClass(";

			if (moveClass.m_resource == nullptr)
			{
				os << "empty";
			}
			else
			{
				os << *moveClass.m_resource;
			}

			os << ')';

			return os;
		}
	private:
		int* m_resource{};
	};

	class CopyClass
	{
	public:
		CopyClass() = default;

		CopyClass(const CopyClass& that)
			: m_throw(that.m_throw)
		{
			if (m_throw)
				throw std::runtime_error("abort!");
		}
	public:
		bool m_throw{};
	};

	std::unique_ptr<Resource> createResource()
	{
		return std::make_unique<Resource>();
	}

	void takeOwnership(std::unique_ptr<Resource> res)
	{
		if (res)
			std::cout << *res << '\n';
	}

	void useResource(Resource* res)
	{
		if (res)
			std::cout << *res << '\n';
		else
			std::cout << "No resource\n";
	}


	void printFraction(const Fraction* ptr)
	{
		if (ptr)
			std::cout << *ptr << '\n';
		else
			std::cout << "No fraction\n";
	}

	class Person
	{
	public:
		Person(std::string_view name)
			: m_name(name)
		{
			std::cout << m_name << " created\n";
		}

		~Person()
		{
			std::cout << m_name << " destroyed\n";
		}

		friend bool partnerUp(std::shared_ptr<Person>& p1, std::shared_ptr<Person>& p2)
		{
			if (!p1 || !p2)
				return false;

			p1->m_partner = p2;
			p2->m_partner = p1;

			std::cout << p1->m_name << " is now partnered with " << p2->m_name << '\n';

			return true;
		}

		const std::shared_ptr<Person> getPartner() const { return m_partner.lock(); }
		std::string_view getName() const { return m_name; }
	private:
		std::string m_name;
		std::weak_ptr<Person> m_partner;
	};

	std::weak_ptr<Resource> getWeakPtr()
	{
		auto ptr = std::make_shared<Resource>();
		return std::weak_ptr(ptr);
	}

	/*Resource* getDumbPtr()
	{
		auto ptr = std::make_unique<Resource>();
		return ptr.get();
	}*/

	int cmain()
	{
		return 0;
	}
}

namespace chapter21
{
	template <typename T>
	inline std::string ToString(T x)
	{
		std::ostringstream ostream;
		ostream << x;
		return ostream.str();
	}

	template <typename T>
	inline bool FromString(const std::string& string, T& x)
	{
		std::istringstream istream(string);
		return !(istream >> x).fail();
	}

	int cmain()
	{

		return 0;
	}
}

namespace chapter23
{
	bool isValidName(std::string_view name)
	{
		return std::ranges::all_of(name, [](char ch) {
			return (std::isalpha(ch) || std::isspace(ch));
			});
	}

	bool inputMatches(std::string_view input, std::string_view pattern)
	{
		if (input.length() != pattern.length())
			return false;

		static const std::unordered_map<char, int(*)(int)> validators{
			{ '#', &std::isdigit },
			{ '_', &std::isspace },
			{ '@', &std::isalpha },
			{ '?', [](int) { return 1; } }
		};

		return std::ranges::equal(input, pattern, [](char ch, char mask) -> bool {
			if (auto found = validators.find(mask); found != validators.end())
			{
				return (*found->second)(ch);
			}
			else
			{
				return ch == mask;
			}
			});
	}

	std::optional<int> extractAge(std::string_view age)
	{
		int result{};
		auto end = age.data() + age.length();

		if (std::from_chars(age.data(), end, result).ptr != end)
			return {};

		if (result <= 0)
			return {};

		return result;
	}

	int cmain()
	{
		std::fstream iofile{ "Sample.txt", std::ios::in | std::ios::out };

		if (!iofile)
		{
			std::cerr << "wsdfw";
			return 1;
		}

		char chChar{};

		while (iofile.get(chChar))
		{
			switch (chChar)
			{
			case 'a':
			case 'e':
			case 'i':
			case 'o':
			case 'u':
			case 'A':
			case 'E':
			case 'I':
			case 'O':
			case 'U':
				iofile.seekg(-1, std::ios::cur);

				iofile << '#';

				iofile.seekg(iofile.tellg(), std::ios::beg);

				break;
			}
		}

		return 0;
	}
}

template <class TL, class TR>
constexpr auto circAdd(
	const TL lhs,
	const TR rhs,
	const decltype(lhs + rhs) rmin = 0,
	const decltype(lhs + rhs) rmax = 360)
{
	auto result = lhs + rhs;
	auto range = rmax - rmin;
	while (result >= rmax)	result -= range;
	while (result < rmin)	result += range;
	return result;
}

template <class TL, class TR>
constexpr auto circSub(
	const TL lhs,
	const TR rhs,
	const decltype(lhs + rhs) rmin = 0,
	const decltype(lhs + rhs) rmax = 360)
{
	auto result = lhs - rhs;
	auto range = rmax - rmin;
	while (result >= rmax)	result -= range;
	while (result < rmin)	result += range;
	return result;
}

template <class TL, class TR>
constexpr auto circMul(
	const TL lhs,
	const TR rhs,
	const decltype(lhs + rhs) rmin = 0,
	const decltype(lhs + rhs) rmax = 360)
{
	auto result = lhs * rhs;
	auto range = rmax - rmin;
	while (result >= rmax)	result -= range;
	while (result < rmin)	result += range;
	return result;
}

template <class TL, class TR>
constexpr auto circDiv(
	const TL lhs,
	const TR rhs,
	const decltype(lhs + rhs) rmin = 0,
	const decltype(lhs + rhs) rmax = 360)
{
	auto result = lhs / rhs;
	auto range = rmax - rmin;
	while (result >= rmax)	result -= range;
	while (result < rmin)	result += range;
	return result;
}

template <class TL, class TR>
constexpr auto circShortDist(
	const TL lhs,
	const TR rhs,
	const decltype(lhs + rhs) rmin = 0,
	const decltype(lhs + rhs) rmax = 360
)
{
	auto a = circSub(rhs, lhs, rmin, rmax);
	auto b = circSub(lhs, rhs, rmin, rmax);
	return std::min(a, b);
}

template <class TL, class TR>
constexpr auto circShortDiff(
	const TL lhs,
	const TR rhs,
	const decltype(lhs + rhs) rmin = 0,
	const decltype(lhs + rhs) rmax = 360
)
{
	auto a = circSub(rhs, lhs, rmin, rmax);
	auto b = circSub(lhs, rhs, rmin, rmax);
	if (b > a)
		return a;
	else
		return -b;
}

int main()
{
	
}
