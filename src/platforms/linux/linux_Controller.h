#pragma once

#include "../../Controller.h"

class linux_Controller : public Controller
{
public:
    linux_Controller();
    ~linux_Controller();

    virtual const int  ConsumeInput() const override;
};