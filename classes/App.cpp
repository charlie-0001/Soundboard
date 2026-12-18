#include "../headers/App.hpp"
#include "../headers/IElement.hpp"
#include "../headers/Button.hpp"
#include "../headers/TextContainer.hpp"
#include "../headers/my_utils.hpp"
#include "../headers/Dropdown.hpp"


App::App(int target_fps, std::string title, float screen_width, float screen_height, Color screen_color) :
    target_fps(target_fps),
    title(title),
    screen_width(screen_width),
    screen_height(screen_height),
    screen_color(screen_color) {}

void App::run() {
    Rectangle screen_bounds(0, 0, screen_width, screen_height);

    SetTraceLogLevel(LOG_WARNING); // remove all the stuff raylib outputs in terminal except errors
    InitWindow(screen_width, screen_height, title.c_str());
    SetTargetFPS(target_fps);

    std::vector<std::unique_ptr<IElement>> _elements; // all elements go in here

    // title
    Rectangle title_bounds(0, 0, screen_width - 30.0f, 100.0f);
    CenterRectInRect(screen_bounds, title_bounds);

    // output dropdown
    Rectangle output_dropdown_bounds(0, title_bounds.y, screen_width - 15.0f, 100.0f);

    // add all elements to elements vector
    _elements.push_back(std::make_unique<TextContainer>(Rectangle(title_bounds.x, 15, title_bounds.width, title_bounds.height), LIGHTGRAY, "BEE'S SOUNDBOARD", BLACK, 30, true));
    _elements.push_back(std::make_unique<Dropdown>(Rectangle(title_bounds.x, title_bounds.y + 30, screen_width - 30.0f, 50.0f), LIGHTGRAY));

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