#ifndef COW_H
#define COW_H

#include "animal.h"

class Cow: public Animal {
public:
    explicit Cow(const AnimalConfig& attributes);
    std::optional<item_t> onClick() override;
    void collectMilk();
    void update() override;
    std::optional<item_t> availableMilk() const;

private:
    bool ready;
};

#endif
