#pragma once
#include "raylib.h"
#include "IElement.hpp"
#include <string>


class TextContainer : public IElement {
private:
    Rectangle bounds;
    Color color;
    std::string text;
    int font_size;

public:
    TextContainer(Rectangle bounds, Color color, std::string = "", int font_size = 30);

    void update(Vector2 mouse_pos) override;
    void render() override;
};