// Zadatak 3: prije pokretanja napisite sto ce program ispisati.
#include <iostream>
#include <stdexcept>
#include <string>

class Trace {
    std::string name;
public:
    Trace(const std::string& n) : name(n) { std::cout << "+" << name << ' '; }
    ~Trace() { std::cout << "-" << name << ' '; }
};

void load_enemies() {
    Trace c("c");
    throw std::runtime_error("nema neprijatelja");
    std::cout << "load_enemies kraj ";
}

void load_map() {
    Trace b("b");
    load_enemies();
    std::cout << "load_map kraj ";
}

void load_level() {
    Trace a("a");
    try {
        load_map();
    }
    catch (const std::invalid_argument& e) {
        std::cout << "| load_level: " << e.what() << ' ';
    }
    std::cout << "load_level kraj ";
}

int main() {
    try {
        load_level();
    }
    catch (const std::logic_error& e) {
        std::cout << "| main logic_error: " << e.what() << ' ';
    }
    catch (const std::exception& e) {
        std::cout << "| main exception: " << e.what() << ' ';
    }
    std::cout << "| kraj\n";
}

// +a +b +c -a -b -c | main logic_error: nema neprijatelja | kraj 
// const std::logic_error& hvata throw jer je prvi koji ga moze uhvatit (da nema njega exception & bih uhvatio throw)


// +a +b +c -b -c | load_level: nema neprijatelja | load_level kraj -a | kraj

// +a +b +c -a -b -c | main excpetion: nema neprijatelja | kraj 


