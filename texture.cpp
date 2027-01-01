#include "rendering/texture.h"	
    


void TextureBoss::drawTexture() {
    
}


SDL_GPUTexture *TextureBoss::createTexture(const char *name) {
    SDL_GPUTextureCreateInfo tex_info = {
        .type   = SDL_GPU_TEXTURETYPE_2D,
        .format = SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM,
        .usage  = SDL_GPU_TEXTUREUSAGE_SAMPLER,         /* sample in shaders */
        .width  = 512,
        .height = 512,
        .layer_count_or_depth = 1,
        .num_levels           = 1,   /* no mipmaps (set higher for mipmaps) */
        .sample_count         = SDL_GPU_SAMPLECOUNT_1,
        .props                = 0
    };
    SDL_GPUTexture *tex = SDL_CreateGPUTexture(device, &tex_info);
    if ( tex == NULL ) {
        throw std::runtime_error("Error creating texture: " + std::string(name) + std::string(SDL_GetError()));
    }
    SDL_SetGPUTextureName(device, tex, name);

    return tex;

}

SDL_GPUTexture *TextureBoss::getTexture(const char *name) {
    
    auto it = textures.find(filename);


    SDL_GPUTexture *tex = SDL_CreateGPUTexture(device, SDL_GPUTextureCreateInfo)
    
    if (it == textures.end()) {
        tex = IMG_LoadTexture(d, filename);
        if ( tex == NULL ) {
            throw std::runtime_error("Texture failed to load: " + std::string(SDL_GetError()));
        }
        textures[filename] = tex;
    }
    else {
        tex = it->second;
    }
    return tex;
}


TextureBoss::TextureBoss(SDL_GPUDevice *d) {
    device = d;
}


TextureBoss::~TextureBoss() {
    clean();
}

void TextureBoss::clean() {
    for ( auto &it : textures ) {
        (it.second);
    }
    textures.clear();
}