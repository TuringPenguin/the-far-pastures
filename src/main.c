#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <math.h>

#include "camera/camera_movement.h"
#include "camera/camera_timing.h"
#include "meadow_view.h"
#include "player/player.h"
#include "world/farming.h"

typedef enum { HOE, CARROT_SEEDS, WATERING_CAN } Tool;

typedef struct {
    Tool selected;
    unsigned int day;
    unsigned int carrots;
} FarmStatus;

static bool window_to_screen(SDL_Renderer *renderer, float window_x, float window_y, SDL_Point *screen)
{
    float x, y;
    if (!SDL_RenderCoordinatesFromWindow(renderer, window_x, window_y, &x, &y)) {
        SDL_Log("Mouse coordinate conversion failed: %s", SDL_GetError());
        return false;
    }

    // Exclude the toolbar and reject margins before truncating to integer pixels.
    if (!(x >= 0 && x < SCREEN_WIDTH && y >= 0 && y < FIELD_HEIGHT)) {
        return false;
    }
    *screen = (SDL_Point){ (int)x, (int)y };
    return true;
}

static void handle_farm_event(SDL_Renderer *renderer, const SDL_Event *event,
                              const CameraState *camera, Tile *map, FarmStatus *status)
{
    if (event->type == SDL_EVENT_KEY_DOWN && !event->key.repeat) {
        switch (event->key.scancode) {
        case SDL_SCANCODE_1: status->selected = HOE; break;
        case SDL_SCANCODE_2: status->selected = CARROT_SEEDS; break;
        case SDL_SCANCODE_3: status->selected = WATERING_CAN; break;
        case SDL_SCANCODE_SPACE:
            advance_field_day(map, MAP_WIDTH * MAP_HEIGHT);
            status->day++;
            break;
        default: break;
        }
        return;
    }
    if (event->type != SDL_EVENT_MOUSE_BUTTON_DOWN ||
        (event->button.button != SDL_BUTTON_LEFT && event->button.button != SDL_BUTTON_RIGHT)) {
        return;
    }
    SDL_Point press;
    if (!window_to_screen(renderer, event->button.x, event->button.y, &press)) {
        return;
    }
    // Pick against the displayed camera before this frame's movement.
    const MeadowView clicked = meadow_view(camera->x, camera->y, true, press.x, press.y);
    if (!clicked.has_selection) {
        return;
    }
    Tile *tile = &map[tile_index(clicked.selected, MAP_WIDTH)];
    if (event->button.button == SDL_BUTTON_LEFT) {
        switch (status->selected) {
        case HOE: till_tile(map, MAP_WIDTH, MAP_HEIGHT, clicked.selected); break;
        case CARROT_SEEDS: plant_carrot(tile); break;
        case WATERING_CAN: water_tile(tile); break;
        }
    } else if (harvest_carrot(tile)) {
        status->carrots++;
    }
}

static SDL_Color terrain_color(Tile tile, int row, int column)
{
    switch (tile.terrain) {
    case GRASS:
        return (row + column) % 2 == 0 ? (SDL_Color){0, 228, 48, 255}
                                       : (SDL_Color){0, 117, 44, 255};
    case WATER:
        return (SDL_Color){45, 120, 185, 255};
    case TILLED_SOIL:
        return tile.watered ? (SDL_Color){85, 58, 49, 255} : (SDL_Color){141, 85, 47, 255};
    }
    return (SDL_Color){255, 0, 255, 255};
}

static bool fill(SDL_Renderer *renderer, SDL_FRect rect, SDL_Color color)
{
    return SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, color.a) &&
           SDL_RenderFillRect(renderer, &rect);
}

static bool draw_plot(SDL_Renderer *renderer, SDL_FRect bounds, Tile tile)
{
    const float x = bounds.x, y = bounds.y;
    const SDL_Color furrow = {72, 43, 34, 255};
    const SDL_Color leaf = {171, 222, 82, 255};
    const SDL_Color dew = {121, 215, 255, 255};
    for (int i = 0; i < 3; i++) {
        if (!fill(renderer, (SDL_FRect){x+4, y+7+8*i, 24, 2}, furrow)) {
            return false;
        }
    }
    if (tile.watered &&
        (!fill(renderer, (SDL_FRect){x+24, y+4, 2, 3}, dew) ||
         !fill(renderer, (SDL_FRect){x+22, y+7, 6, 4}, dew))) {
        return false;
    }
    if (tile.crop.species == CROP_NONE) {
        return true;
    }
    if (tile.crop.growth_days < 2) {
        return fill(renderer, (SDL_FRect){x+13, y+14, 6, 4}, (SDL_Color){255, 222, 154, 255});
    }
    const float top = tile.crop.growth_days < 4 ? y+12 : y+5;
    if (!fill(renderer, (SDL_FRect){x+15, top+4, 3, y+19-top}, leaf) ||
        !fill(renderer, (SDL_FRect){x+9, top+2, 7, 5}, leaf) ||
        !fill(renderer, (SDL_FRect){x+17, top, 5, 6}, leaf)) {
        return false;
    }
    if (!carrot_ready(tile.crop)) {
        return true;
    }
    const SDL_Color root = {255, 145, 48, 255};
    return fill(renderer, (SDL_FRect){x+10, y+14, 12, 6}, root) &&
           fill(renderer, (SDL_FRect){x+12, y+20, 8, 4}, root) &&
           fill(renderer, (SDL_FRect){x+14, y+24, 4, 4}, root);
}

static bool draw_toolbar(SDL_Renderer *renderer, FarmStatus status, const Tile *hover)
{
    const float y = FIELD_HEIGHT;
    const float info_x = 504;
    const SDL_Color panel = {24, 43, 41, 255};
    const SDL_Color accent = {255, 207, 117, 255};
    if (!fill(renderer, (SDL_FRect){0, y, SCREEN_WIDTH, SCREEN_HEIGHT - FIELD_HEIGHT}, panel)) {
        return false;
    }
    const char *labels[] = { "1  Hoe", "2  Carrot seeds", "3  Watering can" };
    for (int i = 0; i < 3; i++) {
        const float x = 12 + 148*i;
        const bool active = status.selected == (Tool)i;
        const SDL_Color text = active ? panel : accent;
        if ((active && !fill(renderer, (SDL_FRect){x, y+6, 140, 22}, accent)) ||
            !SDL_SetRenderDrawColor(renderer, text.r, text.g, text.b, text.a) ||
            !SDL_RenderDebugText(renderer, x+10, y+13, labels[i])) {
            return false;
        }
    }
    if (!SDL_SetRenderDrawColor(renderer, 239, 245, 218, 255) ||
        !SDL_RenderDebugTextFormat(renderer, info_x, y+13, "Day %u   Carrots %u", status.day, status.carrots) ||
        !SDL_RenderDebugText(renderer, 16, y+37, "WASD: move  L-click: use  R-click: harvest  Space: next day")) {
        return false;
    }
    if (hover == NULL || hover->terrain != TILLED_SOIL) {
        return true;
    }
    const char *soil = hover->watered ? "Wet" : "Dry";
    if (hover->crop.species == CROP_NONE) {
        return SDL_RenderDebugTextFormat(renderer, info_x, y+37, "%s  |  Empty soil", soil);
    }
    if (carrot_ready(hover->crop)) {
        return SDL_RenderDebugTextFormat(renderer, info_x, y+37, "%s  |  Carrot ready", soil);
    }
    return SDL_RenderDebugTextFormat(renderer, info_x, y+37, "%s  |  Carrot %d/%d growth days",
                                     soil, hover->crop.growth_days, CARROT_MATURITY_DAYS);
}

static bool draw_player(SDL_Renderer *renderer, MeadowView view, const Player *player)
{
    // Round the world anchor once, then use the same camera as the tiles.
    const float x = roundf(player->x) - view.camera_x - PLAYER_WIDTH / 2;
    const float y = roundf(player->y) - view.camera_y - PLAYER_HEIGHT;
    const SDL_Color ink = {27, 32, 56, 255};
    const SDL_Color shell = {255, 244, 206, 255};
    const SDL_Color suit = {255, 157, 56, 255};
    const SDL_Color glass = {91, 219, 229, 255};

    // Boots, suit and helmet. The visor disappears when facing away.
    if (!fill(renderer, (SDL_FRect){x+3, y+22, 6, 6}, ink) ||
        !fill(renderer, (SDL_FRect){x+11, y+22, 6, 6}, ink) ||
        !fill(renderer, (SDL_FRect){x+2, y+14, 16, 10}, ink) ||
        !fill(renderer, (SDL_FRect){x+4, y+16, 12, 6}, suit) ||
        !fill(renderer, (SDL_FRect){x+3, y, 14, 16}, ink) ||
        !fill(renderer, (SDL_FRect){x, y+3, 20, 10}, ink) ||
        !fill(renderer, (SDL_FRect){x+5, y+2, 10, 12}, shell) ||
        !fill(renderer, (SDL_FRect){x+2, y+5, 16, 6}, shell)) {
        return false;
    }
    if (player->direction == UP) {
        return fill(renderer, (SDL_FRect){x+7, y+16, 6, 6}, ink);
    }
    const float visor_x = x + (player->direction == LEFT ? 0 : player->direction == RIGHT ? 8 : 4);
    return fill(renderer, (SDL_FRect){visor_x, y+5, 12, 8}, ink) &&
           fill(renderer, (SDL_FRect){visor_x+2, y+7, 8, 4}, glass);
}

static bool draw_meadow(SDL_Renderer *renderer, MeadowView view, const Tile *map,
                        FarmStatus status, const Player *player)
{
    const TileRange columns = visible_tiles(view.camera_x, SCREEN_WIDTH, TILE_WIDTH, MAP_WIDTH);
    const TileRange rows = visible_tiles(view.camera_y, FIELD_HEIGHT, TILE_HEIGHT, MAP_HEIGHT);

    if (!SDL_SetRenderDrawColor(renderer, 80, 80, 80, 255) || !SDL_RenderClear(renderer)) {
        return false;
    }

    for (int row = rows.first; row < rows.end; row++) {
        for (int column = columns.first; column < columns.end; column++) {
            const SDL_FRect bounds = {
                .x = (float)(column * TILE_WIDTH - view.camera_x),
                .y = (float)(row * TILE_HEIGHT - view.camera_y),
                .w = TILE_WIDTH,
                .h = TILE_HEIGHT
            };
            const TilePosition position = { .column = column, .row = row };
            const Tile tile = map[tile_index(position, MAP_WIDTH)];
            if (!fill(renderer, bounds, terrain_color(tile, row, column)) ||
                (tile.terrain == TILLED_SOIL && !draw_plot(renderer, bounds, tile))) {
                return false;
            }
            if (view.has_selection && row == view.selected.row && column == view.selected.column) {
                if (!SDL_SetRenderDrawColor(renderer, 255, 161, 0, 255) ||
                    !SDL_RenderRect(renderer, &bounds)) {
                    return false;
                }
            }
        }
    }
    if (!draw_player(renderer, view, player)) {
        return false;
    }
    const Tile *hover = view.has_selection ? &map[tile_index(view.selected, MAP_WIDTH)] : NULL;
    return draw_toolbar(renderer, status, hover) && SDL_RenderPresent(renderer);
}

int main(int argc, char *argv[])
{
    (void)argc;
    (void)argv;

    /** Initialization code with jump cleanup if failure **/
    int exit_code = 1;
    SDL_Window *window = NULL;
    SDL_Renderer *renderer = NULL;

    if (!SDL_Init(SDL_INIT_VIDEO)) {
        SDL_Log("SDL_Init failed: %s", SDL_GetError());
        goto cleanup;
    }

    // Let SDL draw directly into Retina pixels while keeping the 800 x 600 layout.
    window = SDL_CreateWindow("The Far Pastures", SCREEN_WIDTH, SCREEN_HEIGHT,
                              SDL_WINDOW_HIGH_PIXEL_DENSITY);
    if (window == NULL) {
        SDL_Log("SDL_CreateWindow failed: %s", SDL_GetError());
        goto cleanup;
    }

    renderer = SDL_CreateRenderer(window, NULL);
    if (renderer == NULL) {
        SDL_Log("SDL_CreateRenderer failed: %s", SDL_GetError());
        goto cleanup;
    }
    if (!SDL_SetRenderLogicalPresentation(renderer, SCREEN_WIDTH, SCREEN_HEIGHT,
                                          SDL_LOGICAL_PRESENTATION_LETTERBOX)) {
        SDL_Log("SDL_SetRenderLogicalPresentation failed: %s", SDL_GetError());
        goto cleanup;
    }

    /** vsync handling logic to avoid tearing **/
    const bool vsync_enabled = SDL_SetRenderVSync(renderer, 1);
    if (!vsync_enabled) {
        SDL_Log("VSync unavailable, using 60 FPS fallback: %s", SDL_GetError());
    }

    // GRASS is zero. Initialize the whole field once and keep it between frames.
    /**
    * Initializing variables for the game state:
    * - Tile map to 0 (GRASS)
    * - Status of the farm
    * - Player state; set speed, direction, and exact centering
    * - Initialize camera state and camera clock
    */
    Tile map[MAP_WIDTH * MAP_HEIGHT] = {0};
    FarmStatus status = { .selected = HOE, .day = 1 };
    Player player = {
        .x = SCREEN_WIDTH / 2, .y = FIELD_HEIGHT / 2,
        .speed = 160.0f, .direction = DOWN
    };
    CameraState camera = follow_player(&player);
    CameraClock camera_clock = {0};
    bool running = true;
    while (running) {
        const Uint64 frame_start = vsync_enabled ? 0 : SDL_GetTicksNS();
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT ||
                (event.type == SDL_EVENT_KEY_DOWN && event.key.key == SDLK_ESCAPE)) {
                running = false;
                break;
            }
            if (event.type == SDL_EVENT_WINDOW_FOCUS_LOST ||
                event.type == SDL_EVENT_WINDOW_FOCUS_GAINED) {
                // Focus can leave and return within a single event batch.
                camera_clock.has_baseline = false;
            }
            handle_farm_event(renderer, &event, &camera, map, &status);
        }
        if (!running) {
            break;
        }

        const bool focused = SDL_GetKeyboardFocus() == window;
        const float delta_time = camera_delta_seconds(&camera_clock, SDL_GetTicksNS(), focused);
        int direction_x = 0;
        int direction_y = 0;
        if (focused) {
            const bool *keys = SDL_GetKeyboardState(NULL);
            direction_x = keys[SDL_SCANCODE_D] - keys[SDL_SCANCODE_A];
            direction_y = keys[SDL_SCANCODE_S] - keys[SDL_SCANCODE_W];
        }
        update_player(&player, (Vector2){ direction_x, direction_y }, delta_time);
        keep_player_in_field(&player, WORLD_WIDTH, WORLD_HEIGHT);
        camera = follow_player(&player);

        SDL_Point hover = {0};
        bool hovering = false;
        if (SDL_GetMouseFocus() == window) {
            float mouse_x, mouse_y;
            SDL_GetMouseState(&mouse_x, &mouse_y);
            hovering = window_to_screen(renderer, mouse_x, mouse_y, &hover);
        }
        const MeadowView view = meadow_view(camera.x, camera.y, hovering, hover.x, hover.y);
        if (!draw_meadow(renderer, view, map, status, &player)) {
            SDL_Log("Drawing the meadow failed: %s", SDL_GetError());
            goto cleanup;
        }

        // Let presentation pace the loop when synchronized to the display.
        if (!vsync_enabled) {
            const Uint64 frame_budget_ns = SDL_NS_PER_SECOND / 60;
            const Uint64 frame_ns = SDL_GetTicksNS() - frame_start;
            if (frame_ns < frame_budget_ns) {
                SDL_DelayNS(frame_budget_ns - frame_ns);
            }
        }
    }

    exit_code = 0;

cleanup:
    if (renderer != NULL) {
        SDL_DestroyRenderer(renderer);
    }
    if (window != NULL) {
        SDL_DestroyWindow(window);
    }
    SDL_Quit();
    return exit_code;
}
