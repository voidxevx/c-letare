#include "win32_Controller.h"

Controller* Controller::CreateController()
{
	return new win32_Controller();
}

win32_Controller::win32_Controller()
{

}

win32_Controller::~win32_Controller()
{

}

const int win32_Controller::ConsumeInput() const
{
	int ch = _getch();
	if (ch == 0xE0 || ch == 0xF0)
		ch = _getch();

	return ch;
}