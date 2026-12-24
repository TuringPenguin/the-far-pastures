#include <raylib.h>
#include <raymath.h>
#include <math.h>

typedef struct {
    int first;
    int end;  // Exclusive
} TileRange;

typedef struct {
    int column;
    int row;
} TilePosition;

typedef struct {
    float x;
    float y;
    float speed;
} CameraState;

static TileRange visible_tiles(int camera, int screen_size, int tile_size, int tile_count)
{
    const int map_size = tile_count * tile_size;
    const int first_pixel = camera < 0 ? 0 : camera;
    int end_pixel = camera + screen_size;
    if (end_pixel > map_size) {
        end_pixel = map_size;
    }
    if (first_pixel >= end_pixel) {
        return (TileRange){0, 0};
    }

    // Use the last visible pixel so a view ending on a tile edge stops there.
    return (TileRange){
        .first = first_pixel / tile_size,
        .end = (end_pixel - 1) / tile_size + 1
    };
}

static bool screen_to_tile(int mouse_x, int mouse_y, int camera_x, int camera_y, int tile_width, int tile_height, int map_width, int map_height, TilePosition *result)
{
    const int world_x = mouse_x + camera_x;
    const int world_y = mouse_y + camera_y;

    if (world_x < 0 || world_y < 0 || world_x >= map_width * tile_width || world_y >= map_height * tile_height) {
        return false;
    }
    int column = world_x / tile_width;
    result->column = column;

    int row = world_y / tile_height;
    result->row = row;

    return true;
}

static void update_camera(CameraState *camera, Vector2 direction, float delta_time)
{
    const float horizontal_displacement = direction.x * camera->speed * delta_time;
    const float vertical_displacement   = direction.y * camera->speed * delta_time;
    camera->x += horizontal_displacement;
    camera->y += vertical_displacement;
}

int main(void)
{
    const int SCREEN_WIDTH = 800;
    const int SCREEN_HEIGHT = 600;
    const int MAP_WIDTH = 100;
    const int MAP_HEIGHT = 100;
    const int TILE_WIDTH = 32;
    const int TILE_HEIGHT = 32;

    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "The Far Pastures");
    if (!IsWindowReady()) {
        return 1;
    }
    SetTargetFPS(60);

    CameraState camera_state = {
        .x     = 0.0f,
        .y     = 0.0f,
        .speed = 240.0f
    };

    while (!WindowShouldClose()) {
        const float delta_time = GetFrameTime();
        const Vector2 direction = {
            .x = IsKeyDown(KEY_D) - IsKeyDown(KEY_A),
            .y = IsKeyDown(KEY_S) - IsKeyDown(KEY_W)
        };
        const Vector2 normalized_direction = Vector2Normalize(direction);
        update_camera(&camera_state, normalized_direction, delta_time);
        const int camera_x = (int) roundf(camera_state.x);
        const int camera_y = (int) roundf(camera_state.y);

        const TileRange columns = visible_tiles(camera_x, SCREEN_WIDTH, TILE_WIDTH, MAP_WIDTH);
        const TileRange rows = visible_tiles(camera_y, SCREEN_HEIGHT, TILE_HEIGHT, MAP_HEIGHT);

        const int mouse_x = GetMouseX();
        const int mouse_y = GetMouseY();
        TilePosition selected;
        bool has_selection;
        has_selection = screen_to_tile(mouse_x, mouse_y, camera_x, camera_y, TILE_WIDTH, TILE_HEIGHT, MAP_WIDTH, MAP_HEIGHT, &selected);

        BeginDrawing();
        ClearBackground(DARKGRAY);

        for (int row = rows.first; row < rows.end; row++) {
            for (int column = columns.first; column < columns.end; column++) {
                const int x = column * TILE_WIDTH - camera_x;
                const int y = row * TILE_HEIGHT - camera_y;
                const Color color = (row + column) % 2 == 0 ? GREEN : DARKGREEN;
                DrawRectangle(x, y, TILE_WIDTH, TILE_HEIGHT, color);
                if (has_selection && row == selected.row && column == selected.column) {
                    DrawRectangleLines(x, y, TILE_WIDTH, TILE_HEIGHT, ORANGE);
                }
            }
        }

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
