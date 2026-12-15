#include "Button.hpp"
#include "my_utils.hpp"


Button::Button(Rectangle bounds, Color color, std::string text, int font_size = 30) :
    bounds(bounds), 
    base_color(color), 
    current_color(color), 
    text(text),
    font_size(font_size) {}

void Button::update(Vector2 mouse_pos) {
    bool is_hovering = CheckCollisionPointRec(mouse_pos, bounds);

    if (is_hovering) {
        if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
            current_color = ColorBrightness(base_color, -0.4f);
        } else
            current_color = ColorBrightness(base_color, -0.2f);

        if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) {
            on_click();
        }
    } else {
        current_color = base_color;
    }
}

void Button::render() {
    DrawRectangleRec(bounds, current_color);

    if (text.size() != 0) {
        float text_width = (float)MeasureText(text.c_str(), font_size);
        float text_height = (float)font_size;
    
        Vector2 center = CenterPositionInRect(bounds, Rectangle(0, 0, text_width, text_height));
        DrawText(text.c_str(), (int)center.x, (int)center.y, font_size, BLACK);
    }
}

void Button::on_click() {
    // play sound effect here!!
}