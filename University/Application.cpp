#include <iostream>
#include <vector>

class A 
{
public:
	A() { std::cout << "Default constructor\n"; }
	A(const A& a) { std::cout << "Copy constructor\n"; }
	A(A&& a) noexcept { std::cout << "Move constructor\n"; }
	~A() { std::cout << "Destructor\n"; }

	A& operator=(const A& a) { std::cout << "Copy assignment\n"; return *this; }
	A& operator=(A&& a) noexcept { std::cout << "Move assignment\n"; return *this; }
};

void f1(A a) 
{ 
	/*...*/ 
}

void f2(const A& a)
{ 
	/*...*/ 
}

A&& f3()
{
	return A(); 
}

int main() 
{
	A a1;	// default

	A a2 = a1;	// copy cons

	A a3(a1);	// copy cons

	a3 = a2;	// copy assign

	A a4(std::move(a1));	// move cons

	A a5 = std::move(a2);	// move cons

	a5 = std::move(a4);	// move assign

	std::vector<A> v(1);	// default cons

	f1(a5);	// copy cons

	f2(a5);	// none

	A a6 = f3();	// default cons, move cons

	for (A e : v)	// copy cons
	{ 
		/*...*/ 
	} 

	for (A& e : v) // none
	{ 
		/*...*/ 
	}
}