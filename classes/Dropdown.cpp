#include "../headers/Dropdown.hpp"
#include "../headers/my_utils.hpp"


Dropdown::Dropdown(Rectangle rect, Color color) :
    rect(rect),
    color(color) {}

void Dropdown::update(Vector2 mouse_pos) {

}

void Dropdown::render() {
    DrawRectangleRec(rect, color); 
    DrawBorders(rect);
}