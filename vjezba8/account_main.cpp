// Vjezba 8, zadatak 5: napisite klase Account, SavingsAccount i CurrentAccount iznad funkcija.

#include <iostream>
#include <string>
#include <vector>
using namespace std;
// ovdje napisite klase
class Account 
{

    string vlasnik;
    double stanje;

protected:
    void change(double iznos) 
    {
        
        stanje += iznos;
    
    }

    double ispis() const 
    {
    
        return stanje;
    
    }

public:
    Account(const string& n, double i) : vlasnik(n), stanje(i) {};

    virtual ~Account() = default;
    
    virtual bool withdraw(double iznos) 
    {
    
        if(iznos < 0 || stanje - iznos < 0)
        {
        
            return false;
        
        }
        else
        {
        
            change(-iznos);
            return true;

        }
       
    }

    virtual void print() const
    {
        
        cout << vlasnik << ": " << stanje << '\n';
    
    }

    virtual void month_end() {};

};

class SavingsAccount : public Account 
{

    double kamata;

public:
    SavingsAccount(const string& vl, double st, double km) : Account(vl, st), kamata(km) {}

    void month_end() override
    {
    
        change(ispis() * kamata);
    
    }

};

class CurrentAccount : public Account
{
    
    double limit;

public:
    CurrentAccount(const string& vl, double st, double lm) : Account(vl, st), limit(lm) {}

    bool withdraw(double iznos) override
    {

        if (iznos < 0 || ispis() - iznos < -limit)
        {
            
            return false;
        
        }
        else
        {
        
            change(-iznos);
            return true;
        
        }

    }

};
void end_by_value(Account a) { a.month_end(); }
void end_by_ref(Account& a) { a.month_end(); }

int main()
{
    // SavingsAccount: vlasnik, pocetno stanje, kamatna stopa
    SavingsAccount ana("Ana", 1000, 0.01);
    // CurrentAccount: vlasnik, pocetno stanje, dopusteni minus
    CurrentAccount marko("Marko", 100, 500);

    std::vector<Account*> accounts = {&ana, &marko};

    for (Account* a : accounts)
        std::cout << a->withdraw(300) << ' ';
    std::cout << '\n';
    for (Account* a : accounts)
        a->print();

    end_by_value(ana);
    ana.print();
    end_by_ref(ana);
    ana.print();
    return 0;
}

/*
Ocekivani ispis:

    1 1
    Ana: 700
    Marko: -200
    Ana: 700
    Ana: 707
*/
