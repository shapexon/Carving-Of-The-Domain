#include "world-generator/map.h"



void Map::loadMapHeight(std::string fileName) {
    int wGet, hGet;
    int bytesPerPixel;

    // Load png image
    unsigned char *data = stbi_load(fileName.c_str(), &wGet, &hGet, &bytesPerPixel, 1);

    if ( data == NULL ) {
        throw std::runtime_error("Heightmap failed to load, check assets/world-assets/map-config.json");
    }
    width = wGet;
    height = hGet;
    map.resize(width * height);
    for ( int i = 0; i < width * height; i++ ) {
        map[i].elevation = data[i];
    }

    stbi_image_free(data);
}


void Map::loadRoadsAndRivers(std::string fileName) {
    int wGet, hGet;
    int bytesPerPixel;

    // Load png image
    unsigned char *data = stbi_load(fileName.c_str(), &wGet, &hGet, &bytesPerPixel, 4);

    if ( data == NULL ) {
        throw std::runtime_error("Road/River file did not load, check assets/world-assets/map-config.json");
    }

    for ( int i = 0; i < width * height; i ++ ) {        
        const unsigned char* pixel = data + static_cast<size_t>(i) * 4;;
        unsigned char r = pixel[0], g = pixel[1], b = pixel[2], a = pixel[3];  
        if (a < 128) continue;
        if (r == 255 && g == 255 && b == 255) {
            map[i].river = true;
        }
        else if (r == 255) {
            map[i].bridge = true;
        } 
        else if (r == 0 && g == 0 && b == 0) {
            map[i].road = true;
        }
        
    }

    stbi_image_free(data);
}

void Map::loadBiomes(std::string fileName) {
    int wGet, hGet;
    int bytesPerPixel;

    // Load png image
    unsigned char *data = stbi_load(fileName.c_str(), &wGet, &hGet, &bytesPerPixel, 4);

    if ( data == NULL ) {
        throw std::runtime_error("Biome file did not load, check assets/world-assets/map-config.json");
    }

    for ( int i = 0; i < width * height; i += 4 ) {        
        const unsigned char *pixel = data + i;
        unsigned char r = pixel[0], g = pixel[1], b = pixel[2], a = pixel[3];
        if (r == 255 && g == 255 && b == 255 && a == 255) {
            map[i].river = true;
        }
        else if  (r == 255 && a == 255) {
            map[i].bridge = true;
        } 
        else if (r == 0 && g == 0 && b == 0 && a == 255) {
            map[i].road = true;
        }
        
    }

    stbi_image_free(data);
}


void Map::loadMap() {

    std::ifstream f("assets/world-assets/map-config.json");
    if (!f.is_open()) {
        throw std::runtime_error("Could not open map-config.json (check path and working directory)");
    }
    json config = json::parse(f);

    loadMapHeight(config["elevation"]);
    sealevel = static_cast<Uint8>(config["sea-level"]);

    loadRoadsAndRivers(config["roads-and-rivers"]);

    //loadBiomes(config["biomes"]);
}


MapNode Map::getNode(int x, int y) const {
    return map[(y * width) + x];
}

std::pair<int, int> Map::getCoords(int i) const {
    return std::make_pair((i % width), (i / width));
}

Map::Map() {}