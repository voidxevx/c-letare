#include "win32_painter.h"

#include <iostream>

Painter* Painter::Createpainter()
{
	return new win32_Painter;
}

win32_Painter::win32_Painter()
{
	
}

win32_Painter::~win32_Painter()
{

}

void win32_Painter::SetRed()
{
	std::cout << "\033[31m";
}

void win32_Painter::SetHighlightRed()
{
	std::cout << "\033[31m\033[46m";
}

void win32_Painter::SetSelectRed()
{
	std::cout << "\033[31m\033[45m";
}

void win32_Painter::SetBlue()
{
	std::cout << "\033[34m";
}

void win32_Painter::SetHighlightBlue()
{
	std::cout << "\033[34m\033[46m";
}

void win32_Painter::SetSelectBlue()
{
	std::cout << "\033[34m\033[45m";
}

void win32_Painter::ClearColor()
{
	std::cout << "\033[0m";
}

void win32_Painter::write(const std::string& str) const
{
	std::cout << str;
}

void win32_Painter::clearTerminal() const
{
	system("cls");
}