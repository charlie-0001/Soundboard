#pragma once
#include "raylib.h"
#include "IElement.hpp"
#include <string>


class TextContainer : public IElement {
private:
    Rectangle rect;
    Color color;
    std::string text;
    int font_size;
    Color text_color;
    bool is_rainbow;
    float _hue;

public:
    TextContainer(Rectangle rect, Color color, std::string = "", Color text_color = BLACK, int font_size = 30, bool is_rainbow = false);

    void update(Vector2 mouse_pos) override;
    void render() override;
};