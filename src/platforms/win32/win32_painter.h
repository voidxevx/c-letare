#pragma once

#include "../../painter.h"

class win32_Painter : public Painter
{
public:
	win32_Painter();
	~win32_Painter();

	virtual void SetRed() override;
	virtual void SetHighlightRed() override;
	virtual void SetSelectRed() override;

	virtual void SetBlue() override;
	virtual void SetHighlightBlue() override;
	virtual void SetSelectBlue() override;

	virtual void ClearColor() override;

	virtual void write(const std::string& str) const override;

	virtual void clearTerminal() const override;

};