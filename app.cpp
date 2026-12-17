#include "raylib.h"
#include "IElement.hpp"
#include "Button.hpp"
#include "TextContainer.hpp"
#include "my_utils.hpp"
#include <vector>
#include <memory>

#define SCREEN_WIDTH 500
#define SCREEN_HEIGHT 1500


int display_gui() {
    SetTraceLogLevel(LOG_WARNING);
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Bee's Soundboard");
    SetTargetFPS(30);

    std::vector<std::unique_ptr<IElement>> elements; // all elements go in here

    Rectangle screen_bounds = {0, 0, SCREEN_WIDTH, SCREEN_HEIGHT};

    Rectangle button_bounds = {0, 0, SCREEN_WIDTH - 30, 100};
    Vector2 pos = CenterPositionInRect(screen_bounds, button_bounds);

    button_bounds.x = pos.x;
    button_bounds.y = pos.y;

    elements.push_back(std::make_unique<TextContainer>(Rectangle(pos.x, 15, button_bounds.width, button_bounds.height), LIGHTGRAY, "BEE'S SOUNDBOARD", BLACK, 30, true));
    // this is centered right now on both axies. Place it at the top or you will die.

    while (!WindowShouldClose()) {
        Vector2 mouse_pos = GetMousePosition();
        for (int i = 0; i < elements.size(); i++) {
            elements[i] -> update(mouse_pos);
        }

        BeginDrawing();
            ClearBackground(Color(255, 190, 200, 0));
            
            for (int i = 0; i < elements.size(); i++) {
                elements[i] -> render();
            }
        EndDrawing();
    }

    CloseWindow();
    return 0;
}