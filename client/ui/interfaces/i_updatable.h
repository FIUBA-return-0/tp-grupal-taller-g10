#ifndef I_UPDATABLE_H
#define I_UPDATABLE_H

class IUpdatable {
public:
    virtual void update(float delta_time) = 0;

    virtual ~IUpdatable() = default;
};

#endif
