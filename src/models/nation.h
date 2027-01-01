#ifndef NATION_H
#define NATION_H

#include <vector>
#include "models/group.h"
#include "models/locale.h"
#include "models/stats.h"

struct NationStats {
    int nat_morale;
    int nat_warWeariness;
    int nat_manpower;
    int nat_gold;
    int nat_training;
    int nat_stratResources;
};


class Nation {
private:
    NationStats stats;
    //std::vector<Group> nat_units;
    //std::vector<Locale> nat_locales;
    uint16_t id;
    std::vector<Relation> relations;
    

public:
    std::string name;
    std::string description;
    void tickAI();
    void chooseFocus();
    inline uint16_t getID() const {return id;}
};




#endif
