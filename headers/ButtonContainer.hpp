#pragma once
#include "raylib.h"
#include "IElement.hpp"
#include "Button.hpp"
#include <vector>
#include <string>


class ButtonContainer : public IElement {
private:
    Rectangle bounds;
    Color color;
    std::vector<Button> buttons;

public:
    ButtonContainer(Rectangle bounds, Color color, std::vector<Button> = std::vector<Button>());

    void update(Vector2 mouse_pos) {

    }

    void render() {

    }
};