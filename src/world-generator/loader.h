#ifndef LOADER_H
#define LOADER_H

#include "world-generator/map.h"
#include "models/nation.h"
#include <vector>
#include <nlohmann/json.hpp>

using nlohmann::json;


inline void loadNations(std::vector<Nation> *nationList) {
    std::ifstream f("assets/data/nations.json");
    json data = json::parse(f);

    for ( auto &n : data["nations"]) {
        Nation nation;
        nation.name = n["name"];
    }
}


inline void createGame(std::vector<Nation> *nationList) {
    //loadNations(nationList);
}
    




#endif