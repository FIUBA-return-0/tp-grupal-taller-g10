#include "animal.h"

Animal::Animal(const AnimalConfig& attributes): attributes(attributes), days_since_produced(0) {}

ItemType Animal::getType() const { return attributes.animal_type; }
