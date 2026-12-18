#pragma once
#include "raylib.h"


Vector2 CenterPositionInRect(const Rectangle& rect, const Rectangle& rect_to_center);
void CenterRectInRect(const Rectangle& rect, Rectangle& rect_to_center);
void DrawBorders(Rectangle rect);