
#ifndef COW_H
#define COW_H

#include <optional>

#include "animal.h"

class Cow: public Animal {
public:
    explicit Cow(const AnimalConfig& attributes);

    std::optional<item_t> onClick() override;
    void update() override;

    std::optional<item_t> availableMilk() const;
    void collectMilk();

private:
    bool ready;
};

#endif
