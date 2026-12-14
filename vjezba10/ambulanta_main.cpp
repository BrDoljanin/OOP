//// Program za testiranje: zadatak 3
//// Strukturu Patient i klasu Clinic napisite iznad funkcije print.
//#include <iostream>
//#include <queue>
//#include <stdexcept>
//#include <string>
//using namespace std;
//
//class Patient 
//{
//public:
//    string name; 
//    int urgency = 0;
//    bool operator < (const Patient& other) const
//    {
//    
//        return urgency < other.urgency;
//    
//    }
//};
//class Clinic 
//{
//
//    queue<Patient> norm_queue;
//    priority_queue<Patient> prio_queue;
//
//public:
//
//    void arrive(const string& ime) 
//    {
//    
//        norm_queue.push(Patient{ ime, 0 });
//    
//    }
//
//    void arrive_urgent(const string& ime, int h)
//    {
//    
//        prio_queue.push(Patient{ ime, h });
//    
//    }
//
//    Patient next() 
//    {
//    
//        if (!prio_queue.empty()) 
//        {
//        
//            Patient p = prio_queue.top();
//            prio_queue.pop();
//            return p;
//        
//        }
//
//        if (!norm_queue.empty())
//        {
//
//            Patient p = norm_queue.front();
//            norm_queue.pop();
//            return p;
//
//        }
//        throw std::logic_error("niko ne ceka");
//    }
//    int waiting() const 
//    {
//    
//        return norm_queue.size() + prio_queue.size();
//    
//    }
//};
//
//void print(const Patient& p) {
//    std::cout << "pregled: " << p.name << " (" << p.urgency << ")\n";
//}
//
//int main() {
//    Clinic clinic;
//    clinic.arrive("Ana");
//    clinic.arrive("Marko");
//    clinic.arrive_urgent("Ivo", 3);                     // ime, hitnost
//    clinic.arrive("Petra");
//    clinic.arrive_urgent("Lucija", 5);
//    std::cout << "ceka: " << clinic.waiting() << '\n';
//
//    print(clinic.next());
//    print(clinic.next());
//    clinic.arrive_urgent("Tomislav", 4);
//    while (clinic.waiting() > 0)
//        print(clinic.next());
//
//    try {
//        clinic.next();
//    } catch (const std::logic_error& e) {
//        std::cout << "greska: " << e.what() << '\n';
//    }
//}
//
///* Ocekivani ispis:
//ceka: 5
//pregled: Lucija (5)
//pregled: Ivo (3)
//pregled: Tomislav (4)
//pregled: Ana (0)
//pregled: Marko (0)
//pregled: Petra (0)
//greska: nitko ne ceka
//*/
