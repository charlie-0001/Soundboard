#pragma once


class IElement {
public:
    virtual ~IElement() = default;
    virtual void update(Vector2 mouse_pos) = 0;
    virtual void render() = 0;
};

// = 0 forces all inherited classes to have that property