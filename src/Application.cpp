#include "Application.h"

#include "KeyInputs.h"

Application::Application()
{
    m_Highlight = {CardManager::BoardPeices::Tableu, -1};
    m_Selected  = {CardManager::BoardPeices::Tableu, -1};

    m_Manager    = std::make_unique<CardManager>();
    m_Controller = Controller::CreateController();
}

Application::~Application()
{
    delete m_Controller;
    m_Controller = nullptr;
}

void Application::Run()
{
    m_Playing = true;

    m_Manager->str();
    while(m_Playing)
    {
        OnInput(m_Controller->ConsumeInput());
        m_Manager->str(m_Highlight, m_Selected);

        if (m_Manager->CheckWinCondition())
            m_Playing = false;
    }
}

static int Clamp(int &val, int max, in min)
{
    val = std::min(std::max(val, min), max);
}

void Application::OnInput(const int ch)
{
    switch(ch)
    {
        case 'q':
        m_Playing = false;
        break;

        case INPUT_ARROW_LEFT:
        m_Highlight.option--;
        Clamp(m_Highlight.option, 0, (m_Highlight.Location == CardManager::BoardPeices::Fountain) ? 4 : (m_Highlight.Location == CardManager::BoardPeices::Deck) ? 2 : 7);
        break;
        case INPUT_ARROW_RIGHT:
        m_Highlight.option++;
        lamp(m_Highlight.option, 0, (m_Highlight.Location == CardManager::BoardPeices::Fountain) ? 4 : (m_Highlight.Location == CardManager::BoardPeices::Deck) ? 2 : 7);
        break;
        case INPUT_ARROW_DOWN:
            switch(m_Highlight.Location)
            {
            case CardManager::BoardPeices::Tableu:
                m_Highlight.Location = CardManager::BoardPeices::Fountain;
                m_Highlight.option = 0;
                break;
            case CardManager::BoardPeices::Fountain:
                m_Highlight.Location = CardManager::BoardPeices::Deck;
                m_Highlight.option = 0;
                break;
            case CardManager::BoardPeices::Deck:
                m_Highlight.Location = CardManager::BoardPeices::Tableu;
                m_Highlight.option = 0;
                break;
            }
            break;
        case INPUT_ARROW_UP:
            switch(m_Highlight.Location)
            {
            case CardManager::BoardPeices::Tableu:
                m_Highlight.Location = CardManager::BoardPeices::Deck;
                m_Highlight.option = 0;
                break;
            case CardManager::BoardPeices::Fountain:
                m_Highlight.Location = CardManager::BoardPeices::Tableu;
                m_Highlight.option = 0;
                break;
            case CardManager::BoardPeices::Deck:
                m_Highlight.Location = CardManager::BoardPeices::Fountain;
                m_Highlight.option = 0;
                break;
            }
            break;

        case INPUT_ENTER:
            if (m_Highlight.Location == CardManager::BoardPeices::Deck && m_Highlight.option > 0)
                m_Manager->PullNewCard();
            else if (m_Selected.option == -1)
            m_Selected = m_Highlight;
            else
            {
                if (m_Highlight.Location == CardManager::BoardPeices::Tableu &&
                    m_Selected.Location  == CardManager::BoardPeices::Tableu)
                {
                    m_Manager->TryMoveRow(m_Selected.option, m_Highlight.option);
                    m_Selected.option = -1;
                }
                else if (m_Highlight.Location == CardManager::BoardPeices::Tableu &&
                         m_Selected.Location  == CardManager::BoardPeices::Deck)
                {
                    m_Manager->TryPushFromHand_Tableu(m_Highlight.option);
                    m_Selected.option = -1;
                }
                else if (m_Highlight.Location == CardManager::BoardPeices::Fountain &&
                         m_Selected.Location  == CardManager::BoardPeices::Deck)
                {
                    m_Manager->TryPushFromHand_Fountain(m_Highlight.option);
                    m_Selected.option = -1;
                }
                else if (m_Highlight.Location == CardManager::BoardPeices::Fountain &&
                         m_Selected.Location  == CardManager::BoardPeices::Tableu)
                {
                    m_Manager->TryPushToFountain(m_Selected.option, m_Highlight.option);
                    m_Selected.option = -1;
                }
                else if (m_Selected.Location == CardManager::BoardPeices::Fountain)
                    m_Selected.option = -1;
            }
            break;;
    }
}