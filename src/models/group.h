#ifndef GROUP_H
#define GROUP_H
#include "models/person.h"
#include <vector>

class Group {

private:
    Person leader;
    std::vector<Person> personList;


public:
    double x;
    double y;
    Group();
    void disband();
};

class Land_Group : private Group {

};

class Water_Group : private Group {

};


#endif
