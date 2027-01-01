#ifndef RENDERER_H
#define RENDERER_H

#include <SDL3/SDL_gpu.h>
#include <iostream>
#include <map>
#include "control/camera.h"
#include "external/glm/glm.hpp"
#include "external/glm/gtc/matrix_transform.hpp"



void *loadShaderFile(const char *filename, size_t *bytes);

struct Vertex {
    glm::vec3 pos;
    glm::vec4 col;
};

struct Triangle {
    Vertex vertices[3];
};

struct VertexShaderInfo {
    char *name;
};

struct FragmentShaderInfo {
    char *name;
};



class Renderer {
private:
    SDL_Window *window = NULL;
    SDL_GPUDevice *device = NULL;
    std::unordered_map<std::string, SDL_GPUGraphicsPipeline*> pipelines;
    SDL_GPUBuffer *mapIndexBuffer;
    SDL_GPUBuffer *mapVertexBuffer;
    Camera *camera;
    std::vector<Vertex> mapVertices;
    size_t mapIndexCount;


public:
    void draw();
    void shutdown();
    void init(SDL_Window *w, Camera *c);
    SDL_GPUShader *loadShader(const char *name, SDL_GPUShaderStage, Uint32, Uint32, Uint32, Uint32);
    SDL_GPUGraphicsPipeline *initPipe(const char *vertName, const char *fragName);
    ~Renderer();
    void addMapNode(int x, int y, int elev);
    void uploadMap(int w, int h);
          
};

#endif