// Program za testiranje: zadatak 1
// Klase Enemy, Goblin, Bat, Ghost i Level te funkciju spawn napisite iznad funkcije main.
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>
#include <algorithm>
using namespace std;

class Enemy
{
protected:
	string name;
	int health;

public:

	Enemy(const string& s, int hp) : name(s), health(hp) {}

	virtual ~Enemy()
	{

		cout << name << " nestaje" << '\n';

	}

	virtual int take_damage(int d)
	{

		health -= d;
		if (health < 0)
		{

			health = 0;

		}
		return health;

	}

	void print() const
	{

		cout << name << " " << health << '\n';

	}

	bool dead() const
	{

		return health == 0;

	}

};

class Goblin : public Enemy
{

public: Goblin() : Enemy("goblin", 20) {}

};

class Bat : public Enemy
{

	int hits = 0;

public:

	Bat() : Enemy("bat", 15) {}


	int take_damage(int d)
	{
		hits++;

		if (hits % 2 == 0)
		{

			health -= d;

			cout << name << " " << health << '\n';

		}
		else
		{

			cout << name << " izbjegne udarac \n";
			
		}
		if (health < 0)
		{

			health = 0;

		}

		return health;
	}


};
class Ghost : public Enemy
{
public:
	Ghost() : Enemy("ghost", 30) {}

	int take_damage(int d)
	{

		health = health - (d / 2);
		if (health < 0)
		{

			health = 0;

		}
		return health;
	}

};

class Level
{

	vector<unique_ptr<Enemy>> enemies;

public:


	void add(unique_ptr<Enemy> e)
	{

		enemies.push_back(move(e));

	}


	void print()
	{

		for (const auto& a : enemies)
		{

			a->print();

		}

	}


	void explode(int d)
	{

		for (const auto& a : enemies)
		{

			a->take_damage(d);

		}

		enemies.erase(

			remove_if(enemies.begin(), enemies.end(), [](const auto& e)
				{

					return e->dead();

				}),
			enemies.end());

	}
};

unique_ptr<Enemy> spawn(const string& name)
{

	if (name == "goblin") { return make_unique<Goblin>(); }
	if (name == "bat") { return make_unique<Bat>(); }
	if (name == "ghost") { return make_unique<Ghost>(); }
	throw invalid_argument("nepoznat neprijatelj: " + name);

}



int main() {
	Level level;
	level.add(spawn("goblin"));
	level.add(spawn("bat"));

	auto ghost = spawn("ghost");
	level.add(std::move(ghost));
	level.print();

	std::cout << "--- bomba 12\n";
	level.explode(12);
	level.print();

	std::cout << "--- bomba 12\n";
	level.explode(12);
	level.print();

	try {
		level.add(spawn("dragon"));
	}
	catch (const std::invalid_argument& e) {
		std::cout << e.what() << '\n';
	}

	// Level copy = level;     // ne smije se prevesti

	std::cout << "--- kraj\n";
}

/* Ocekivani ispis:
Goblin (20)
Bat (15)
Ghost (30)
--- bomba 12
Goblin (8)
Bat (15)
Ghost (24)
--- bomba 12
Goblin nestaje
Bat (3)
Ghost (18)
nepoznat neprijatelj: dragon
--- kraj
Bat nestaje
Ghost nestaje
*/
