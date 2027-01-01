#include "control/renderer.h"


static Uint8 clamp8(float v) {
    return static_cast<Uint8>(std::clamp(v, 0.0f, 255.0f) + 0.5f);
}

// Multiply brightness: f < 1 darkens, f > 1 brightens. Alpha is untouched.
glm::vec4 shade(glm::vec4 c, float f) {
    return { clamp8(c.r * f), clamp8(c.g * f), clamp8(c.b * f), c.a };
}

// Blend between two colors: t = 0 gives a, t = 1 gives b.
glm::vec4 lerp(glm::vec4 a, glm::vec4 b, float t) {
    return { clamp8(a.r + (b.r - a.r) * t),
             clamp8(a.g + (b.g - a.g) * t),
             clamp8(a.b + (b.b - a.b) * t),
             255 };
}
glm::vec4 colorForElevation(Uint8 elev) {
constexpr Uint8 SEA = 99;   // sea level in your heightmap; tune by eye

    if (elev < SEA) {
        float t = elev / static_cast<float>(SEA);            // 0 = deepest, 1 = shoreline
        return lerp({10, 25, 80, 255}, {60, 130, 200, 255}, t);
    }

    float t = (elev - SEA) / static_cast<float>(255 - SEA);  // 0 = coast, 1 = highest peak
	t*=2;
    if (t < 0.35f) return lerp({70, 140, 60, 255},   {110, 150, 70, 255},   t / 0.35f);                 // lowland
    if (t < 0.75f) return lerp({110, 150, 70, 255},  {120, 105, 80, 255},   (t - 0.35f) / 0.40f);       // hills
    return                lerp({120, 105, 80, 255},  {245, 245, 245, 255},  (t - 0.75f) / 0.25f);       // mountains to snow
}

void Renderer::addMapNode(int x, int y, int elev) {
        glm::vec4 col = colorForElevation(elev) / 255.0f;
			/*if (map.getNode(x, y).river) {
				col = {10, 25, 80, 255};
			}
			if (map.getNode(x, y).road) {
				col = {0, 0, 0, 255};
			}
			if (map.getNode(x, y).bridge) {
				col = {255, 0, 0, 255};
			}*/
    Vertex v{{(float) x, (float) y, (float) elev}, col};
    mapVertices.push_back(v);
}




// Do after adding each map node
void Renderer::uploadMap(int w, int h) {

    std::vector<Uint32> indices;
    for (int y = 0; y < h - 1; y++) {
        for (int x = 0; x < w - 1; x++) {
            Uint32 i0 = y * w + x,       i1 = i0 + 1;
            Uint32 i2 = (y + 1) * w + x, i3 = i2 + 1;
            indices.insert(indices.end(), { i0, i1, i2,  i1, i3, i2 });
        }
    }

    mapIndexCount = indices.size();

    Uint32 totalSize = mapVertices.size() * sizeof(Vertex);
    Uint32 indexSize = mapIndexCount * sizeof(Uint32);

    // -- Create GPU Buffer (lives in GPU and recieves stuff from a transfer buffer) --
    SDL_GPUBufferCreateInfo vertInfo = {};
    vertInfo.usage = SDL_GPU_BUFFERUSAGE_VERTEX;
    vertInfo.size = totalSize;
    vertInfo.props = 0;

    if ( (mapVertexBuffer = SDL_CreateGPUBuffer(device, &vertInfo)) == NULL) {
        throw std::runtime_error("Bad buffer creation: " + std::string(SDL_GetError()));
    }

    SDL_GPUBufferCreateInfo indexInfo = {};
    indexInfo.usage = SDL_GPU_BUFFERUSAGE_INDEX;
    indexInfo.size = indexSize;
    indexInfo.props = 0;

    if ( (mapIndexBuffer = SDL_CreateGPUBuffer(device, &indexInfo)) == NULL) {
        throw std::runtime_error("Bad buffer creation: " + std::string(SDL_GetError()));
    }
    // -- Create Transfer Buffer (put stuff into it to upload to friend GPU) --
    SDL_GPUTransferBufferCreateInfo transInfo = {};
    transInfo.usage = SDL_GPU_TRANSFERBUFFERUSAGE_UPLOAD;
    transInfo.size = totalSize + indexSize;
    SDL_GPUTransferBuffer *transferBuffer = SDL_CreateGPUTransferBuffer(device, &transInfo);
    if (transferBuffer == NULL) {
        throw std::runtime_error("Bad buffer creation: " + std::string(SDL_GetError()));
    }


      
    SDL_GPUCommandBuffer *cmd = SDL_AcquireGPUCommandBuffer(device);
    if ( cmd == NULL) {
        throw std::runtime_error("Bad command buffer: " + std::string(SDL_GetError()));
    }



    // == Start copy pass ==
    SDL_GPUCopyPass *cp = SDL_BeginGPUCopyPass(cmd);


    Uint8 *map = (Uint8 *) SDL_MapGPUTransferBuffer(device, transferBuffer, false);
    if (map == NULL) {
        throw std::runtime_error("Bad buffer mapping: " + std::string(SDL_GetError()));
    }
    memcpy(map, mapVertices.data(), totalSize);
    memcpy(map + totalSize, indices.data(), indexSize);
    SDL_UnmapGPUTransferBuffer(device, transferBuffer);


    SDL_GPUTransferBufferLocation location = {};
    location.transfer_buffer = transferBuffer;
    location.offset = 0;

    SDL_GPUBufferRegion destination = {};
    destination.buffer = mapVertexBuffer;
    destination.offset = 0;
    destination.size = totalSize;


    SDL_UploadToGPUBuffer(cp, &location, &destination, false);

    location.transfer_buffer = transferBuffer;
    location.offset = totalSize;

    destination.buffer = mapIndexBuffer;
    destination.offset = 0;
    destination.size = indexSize;


    SDL_UploadToGPUBuffer(cp, &location, &destination, false);

    SDL_EndGPUCopyPass(cp);

    if ( !SDL_SubmitGPUCommandBuffer(cmd) ) {
        throw std::runtime_error(std::string(SDL_GetError()));
    }

    SDL_ReleaseGPUTransferBuffer(device, transferBuffer);
    mapVertices.clear();
    mapVertices.shrink_to_fit();
}


void Renderer::draw() {
    SDL_GPUCommandBuffer *cmd = SDL_AcquireGPUCommandBuffer(device);
    if ( cmd == NULL) {
        // TODO: error without crashing entire game throw std::runtime_error("Bad command buffer: " + std::string(SDL_GetError()));
        return;
    }

    SDL_GPUTexture *swap;
    Uint32 sw, sh;
    if ( !SDL_WaitAndAcquireGPUSwapchainTexture(cmd, window, &swap, &sw, &sh) ) {
        SDL_CancelGPUCommandBuffer(cmd);
        // TODO: error
        return;
    }

    /* === Actually Render to screen === */
    if ( swap != NULL ) {

        SDL_GPUColorTargetInfo info = {};
        info.texture = swap; // This is the actual texture to write to (the screen)
        info.clear_color = { .r=0.08f, .g=0.08f, .b=0.12f, .a=1.0f };
        info.load_op = SDL_GPU_LOADOP_CLEAR;
        info.store_op = SDL_GPU_STOREOP_STORE;




        SDL_GPURenderPass *rp = SDL_BeginGPURenderPass(cmd, &info, 1, NULL);

        SDL_BindGPUGraphicsPipeline(rp, pipelines["triangle"]);
        
        SDL_GPUBufferBinding vBind = {};
        vBind.buffer = mapVertexBuffer;
        vBind.offset = 0;
        SDL_BindGPUVertexBuffers(rp, 0, &vBind, 1);

        SDL_GPUBufferBinding iBind = {};
        iBind.buffer = mapIndexBuffer;
        iBind.offset = 0;
        SDL_BindGPUIndexBuffer(rp, &iBind, SDL_GPU_INDEXELEMENTSIZE_32BIT);
        
        glm::mat4 cameradata = camera->getViewProjWindow(window);

        SDL_PushGPUVertexUniformData(cmd, 0, &cameradata, sizeof(cameradata));

        SDL_DrawGPUIndexedPrimitives(rp, mapIndexCount, 1, 0, 0, 0);

        SDL_EndGPURenderPass(rp);

    }
    SDL_SubmitGPUCommandBuffer(cmd);


}

/* === Helper to load shader binary === */
void *loadShaderFile(const char *filename, size_t *bytes) {
    SDL_IOStream *io = SDL_IOFromFile(filename, "rb");
    if (!io) return NULL;
    Sint64 size = SDL_GetIOSize(io);
    void  *data = SDL_malloc(size);
    SDL_ReadIO(io, data, size);
    SDL_CloseIO(io);
    *bytes = (size_t)size;
    return data;
}


SDL_GPUShader *Renderer::loadShader(const char *name, SDL_GPUShaderStage stage, 
    Uint32 nSamplers, Uint32 nStorageTextures, Uint32 nStorageBuffers, Uint32 nUniformBuffers) {
    
    SDL_GPUShaderFormat supported = SDL_GetGPUShaderFormats(device);

    const char *extension, *entry;
    SDL_GPUShaderFormat format;

    if (supported & SDL_GPU_SHADERFORMAT_SPIRV) {
        extension = "spv";  entry = "main";  format = SDL_GPU_SHADERFORMAT_SPIRV;
    } else if (supported & SDL_GPU_SHADERFORMAT_DXIL) {
        extension = "dxil"; entry = "main";  format = SDL_GPU_SHADERFORMAT_DXIL;
    } else if (supported & SDL_GPU_SHADERFORMAT_MSL) {
        extension = "msl";  entry = "main0"; format = SDL_GPU_SHADERFORMAT_MSL;
    } else {
        throw std::runtime_error("No supported shader format!");
    }

    std::string filename = std::string("shaders/") + name + "." + extension;

    size_t bytes;
    void *code = loadShaderFile(filename.c_str(), &bytes);


    SDL_GPUShaderCreateInfo info = {};
    info.code = static_cast<Uint8 *>(code);
    info.code_size = bytes;
    info.entrypoint = entry;
    info.format = format;
    info.stage = stage;
    info.num_samplers = nSamplers;
    info.num_storage_textures = nStorageTextures;
    info.num_storage_buffers = nStorageBuffers;
    info.num_uniform_buffers = nUniformBuffers;

    SDL_GPUShader *shader = SDL_CreateGPUShader(device, &info);
    SDL_free(code);

    return shader;
}



SDL_GPUGraphicsPipeline *Renderer::initPipe(const char *vertName, const char *fragName) {
    
    

    SDL_GPUShader *vert = loadShader(vertName, SDL_GPU_SHADERSTAGE_VERTEX, 0, 0, 0, 1);
    SDL_GPUShader *frag = loadShader(fragName, SDL_GPU_SHADERSTAGE_FRAGMENT, 0, 0, 0, 0);

    // Initialize the pipe (TODO more complex later)
    SDL_GPUColorTargetDescription colorTarget = {};
    colorTarget.format = SDL_GetGPUSwapchainTextureFormat(device, window);
 
    SDL_GPUGraphicsPipelineCreateInfo info = {};
    info.vertex_shader = vert;
    info.fragment_shader = frag;
    info.primitive_type = SDL_GPU_PRIMITIVETYPE_TRIANGLELIST;
    info.rasterizer_state.fill_mode = SDL_GPU_FILLMODE_FILL;
    info.rasterizer_state.cull_mode = SDL_GPU_CULLMODE_NONE;
    info.target_info.num_color_targets = 1;
    info.target_info.color_target_descriptions = &colorTarget;

    // Triangle shader specific
    SDL_GPUVertexBufferDescription desc = {};
    desc.slot = 0;
    desc.pitch = sizeof(Vertex);
    desc.input_rate = SDL_GPU_VERTEXINPUTRATE_VERTEX;
    info.vertex_input_state.num_vertex_buffers = 1;
    info.vertex_input_state.vertex_buffer_descriptions = &desc;
    info.vertex_input_state.num_vertex_attributes = 2;
    SDL_GPUVertexAttribute aList[2]; // 2 attributes, position and color
    aList[0] = {};
    aList[0].offset = offsetof(Vertex, pos);;
    aList[0].buffer_slot = 0;
    aList[0].location = 0;
    aList[0].format = SDL_GPU_VERTEXELEMENTFORMAT_FLOAT3;
    aList[1].offset = offsetof(Vertex, col);
    aList[1].buffer_slot = 0;
    aList[1].location = 1;
    aList[1].format = SDL_GPU_VERTEXELEMENTFORMAT_FLOAT4;
    info.vertex_input_state.vertex_attributes = aList;



    SDL_GPUGraphicsPipeline *pipeline = SDL_CreateGPUGraphicsPipeline(device, &info);
    if ( pipeline == NULL ) {
        throw std::runtime_error("Pipeline failed to be created" + std::string(SDL_GetError()));
    }
    
    SDL_ReleaseGPUShader(device, vert);
    SDL_ReleaseGPUShader(device, frag);


    return pipeline;
}



void Renderer::init(SDL_Window *w, Camera *c) {
    window = w;
    camera = c;

    /* === INITIAL SETUP (the easy part) === */

    device = SDL_CreateGPUDevice(
        SDL_GPU_SHADERFORMAT_SPIRV |    /* Vulkan/cross-platform */
        SDL_GPU_SHADERFORMAT_DXIL  |    /* D3D12 */
        SDL_GPU_SHADERFORMAT_MSL,       /* Metal */
        false,                           /* debug_mode */
        NULL                            /* auto-select backend */
    );

    if (!device) {
        throw std::runtime_error("Error creating game window:" + std::string(SDL_GetError()));
    }

    if (!SDL_ClaimWindowForGPUDevice(device, window)) {
        throw std::runtime_error("Error creating GUI device:" + std::string(SDL_GetError()));
    }

    pipelines["triangle"] = initPipe("tri.vert", "tri.frag");



    
}

Renderer::~Renderer() {
    //shutdown();
}


void Renderer::shutdown() {
    SDL_WaitForGPUIdle(device);
    //SDL_ReleaseGPUBuffer(device, vertex_buffer);
    //SDL_ReleaseGPUTexture(device, texture);
    //SDL_ReleaseGPUSampler(device, sampler);

    for (auto &[name, p] : pipelines) {
        SDL_ReleaseGPUGraphicsPipeline(device, p);
    }

    SDL_ReleaseWindowFromGPUDevice(device, window);


    SDL_DestroyGPUDevice(device);

}

    