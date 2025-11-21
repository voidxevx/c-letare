#pragma once

#include <string>

class Painter
{
public:
    Painter() {}
    virtual ~Painter() {}

    virtual void SetRed() = 0;
    virtual void SetHighlightRed() = 0;
    virtual void SetSelectRed() = 0;

    virtual void SetBlue() = 0;
    virtual void SetHighlightBlue() = 0;
    virtual void SetSelectBlue() = 0;

    virtual void ClearColor() = 0;

    virtual void write(const std::string& str) const = 0;

    virtual void clearTerminal() const = 0;

    static Painter* Createpainter();
};