#pragma once
#include "raylib.h"
#include "IElement.hpp"
#include <string>


class Dropdown : public IElement {
private:
    Rectangle rect;
    Color color;

    std::string _text;
    int _dropdown_elements;

public:
    Dropdown(Rectangle rect, Color color);

    void update(Vector2 mouse_pos) override;
    void render() override;
};