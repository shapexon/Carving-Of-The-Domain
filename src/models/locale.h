#ifndef LOCALE_H
#define LOCALE_H
#include "models/building.h"
#include "models/nation.h"
#include <vector>

class Locale {
private:
    std::vector<Building> buildingList;

public:
    Locale();
};

class City : public Locale {
private:
    uint16_t ownerId;

public:
    std::string name;
    std::string description;
    int population;

};


#endif