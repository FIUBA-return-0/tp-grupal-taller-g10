#include "ui_component.h"

UIComponent::UIComponent(int x, int y, int width, int height):
        x(x), y(y), width(width), height(height) {}

int UIComponent::getX() const { return x; }

int UIComponent::getY() const { return y; }

int UIComponent::getWidth() const { return width; }

int UIComponent::getHeight() const { return height; }

void UIComponent::setVisible(bool visible) { this->visible = visible; }

bool UIComponent::isVisible() const { return this->visible; }

void UIComponent::setPosition(int x, int y) {
    this->x = x;
    this->y = y;
}

bool UIComponent::isMouseOver(int pos_mouse_x, int pos_mouse_y) {
    return (pos_mouse_x >= x && pos_mouse_x < x + width && pos_mouse_y >= y &&
            pos_mouse_y < y + height);
}
