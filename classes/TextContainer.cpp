#include "../headers/TextContainer.hpp"
#include "../headers/my_utils.hpp"


TextContainer::TextContainer(Rectangle rect, Color color, std::string text, Color text_color, int font_size, bool is_rainbow) :
    rect(rect), 
    color(color), 
    text(text),
    font_size(font_size),
    text_color(text_color),
    is_rainbow(is_rainbow),
    _hue(_hue) {}

void TextContainer::update(Vector2 mouse_pos) {

}

void TextContainer::render() {
    DrawRectangleRec(rect, color);
    DrawBorders(rect);

    if (is_rainbow) {
        _hue = (float)GetTime() * 120, 360;
        text_color = ColorFromHSV(_hue, 1, 1);
    }

    if (text.size() != 0) {
        float text_width = MeasureText(text.c_str(), font_size);
        float text_height = font_size;
    
        Rectangle text_rect(Rectangle(0, 0, text_width, text_height));
        Vector2 center = CenterPositionInRect(rect, text_rect);
        DrawText(text.c_str(), center.x, center.y, font_size, text_color);
    }

}