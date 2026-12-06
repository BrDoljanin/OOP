#pragma once
#include<string>
#include "animal.h"

class Insect : public Animal
{
public:

	int noge() const override
	{

		return 6;

	}

};

class Cockroach : public Insect
{
public:

	string vrsta() const override
	{

		return "zohar";

	}

};