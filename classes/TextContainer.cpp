#include "TextContainer.hpp"
#include "my_utils.hpp"


TextContainer::TextContainer(Rectangle bounds, Color color, std::string text, int font_size) :
    bounds(bounds), 
    color(color), 
    text(text),
    font_size(font_size) {}

void TextContainer::update(Vector2 mouse_pos) {

}

void TextContainer::render() {
    DrawRectangleRec(bounds, color);

    if (text.size() != 0) {
        float text_width = (float)MeasureText(text.c_str(), font_size);
        float text_height = (float)font_size;
    
        Vector2 center = CenterPositionInRect(bounds, Rectangle(0, 0, text_width, text_height));
        DrawText(text.c_str(), (int)center.x, (int)center.y, font_size, BLACK);
    }
}