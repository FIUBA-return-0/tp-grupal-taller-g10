#include "ui_component.h"

UIComponent::UIComponent(int x, int y, int width, int height):
        x(x), y(y), width(width), height(height) {}

int UIComponent::getX() const { return x; }
int UIComponent::getY() const { return y; }
int UIComponent::getWidth() const { return width; }
int UIComponent::getHeight() const { return height; }

void UIComponent::setPosition(int x, int y) {
    this->x = x;
    this->y = y;
}
