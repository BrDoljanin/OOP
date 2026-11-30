// Vjezba 8, zadatak 3: napisite klase Vehicle, Car i Truck iznad main.

#include <iostream>
#include <string>
#include <vector>
using namespace std;
// ovdje napisite klase
class Vehicle
{

    string name;
    double km;
    double potrosnja;

public:
    Vehicle(const string& n, double ud, double trosnja) : name(n), km(ud), potrosnja(trosnja) {}

    virtual ~Vehicle() = default;

    virtual double consumption() const
    {
    
        return potrosnja;
    
    }

    double fuel() const
    {
    
        return km * consumption() / 100.00;
    
    }

    virtual void print() const
    {
    
        cout << name << ": " << fuel() << " l";
    
    }
};

class Car : public Vehicle 
{

    bool eco;

public:
    Car(const string& n, double ud, double trosnja, bool je_eco) : Vehicle(n, ud, trosnja), eco(je_eco) {}
    
    double consumption() const override 
    {
    
        double c = Vehicle::consumption();
        if (eco)
        {

            return c * 0.8;

        }
        return c;
    
    }
};

class Truck : public Vehicle
{

    int tone;


public:

    Truck(const string& n, double ud, double trosnja, int t) : Vehicle(n, ud, trosnja), tone(t) {}

    double consumption() const override
    {

        return Vehicle::consumption() + 2 * tone;

    }

    void print() const override
    {

        Vehicle::print();
        cout << "(teret: " << tone << " t)";

    }
};


int main()
{
    // Car: ime, kilometri, osnovna potrosnja (l/100 km), eco nacin
    Car clio("Clio", 200, 6.0, false);
    Car yaris("Yaris", 200, 6.0, true);
    // Truck: ime, kilometri, osnovna potrosnja (l/100 km), teret u tonama
    Truck iveco("Iveco", 300, 20.0, 5);

    std::vector<Vehicle*> fleet = {&clio, &yaris, &iveco};

    double total = 0;
    for (Vehicle* v : fleet) {
        v->print();
        std::cout << '\n';
        total += v->fuel();
    }
    std::cout << "ukupno: " << total << " l\n";
    return 0;
}

/*
Ocekivani ispis:

    Clio: 12 l
    Yaris: 9.6 l
    Iveco: 90 l (teret 5 t)
    ukupno: 111.6 l
*/
