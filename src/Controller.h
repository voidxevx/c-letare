#pragma once

#include "CardManager.h"

class Controller
{
public:
    Controller() {}
    virtual ~Controller() {}

    virtual const int  ConsumeInput() const = 0;

    static Controller* CreateController();
};