// Vjezba 8, zadatak 4: napisite klase Item, Book, Film, Member i Library iznad main.

#include <iostream>
#include <string>
#include <vector>
using namespace std;
// ovdje napisite klase

class Item 
{

protected:
    string naslov;

public:
    Item(const string& n) : naslov(n) {}

    virtual ~Item() = default;

    virtual void print() const = 0;


};

class Book : public Item 
{

    string autor;

public:
    Book(const string& n, const string a) : Item(n), autor(a) {}

    void print() const override
    {
    
        cout << naslov << "(" << autor << ")";
    
    }

};

class Film : public Item 
{

    int trajanje;

public:

    Film(const string& n, int t) : Item(n), trajanje(t) {}

    void print() const override
    {
    
        cout << naslov << " [" << trajanje << " min]";
    
    }

};


class Member 
{

    string ime;
    vector<Item*> itemi;

    friend class Library;

public:
    Member(const string& i) : ime(i) {}

    void print() const 
    {
    
        cout << ime << ":";
        for (Item* item : itemi) 
        {
            
            cout << " ";
            item->print();

        
        }
        cout << '\n';
    
    }

};

class Library
{
    vector<Item*> itemi;

public:
    void add(Item* item)
    {
        
        itemi.push_back(item);
    
    }

    bool lend(int index, Member& member) 
    {
        
        if(index < 0 || index >= itemi.size())
        {
            
            return false;
        
        }
        else 
        {
        
            member.itemi.push_back(itemi[index]);
            itemi.erase(itemi.begin() + index);
            return true;
        
        }
    
    }
    bool take_back(Member& member, int index)
    {

        if (index < 0 || index >= member.itemi.size())
        {

            return false;

        }
        else
        {

            itemi.push_back(member.itemi[index]);
            member.itemi.erase(member.itemi.begin() + index);
            return true;

        }

    }
    void print() const
    {
    
        cout << "knjiznica: ";
        for(Item* item : itemi)
        {
        
            cout << " ";
            item->print();
        
        }
        cout << '\n';
    }

};
int main()
{
    Book dune("Dina", "Frank Herbert");
    Film dune_film("Dina", 155);
    Book odyssey("2001: Odiseja u svemiru", "Arthur C. Clarke");

    Library lib;
    lib.add(&dune);
    lib.add(&dune_film);
    lib.add(&odyssey);
    lib.print();

    Member ana("Ana");
    lib.lend(1, ana);
    std::cout << lib.lend(5, ana) << '\n';
    lib.print();
    ana.print();

    lib.take_back(ana, 0);
    lib.print();
    ana.print();
    return 0;
}

/*
Ocekivani ispis:

    knjiznica: Dina (Frank Herbert) Dina [155 min] 2001: Odiseja u svemiru (Arthur C. Clarke)
    0
    knjiznica: Dina (Frank Herbert) 2001: Odiseja u svemiru (Arthur C. Clarke)
    Ana: Dina [155 min]
    knjiznica: Dina (Frank Herbert) 2001: Odiseja u svemiru (Arthur C. Clarke) Dina [155 min]
    Ana:
*/
