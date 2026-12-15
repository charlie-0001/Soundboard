#include "raylib.h"
#include "headers/IElement.hpp"
#include "headers/Button.hpp"
#include "headers/my_utils.hpp"
#include <vector>
#include <memory>


const int screen_width = 500;
const int screen_height = 1500;


int display_gui() {
    SetTraceLogLevel(LOG_WARNING);
    InitWindow(screen_width, screen_height, "Bee's Soundboard");
    SetTargetFPS(30);

    std::vector<std::unique_ptr<IElement>> elements; // all elements go in here

    Rectangle screen_bounds = {0, 0, screen_width, screen_height};

    Rectangle button_bounds = {0, 0, 100, 100};
    Vector2 pos = CenterPositionInRect(screen_bounds, button_bounds);

    button_bounds.x = pos.x;
    button_bounds.y = pos.y;

    elements.push_back(std::make_unique<Button>(button_bounds, LIGHTGRAY, "Hey guys!"));
    // this is centered right now on both axies. Place it at the top or you will die.

    while (!WindowShouldClose()) {
        Vector2 mouse_pos = GetMousePosition();
        for (int i = 0; i < elements.size(); i++) {
            elements[i] -> update(mouse_pos);
        }

        BeginDrawing();
            ClearBackground(RAYWHITE);
            
            for (int i = 0; i < elements.size(); i++) {
                elements[i] -> render();
            }
        EndDrawing();
    }

    CloseWindow();
    return 0;
}