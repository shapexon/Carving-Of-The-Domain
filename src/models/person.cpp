#include "models/person.h"

void Person::GenerateStats(Nation *origin, Role role) {
    this->origin = origin;
    this->role = role;
}

Person::Person() {

}

Person::~Person() {
    
}