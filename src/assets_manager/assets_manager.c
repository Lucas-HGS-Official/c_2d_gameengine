#include "assets_manager.h"

#include <raylib.h>
#include "log_dot_c/log.h"


AssetsManager_t *init_assets_manager() {
    AssetsManager_t *new_assets_manager = MemAlloc(sizeof(AssetsManager_t));
    *new_assets_manager = (AssetsManager_t) {0};

    new_assets_manager->is_assets_manager_initialized = true;

    return new_assets_manager;
}
void destroy_assets_manager(AssetsManager_t *assets_manager) {
    if (!assets_manager->is_assets_manager_initialized) {
        log_info("assets_manager not initialized");

        return;
    }
    assets_manager_clear_assets(assets_manager);
    MemFree(assets_manager);

    return;
}
void assets_manager_clear_assets(AssetsManager_t *assets_manager) {
    for (int i=0; i<MAX_TEXTURES; i++) {
        UnloadTexture(assets_manager->textures_arr[i]);
    }
    for (int i=0; i<MAX_FONTS; i++) {
        UnloadFont(assets_manager->fonts_arr[i]);
    }

    return;
}

void assets_manager_add_texture(AssetsManager_t *assets_manager, char *file_path, int texture_id) {
    if (!IsTextureValid(assets_manager->textures_arr[texture_id])) { return; }

    Texture2D new_texture = LoadTexture(file_path);
    assets_manager->textures_arr[texture_id] = new_texture;
    log_info("new texture loaded with the id: %i", texture_id);

    return;
}
Texture2D *assets_manager_get_texture(AssetsManager_t *assets_manager, int texture_id) {
    if (IsTextureValid(assets_manager->textures_arr[texture_id])) {

        return &assets_manager->textures_arr[texture_id];
    }

    return nullptr;
}

void assets_manager_add_font(AssetsManager_t *assets_manager, char *file_path, int font_id) {
    if (!IsFontValid(assets_manager->fonts_arr[font_id])) { return; }

    Font new_font = LoadFont(file_path);
    assets_manager->fonts_arr[font_id] = new_font;
    log_info("new font loaded with the id: %i", font_id);

    return;
}
Font *assets_manager_get_font(AssetsManager_t *assets_manager, int font_id) {
    if (IsFontValid(assets_manager->fonts_arr[font_id])) {

        return &assets_manager->fonts_arr[font_id];
    }

    return nullptr;
}
