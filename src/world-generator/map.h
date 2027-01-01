#ifndef MAP_H
#define MAP_H

#include <string>
#include <vector>
#include <fstream>
#include <utility>
#include <iostream>
#include <nlohmann/json.hpp>
#include "external/stb_image.h"
#include <SDL3/SDL_pixels.h>

using nlohmann::json;



enum BIOME {
    PLAIN,
    PASTURE,
    FOREST_CONTINENTAL,
    FOREST_EVERGREEN,
    DEEP_FOREST_EVERGREEN,
    DEEP_FOREST_CONTINENTAL,
    FOREST_MIX,
    DEEP_FOREST_MIX,

};

enum LAND {
    FARMLAND,
    ORCHARD,
    MINE,
    FORTIFICATIONS,
    BLIGHTLAND,

};

struct MapNode {
    uint8_t elevation;
    bool river;
    bool road;
    bool bridge;
    bool cave;
    BIOME biome;
    LAND landType;
};


class Map {
private:
    std::vector<MapNode> map;
    int width;
    int height;
    Uint8 sealevel;

public:
    Map();
    void loadMapHeight(std::string fileName);
    void loadRoadsAndRivers(std::string fileName);
    void loadBiomes(std::string fileName);
    void loadMap();
    inline int getWidth() {return width;}
    inline int getHeight() {return height;}
    MapNode getNode(int x, int y) const;
    std::pair<int, int> getCoords(int i) const;
    inline Uint8 getSeaLevel() const {return sealevel;}
};

#endif