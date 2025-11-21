#include "CardManager.h"

#include <ctime>
#include <random>
#include <utility>
#include <sstream>
#include <cstdlib>

// different peices of the table for windows and linux
#ifdef _WIN32
#define TABLE_TOP           "--------------------------------------\n"
#define TABLE_SIDE_A        "| "                               
#define TABLE_SIDE_B        "|\n"
#define TABLE_SIDE_C        "|  "
#define TABLE_SIDE_D        "          |\n"
#define TABLE_CORNER_LEFT   "---" 
#define TABLE_BAR           "--"             
#define TABLE_CORNER_RIGHT  "-----------\n"
#else
#define TABLE_TOP           u8"╔════════════════════════════════════╗\n"
#define TABLE_SIDE_A        u8"║ "                               
#define TABLE_SIDE_B        u8"║\n"
#define TABLE_SIDE_C        u8"║  "
#define TABLE_SIDE_D        u8"          ║\n"
#define TABLE_CORNER_LEFT   u8"╚══" 
#define TABLE_BAR           u8"══"             
#define TABLE_CORNER_RIGHT  u8"══════════╝\n"
#endif

CardManager::CardManager()
{
    // instantiates the painter for the current build
    m_Painter = Painter::Createpainter();

    srand((unsigned int)time(0));
    m_Deck = (Card::Card*)malloc(52 * sizeof(Card::Card));
    m_DeckSize = 0;

    m_Discards = (Card::Card*)malloc(24 * sizeof(Card::Card));
    m_DiscardSize = 0;

    /* Creates all 52 cards */
    for (unsigned int v{1}; v <= 13; ++v) // loops through each card value (1 : Ace) (11 : jack) (12 : queen) (13 : king)
    for (unsigned int s{}; s < 4; ++s)    // loops through each suit (0 : diamonds) (1 : hearts) (2 : spades) (3: clubs)
    {
        if (m_Deck)
        m_Deck[m_DeckSize] = Card::CreateCard(s, v);
        ++m_DeckSize;
    }
    m_LargestDeck = 7;

    m_CardTableu = (Card::Card**)malloc(7 * sizeof(Card::Card*));  // allocates pointers to all seven rows
    m_TableSizes = (unsigned short*)calloc(7, sizeof(unsigned int)); // allocates storage for the table sizes
    for (unsigned int r{}; r < 7; ++r)
    {
        if (m_CardTableu && m_TableSizes && m_Deck)
        {
            m_CardTableu[r] = (Card::Card*)malloc(20 * sizeof(Card::Card)); // allocates the 20 possible spaces in the row
            m_TableSizes[r] = r + 1;
            for (unsigned int i{}; i < r + 1; ++i) // loops through each space increasing by one each row
            {

                unsigned int index = (unsigned int)floor(rand() % m_DeckSize);    // picks a random card
                std::swap(m_Deck[index], m_Deck[m_DeckSize - 1]);   // swaps the top and picked card index
                if (m_CardTableu[r])
                {
                    m_CardTableu[r][i] = std::move(m_Deck[m_DeckSize - 1]);    // pushes the card to the table
                    if (r == i)
                        Card::Reveal(m_CardTableu[r][i]);
                }
                --m_DeckSize;                                       // pops the last card from the deck
            }
        }
    }

    /*"shufles" all of the cards*/
    for (unsigned int i{}; i < m_DeckSize; ++i)
    {
        std::swap(m_Deck[std::rand() % m_DeckSize], m_Deck[std::rand() % m_DeckSize]); // swaps two random cards
    }



    /* initialization of fountain */
    m_Fountain = (Card::Card**)malloc(4 * sizeof(Card::Card*));
    m_FountainSizes = (unsigned short*)malloc(4 * sizeof(unsigned short));
    for (unsigned int i{}; i < 4; ++i)
    {
        m_Fountain[i] = (Card::Card*)malloc(14 * sizeof(Card::Card));
        Card::Nullify(m_Fountain[i][0]);
        m_FountainSizes[i] = 0;
    }
}

CardManager::~CardManager()
{
    free(m_Deck);
    free(m_CardTableu);
    free(m_TableSizes);
    free(m_Fountain);
    free(m_FountainSizes);
    delete m_Painter;

    m_Deck          = nullptr;
    m_CardTableu    = nullptr;
    m_TableSizes    = nullptr;
    m_Fountain      = nullptr;
    m_FountainSizes = nullptr;
    m_Painter       = nullptr;
}

bool CardManager::CheckWinCondition() const
{
    return m_FountainSizes[0] == 13 && m_FountainSizes[1] == 13 && m_FountainSizes[2] == 13 && m_FountainSizes[3] == 13;
}

void CardManager::str(const BoardSelection& highlight, const BoardSelection& selection) const
{
    m_Painter->clearTerminal();
    m_Painter->write(TABLE_TOP);
    for (unsigned int col{}; col < m_LargestDeck; ++col)
    {
        // card top
        m_Painter->write(TABLE_SIDE_A);
        for (unsigned int row{}; row < 7; ++row)
        {
            if (m_TableSizes[row] > col)
            {
                Card::Card cur = m_CardTableu[row][col];
                if(Card::Visible(cur).Visible)
                if (Card::Suit(cur).Suit < 2)
                    if ((int)row == highlight.option && highlight.Location == BoardPeices::Tableu)
                        m_Painter->SetHighlightRed();
                    else if ((int)row == selection.option && selection.Location == BoardPeices::Tableu)
                        m_Painter->SetSelectRed();
                    else
                        m_Painter->SetRed();
                else
                    if ((int)row == highlight.option && highlight.Location == BoardPeices::Tableu)
                        m_Painter->SetHighlightBlue();
                    else if ((int)row == selection.option && selection.Location == BoardPeices::Tableu)
                        m_Painter->SetSelectBlue();
                    else
                        m_Painter->SetBlue();

                m_Painter->write(Card::str_top(cur));
                m_Painter->write(" ");
                m_Painter->ClearColor();
            }
            else
            {
                if ((int)row == highlight.option && highlight.Location == BoardPeices::Tableu)
                    m_Painter->SetHighlightRed();
                m_Painter->write("     ");
                m_Painter->ClearColor();
            }
        }
        m_Painter->write(TABLE_SIDE_B);

        // card bottom
        m_Painter->write(TABLE_SIDE_A);
        for (unsigned int row{}; row < 7; ++row)
        {
            if (m_TableSizes[row] > col)
            {
                Card::Card cur = m_CardTableu[row][col];
                if(Card::Visible(cur).Visible)
                if (Card::Suit(cur).Suit < 2)
                    if ((int)row == highlight.option && highlight.Location == BoardPeices::Tableu)
                        m_Painter->SetHighlightRed();
                    else if ((int)row == selection.option && selection.Location == BoardPeices::Tableu)
                        m_Painter->SetSelectRed();
                    else
                        m_Painter->SetRed();
                else
                    if ((int)row == highlight.option && highlight.Location == BoardPeices::Tableu)
                        m_Painter->SetHighlightBlue();
                    else if ((int)row == selection.option && selection.Location == BoardPeices::Tableu)
                        m_Painter->SetSelectBlue();
                    else
                        m_Painter->SetBlue();

                // out << Card::str_top(cur) << " ";
                m_Painter->write(Card::str_bottom(cur));
                m_Painter->write(" ");
                m_Painter->ClearColor();
            }
            else
            {
                if ((int)row == highlight.option && highlight.Location == BoardPeices::Tableu)
                    m_Painter->SetHighlightRed();
                m_Painter->write("     ");
                m_Painter->ClearColor();
            }
        }
        m_Painter->write(TABLE_SIDE_B);

    }

    /* printing the fountain and deck*/
    m_Painter->write(TABLE_SIDE_C);
    for (unsigned int i{}; i < 4; ++i)
    {
        Card::Card cur;
        if (m_FountainSizes[i] == 0)
            cur = NULL_CARD;
        else 
            cur = m_Fountain[i][m_FountainSizes[i] - 1];
            if ((int)i == highlight.option && highlight.Location == BoardPeices::Fountain)
                m_Painter->SetHighlightRed();
            else if ((int)i == selection.option && selection.Location == BoardPeices::Fountain)
                m_Painter->SetSelectRed();
            else
                if(Card::Visible(cur).Visible)
                    m_Painter->SetRed();
        else
            if ((int)i == highlight.option && highlight.Location == BoardPeices::Fountain)
                m_Painter->SetHighlightBlue();
            else if ((int)i == selection.option && selection.Location == BoardPeices::Fountain)
                m_Painter->SetSelectBlue();
            else
                if(Card::Visible(cur).Visible)
                    m_Painter->SetBlue();

        m_Painter->write(Card::str_top(cur));
        m_Painter->ClearColor();
        m_Painter->write("  ");
    }

    m_Painter->write(TABLE_SIDE_D);

    m_Painter->write(TABLE_CORNER_LEFT);
    for (unsigned int i{}; i < 4; ++i)
    {
        Card::Card cur;
        if (m_FountainSizes[i] == 0)
            cur = NULL_CARD;
        else 
            cur = m_Fountain[i][m_FountainSizes[i] - 1];
            
        if (Card::Suit(cur).Suit < 2)
            if ((int)i == highlight.option && highlight.Location == BoardPeices::Fountain)
                m_Painter->SetHighlightRed();
            else if ((int)i == selection.option && selection.Location == BoardPeices::Fountain)
                m_Painter->SetSelectRed();
            else
                if(Card::Visible(cur).Visible)
                m_Painter->SetRed();
        else
            if ((int)i == highlight.option && highlight.Location == BoardPeices::Fountain)
                m_Painter->SetHighlightBlue();
            else if ((int)i == selection.option && selection.Location == BoardPeices::Fountain)
                m_Painter->SetSelectBlue();
            else
                if(Card::Visible(cur).Visible)
                m_Painter->SetBlue();
        m_Painter->write(Card::str_bottom(cur));
        m_Painter->ClearColor();
        m_Painter->write(TABLE_BAR);
    }
    m_Painter->write(TABLE_CORNER_RIGHT);

    /* printing the deck */

    Card::Card deck_top = m_Deck[m_DeckSize - 1];
    Card::Reveal(deck_top);
    m_Painter->write("-");
    if (Card::Suit(deck_top).Suit < 2)
        if (highlight.Location == BoardPeices::Deck && highlight.option == 0)
            m_Painter->SetHighlightRed();
        else if (selection.Location == BoardPeices::Deck && selection.option == 0)
            m_Painter->SetSelectRed();
        else
            m_Painter->SetRed();
    else
        if (highlight.Location == BoardPeices::Deck && highlight.option == 0)
            m_Painter->SetHighlightBlue();
        else if (selection.Location == BoardPeices::Deck && selection.option == 0)
            m_Painter->SetSelectBlue();
        else
            m_Painter->SetBlue();

    m_Painter->write(Card::str_top(deck_top));
    m_Painter->ClearColor();

    if (highlight.Location == BoardPeices::Deck && highlight.option > 0)
        m_Painter->SetHighlightRed();
    m_Painter->write(" New");
    m_Painter->ClearColor();

    m_Painter->write("\n ");

    if (Card::Suit(deck_top).Suit < 2)
        if (highlight.Location == BoardPeices::Deck && highlight.option == 0)
            m_Painter->SetHighlightRed();
        else if (selection.Location == BoardPeices::Deck && selection.option == 0)
            m_Painter->SetSelectRed();
        else
            m_Painter->SetRed();
    else
        if (highlight.Location == BoardPeices::Deck && highlight.option == 0)
            m_Painter->SetHighlightBlue();
        else if (selection.Location == BoardPeices::Deck && selection.option == 0)
            m_Painter->SetSelectBlue();
        else
            m_Painter->SetBlue();

    m_Painter->write(Card::str_bottom(deck_top));
    m_Painter->ClearColor();
    m_Painter->write("\n'q' to quit");
}

void CardManager::GetLargestDeck()
{
    unsigned int largest{};
    for (unsigned int i{}; i < 7; ++i)
    {
        if (m_TableSizes[i] > largest)
            largest = m_TableSizes[i];
    }
    m_LargestDeck = largest;
}

const bool CardManager::CheckRow(const Card::Card& card, const unsigned int row) const
{
    Card::Card topCard = m_CardTableu[row][m_TableSizes[row] - 1];
    unsigned short cardValue = Card::Value(card).Value;
    unsigned short topCardValue = Card::Value(topCard).Value;

    if (!(topCardValue - cardValue == 1))
        return false;

    unsigned short cardSuit = Card::Suit(card).Suit;
    unsigned short topCardSuit = Card::Suit(topCard).Suit;

    return (cardSuit < 2 && topCard >= 2) || (cardSuit >= 2 && topCardSuit < 2);
}

void CardManager::TryMoveRow(const unsigned int rowA, const unsigned int rowB)
{
    bool first = false;
    unsigned int size = m_TableSizes[rowA];
    for (unsigned int i{}; i < size; ++i)
    {
        Card::Card checkCard = m_CardTableu[rowA][i];
        if (Card::Visible(checkCard).Visible && (CheckRow(checkCard, rowB) || m_TableSizes[rowB] == 0))
        {
            m_CardTableu[rowB][m_TableSizes[rowB]] = std::move(checkCard);
            m_CardTableu[rowA][i] = NULL_CARD;
            m_TableSizes[rowB]++;

            if (!first)
            {
                first = true;
                m_TableSizes[rowA] = i;
                Card::Reveal(m_CardTableu[rowA][m_TableSizes[rowA] - 1]);
            }
        }
    }

    GetLargestDeck();
}

void CardManager::TryPushFromHand_Tableu(const unsigned int row)
{
    Card::Card card = m_Deck[m_DeckSize - 1];
    if (CheckRow(card, row) || m_TableSizes[row] == 0)
    {
        Card::Reveal(card);
        m_CardTableu[row][m_TableSizes[row]] = std::move(card);
        m_Deck[m_DeckSize - 1] = NULL_CARD;
        ++m_TableSizes[row];
        --m_DeckSize;
    }

    GetLargestDeck();
    CheckDeck();
}

void CardManager::TryPushFromHand_Fountain(const unsigned int row)
{
    Card::Card card = m_Deck[m_DeckSize - 1];
    if (m_FountainSizes[row] == 0 && Card::Value(card).Value == 1)
    {
        Card::Reveal(card);
        m_Fountain[row][0] = std::move(card);
        ++m_FountainSizes[row];
        m_Deck[m_DeckSize - 1] = NULL_CARD;
        --m_DeckSize;

        return;
    }

    
    Card::Card topCard = m_Fountain[row][m_FountainSizes[row] - 1];
    unsigned short cardValue = Card::Value(card).Value;
    unsigned short topCardValue = Card::Value(topCard).Value;
    
    if (cardValue - topCardValue != 1)
        return;
    
    unsigned short CardSuit = Card::Suit(card).Suit;
    unsigned short topCardSuit = Card::Suit(topCard).Suit;

    if (CardSuit == topCardSuit)
    {
        Card::Reveal(card);
        m_Fountain[row][m_FountainSizes[row]] = std::move(card);
        ++m_FountainSizes[row];
        m_Deck[m_DeckSize - 1] = NULL_CARD;
        --m_DeckSize;
    }

    CheckDeck();
}

void CardManager::TryPushToFountain(const unsigned int row, const unsigned int fRow)
{
    Card::Card card = m_CardTableu[row][m_TableSizes[row] - 1];
    if (m_FountainSizes[fRow] == 0 && Card::Value(card).Value == 1)
    {
        Card::Reveal(card);
        m_Fountain[fRow][0] = std::move(card);
        ++m_FountainSizes[fRow];
        m_CardTableu[row][m_TableSizes[row] - 1] = NULL_CARD;
        --m_TableSizes[row];
        Card::Reveal(m_CardTableu[row][m_TableSizes[row] - 1]);

        return;
    }

    
    Card::Card topCard = m_Fountain[fRow][m_FountainSizes[fRow] - 1];
    unsigned short cardValue = Card::Value(card).Value;
    unsigned short topCardValue = Card::Value(topCard).Value;
    
    if (cardValue - topCardValue != 1)
        return;
    
    unsigned short CardSuit = Card::Suit(card).Suit;
    unsigned short topCardSuit = Card::Suit(topCard).Suit;

    if (CardSuit == topCardSuit)
    {
        Card::Reveal(card);
        m_Fountain[fRow][m_FountainSizes[fRow]] = std::move(card);
        ++m_FountainSizes[fRow];
        m_CardTableu[row][m_TableSizes[row] - 1] = NULL_CARD;
        --m_TableSizes[row];
        Card::Reveal(m_CardTableu[row][m_TableSizes[row] - 1]);
    }
}

void CardManager::PullNewCard()
{
    m_Discards[m_DiscardSize] = std::move(m_Deck[m_DeckSize - 1]);
    --m_DeckSize;
    ++m_DiscardSize;

    CheckDeck();
}

void CardManager::CheckDeck()
{
    if (m_DeckSize == 0)
    {
        unsigned int index = 0;
        for (int i{m_DiscardSize - 1}; i >= 0; --i, ++index)
        {
            m_Deck[index] = std::move(m_Discards[i]);
        }

        m_DeckSize = m_DiscardSize;
        m_DiscardSize = 0;
    }
}

// g++ /mnt/Dawn/c-letare/int/linux/cletare.o  /mnt/Dawn/c-letare/int/linux/Application.o /mnt/Dawn/c-letare/int/linux/CardManager.o /mnt/Dawn/c-letare/int/linux/painter.o /mnt/Dawn/c-letare/int/linux/Controller.o -lncurses -o ./cletare