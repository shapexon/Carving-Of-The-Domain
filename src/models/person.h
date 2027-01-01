#ifndef PERSON_H
#define PERSON_H
#include <string>
#include "models/role.h"

class Nation;

struct Person_Stats {
    // Personal stats
    int self_interest;
    int intelligence;
    int charisma;
    int bravery;
    int agression;

    // Command stats
    int command;
    int morale;
    int shock;
    int charge;
};

// Hidden stats for their true loyalty/outward loyalty
struct Person_Alignment {
    Nation *serves;
    int loyalty;
    int satisfaction;
    
};

class Person {
private:
    std::string name;
    int age;
    Person_Alignment alignment;
    Role role;
    Nation *origin;


public:
    Person();
    ~Person();
    void GenerateStats(Nation *n, Role r);

};


#endif