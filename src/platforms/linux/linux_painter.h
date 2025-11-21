#pragma once

#include "../../painter.h"

#include <ncurses.h>
#include <locale>

class linux_Painter : public Painter
{
public:
    linux_Painter();
    ~linux_Painter();

    virtual void SetRed() override;
    virtual void SetHighlightRed() override;
    virtual void SetSelectRed() override;

    virtual void SetBlue() override;
    virtual void SetHighlightBlue() override;
    virtual void SetSelectBlue() override;

    virtual void ClearColor() override;

    virtual void write(const std::string& str) const override;

    virtual void clearTerminal() const override;

private:
    short m_CurrentAttr;
};