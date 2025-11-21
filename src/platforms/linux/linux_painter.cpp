#include "linux_painter.h"

Painter* Painter::Createpainter()
{
    return new linux_Painter();
}

linux_Painter::linux_Painter()
    : m_CurrentAttr(0)
{
    setlocale(LC_ALL, "");
    initscr();
    keypad(stdscr, TRUE);
    noecho();

    start_color();

    init_pair(1, COLOR_RED, COLOR_BLACK);
    init_pair(2, COLOR_RED, COLOR_CYAN);

    init_pair(3, COLOR_BLUE, COLOR_BLACK);
    init_pair(4, COLOR_BLUE, COLOR_CYAN);

    init_pair(5, COLOR_RED, COLOR_MAGENTA);
    init_pair(6, COLOR_BLUE, COLOR_MAGENTA);
}

linux_Painter::~linux_Painter()
{
    endwin();
}

void linux_Painter::SetRed()
{
    attron(COLOR_PAIR(1));
    m_CurrentAttr = 1;
}

void linux_Painter::SetHighlightRed()
{
    attron(COLOR_PAIR(2));
    m_CurrentAttr = 2;
}

void linux_Painter::SetSelectRed()
{
    attron(COLOR_PAIR(5));
    m_CurrentAttr = 5;
}

void linux_Painter::SetBlue()
{
    attron(COLOR_PAIR(3));
    m_CurrentAttr = 3;
}

void linux_Painter::SetHighlightBlue()
{
    attron(COLOR_PAIR(4));
    m_CurrentAttr = 4;
}

void linux_Painter::SetSelectBlue()
{
    attron(COLOR_PAIR(6));
    m_CurrentAttr = 6;
}

void linux_Painter::ClearColor()
{
    attroff(COLOR_PAIR(m_CurrentAttr));
    m_CurrentAttr = 0;
}

void linux_Painter::write(const std::string& str) const
{
    printw("%s", str.c_str());
}

void linux_Painter::clearTerminal() const
{
    clear();
}