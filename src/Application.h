#pragma once

#include "Controller.h"
#include "CardManager.h"

#include <memory>

class Application
{
public:
    Application();
    ~Application();

    void Run();

    void OnInput(const int ch);

private:
    std::unique_ptr<CardManager> m_Manager;
    Controller*  m_Controller;

    CardManager::BoardSelection m_Highlight;
    CardManager::BoardSelection m_Selected;

    bool m_Playing;
};
