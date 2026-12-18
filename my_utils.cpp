#include "headers/my_utils.hpp"


/*
 * @returns Vector 2 with position of centered rect_to_center relative to rect.
 */
Vector2 CenterPositionInRect(const Rectangle& rect, const Rectangle& rect_to_center) {
    return Vector2{
        rect.x + (rect.width - rect_to_center.width) / 2.0f,
        rect.y + (rect.height - rect_to_center.height) / 2.0f
    };
}

/*
 * @brief Centers a rect.
 */
void CenterRectInRect(const Rectangle& rect, Rectangle& rect_to_center) {
    Vector2 pos = CenterPositionInRect(rect, rect_to_center);
    rect_to_center.x = pos.x;
    rect_to_center.y = pos.y;
}
/*
 * @brief Draws a windows 96 style border around a rectangle.
 */
void DrawBorders(Rectangle rect) {
    Vector2 top_left     = {rect.x, rect.y};
    Vector2 top_right    = {rect.x + rect.width, rect.y};
    Vector2 bottom_left  = {rect.x, rect.y + rect.height};
    Vector2 bottom_right = {rect.x + rect.width, rect.y + rect.height};

    float thickness = 3.0f;

    DrawLineEx(top_left, top_right, thickness, WHITE);
    DrawLineEx(top_left, bottom_left, thickness, WHITE);
    DrawLineEx(bottom_left, bottom_right, thickness, DARKGRAY);
    DrawLineEx(top_right, bottom_right, thickness, DARKGRAY); 
}