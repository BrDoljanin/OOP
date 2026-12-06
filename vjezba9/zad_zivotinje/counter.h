#pragma once

class Animal;

class Counter
{

	int c = 0;
	
public:

	void add(const Animal& animal);
	int total_legs() const;
};