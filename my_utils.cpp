#include "headers/my_utils.hpp"

/*
 * @brief 
 * @returns center position vector2 for other_rect relative to rect
 */
Vector2 CenterPositionInRect(Rectangle rect, Rectangle other_rect) {
    return Vector2(
        rect.x + (rect.width - other_rect.width) / 2.0f,
        rect.y + (rect.height - other_rect.height) / 2.0f
    );
}

/*
 * @brief draws windows 96 style borders around a rectangle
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