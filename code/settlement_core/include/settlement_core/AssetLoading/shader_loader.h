#ifndef SETTLEMENT_ASSET_LOAD
#define SETTLEMENT_ASSET_LOAD

#include "settlement_core/types.h"

#include "third_party/stb_image.h"
#include <string>
#include <fstream>
#include <sstream>

#define FALL_BACK_SHADER_PATH "code/settlement_core/src/assetLoading/shaders/fallback_shader.glsl"

cstring load_shader(const cstring t_shader_path);

uchar* load_image(const cstring t_image_path, int* t_width, int* t_height, int* t_nrChannels);
void free_image(uchar* t_image);
#endif // !SETTLEMENT_ASSET_LOAD