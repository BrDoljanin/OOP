#pragma once
#include<string>
#include "animal.h"

class Spider : public Animal 
{
public:

	int noge() const override
	{
	
		return 8;
	
	}

};

class Tarantula: public Spider
{
public:

	string vrsta() const override
	{

		return "tarantula";

	}

};