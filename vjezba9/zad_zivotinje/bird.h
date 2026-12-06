#pragma once
#include<string>
#include "animal.h"

class Bird : public Animal
{
public:

	int noge() const override
	{

		return 2;

	}

};

class Sparrow : public Bird
{
public:
	string vrsta() const override
	{

		return "vrabac";

	}

};