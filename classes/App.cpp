#include "raylib.h"
#include "../headers/App.hpp"
#include "../headers/IElement.hpp"
#include "../headers/Button.hpp"
#include "../headers/TextContainer.hpp"
#include "../headers/my_utils.hpp"
#include <vector>
#include <memory>


App::App(int target_fps, std::string title, float screen_width, float screen_height, Color screen_color) :
    target_fps(target_fps),
    title(title),
    screen_width(screen_width),
    screen_height(screen_height),
    screen_color(screen_color) {}

void App::run() {
    SetTraceLogLevel(LOG_WARNING); // remove all the stuff raylib outputs in terminal except errors
    InitWindow(screen_width, screen_height, title.c_str());
    SetTargetFPS(target_fps);

    std::vector<std::unique_ptr<IElement>> elements; // all elements go in here

    Rectangle screen_bounds = {0, 0, screen_width, screen_height};
    Rectangle button_bounds = {0, 0, screen_width - 30.0f, 100.0f};
    Vector2 pos = CenterPositionInRect(screen_bounds, button_bounds);
    button_bounds.x = pos.x;
    button_bounds.y = pos.y;
    _elements.push_back(std::make_unique<TextContainer>(Rectangle(pos.x, 15, button_bounds.width, button_bounds.height), LIGHTGRAY, "BEE'S SOUNDBOARD", BLACK, 30, true));

    while (!WindowShouldClose()) {
        Vector2 mouse_pos = GetMousePosition();
        for (int i = 0; i < _elements.size(); i++) {
            _elements[i] -> update(mouse_pos);
        }

        BeginDrawing();
            ClearBackground(screen_color);
            
            for (int i = 0; i < _elements.size(); i++) {
                _elements[i] -> render();
            }
        EndDrawing();
    }

    CloseWindow();
}