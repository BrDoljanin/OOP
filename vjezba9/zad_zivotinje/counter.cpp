#include "counter.h"
#include "animal.h"
#include <iostream>
using namespace std;

void Counter::add(const Animal& animal)
{

	cout << "dodan: " << animal.vrsta() << '\n';
	c += animal.noge();

}

int Counter::total_legs() const
{

	return c;

}