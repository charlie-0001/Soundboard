#include "headers/my_utils.hpp"

Vector2 CenterPositionInRect(Rectangle bounds, Rectangle other_bounds) {
    return Vector2(
        bounds.x + (bounds.width - other_bounds.width) / 2.0f,
        bounds.y + (bounds.height - other_bounds.height) / 2.0f
    );
}