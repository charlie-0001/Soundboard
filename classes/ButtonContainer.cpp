#include "../headers/ButtonContainer.hpp"
#include "../headers/my_utils.hpp"


ButtonContainer::ButtonContainer(Rectangle rect, Color color, std::vector<Button> buttons) :
    rect(rect),
    color(color),
    buttons(buttons) {}

void ButtonContainer::update(Vector2 mouse_pos) {

}

void ButtonContainer::render() {
    DrawRectangleRec(rect, color);   
}

// this should have a scroll bar eventually for all the sound buttons
