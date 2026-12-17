#pragma once
#include "raylib.h"
#include "IElement.hpp"
#include "Button.hpp"
#include <vector>
#include <string>


class ButtonContainer : public IElement {
private:
    Rectangle rect;
    Color color;
    std::vector<Button> buttons;

public:
    ButtonContainer(Rectangle rect, Color color, std::vector<Button> buttons = std::vector<Button>());

    void update(Vector2 mouse_pos) override;
    void render() override;
};