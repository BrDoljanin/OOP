// Zadatak 4: u programu je sest gresaka.
// Tri javlja kompajler, a tri se vide tek kad se program pokrene.
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

class Enemy {
protected:
    std::string name;
public:
    Enemy(const std::string& n) : name(n) {}
    // destruktor treba biti virtual
    virtual ~Enemy() {}
    virtual void update() = 0;
    const std::string& get_name() const { return name; }
};

class Goblin : public Enemy {
public:
    Goblin() : Enemy("Goblin") {}
    ~Goblin() { std::cout << "~Goblin\n"; }
    void update() override { std::cout << "Goblin trci\n"; }
};

class Bat : public Enemy {
public:
    Bat() : Enemy("Bat") {}
    ~Bat() { std::cout << "~Bat\n"; }
    void fly() { std::cout << "Bat leti\n"; }
    //moramo pisati update jer je klasa apstraktna
    void update() override { fly(); };
};

std::unique_ptr<Enemy> spawn(const std::string& type) {
    if (type == "goblin") return std::make_unique<Goblin>();
    if (type == "bat") return std::make_unique<Bat>();
    throw std::invalid_argument("nepoznat neprijatelj: " + type);
}

int main() {
    //lista nemoze kopirat unique_ptr
    std::vector<std::unique_ptr<Enemy>> enemies;
    enemies.push_back(spawn("goblin"));
    enemies.push_back(spawn("bat"));

    auto boss = spawn("goblin");
    // u target nemozemo spremit referencu na boss jer nakon std::move(boss), boss postaje nullptr pa ce i target biti nullptr
    Enemy* target = boss.get();
    enemies.push_back(std::move(boss));
    // moramo zvati target->get_name jer je boss nullptr
    std::cout << "boss: " << target->get_name() << '\n';

    for (const auto& e : enemies)
        e->update();
    std::cout << "meta: " << target->get_name() << '\n';

    try {
        enemies.push_back(spawn("dragon"));
    }
    catch (const std::invalid_argument& e) {
        std::cout << "nepoznat tip: " << e.what() << '\n';
    }
    catch (const std::exception& e) {
        std::cout << "nesto nije u redu\n";
    }
    //std::exception hvata svaki throw jer je bazna klasa, pa invalid_argument nece nikada bit iskoristen
}

/* Ocekivani ispis nakon ispravljanja:
boss: Goblin
Goblin trci
Bat leti
Goblin trci
meta: Goblin
nepoznat tip: nepoznat neprijatelj: dragon
~Goblin
~Bat
~Goblin
*/
