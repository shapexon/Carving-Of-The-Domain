#ifndef TEXTURE_H
#define TEXTURE_H


#include <SDL3/SDL_gpu.h>
#include <string>
#include <map>

class TextureBoss {
private:
    SDL_GPUDevice *device;
    std::unordered_map<std::string, SDL_GPUTexture *> textures;
public:
    void drawTexture();
    void texture(const char* filename);
    TextureBoss(SDL_GPUDevice *d);
    ~TextureBoss();
    void clean();
    SDL_GPUTexture *createTexture(const char *name) {
    SDL_GPUTexture *getTexture(const char *name);

};                



#endif