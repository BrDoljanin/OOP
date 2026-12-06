#pragma once
#include <string>
using namespace std;
class Animal
{

public:
	virtual ~Animal() = default;
	virtual int noge() const = 0;
	virtual string vrsta() const = 0;

};