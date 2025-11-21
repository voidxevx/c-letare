#pragma once

#include "../../Controller.h"

#include <conio.h>

class win32_Controller : public Controller
{
public:
	win32_Controller();
	~win32_Controller();

	virtual const int ConsumeInput() const override;
};