#ifndef I_FOCUSABLE_H
#define I_FOCUSABLE_H

class IFocusable {
public:
    virtual void getFocus() = 0;
    virtual void looseFocus() = 0;

    virtual ~IFocusable() = default;
};

#endif
