#include "linux_Controller.h"

#include <ncurses.h>

Controller* Controller::CreateController()
{
    return new linux_Controller();
}

linux_Controller::linux_Controller()
{

}

linux_Controller::~linux_Controller()
{

}

const int linux_Controller::ConsumeInput() const
{
    return getch();
}