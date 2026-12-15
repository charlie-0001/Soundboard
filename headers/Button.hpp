#pragma once
#include "raylib.h"
#include "IElement.hpp"
#include <string>


class Button : public IElement {
private:
    Rectangle bounds;
    Color base_color;
    Color current_color;
    std::string text;
    int font_size;

public:
    Button(Rectangle bounds, Color color, std::string = "", int font_size);

    void update(Vector2 mouse_pos) override;
    void render() override;

    void on_click();
};