#pragma once

#include "Card.h"
#include "painter.h"

class CardManager
{
public:
    // initializes the deck, tableu, and foundation
    CardManager();
    ~CardManager();

    // get the amount of cards in the deck
    inline const unsigned int GetDeckSize() const { return m_DeckSize; }
    
    enum BoardPeices
    {
        Tableu,
        Deck,
        Fountain,
    };

    struct BoardSelection
    {
        BoardPeices Location;
        int option : 8;
    };
    
    // prints out the formated version of the tableu.
    // void str(const int highlight = -1, const BoardPeices focus = BoardPeices::Tableu) const;
    void str(const BoardSelection& highlight = {BoardPeices::Tableu, -1}, const BoardSelection& selection = {BoardPeices::Tableu, -1}) const;

    const bool CheckRow(const Card::Card& card, const unsigned int row) const;
    void TryMoveRow(const unsigned int rowA, const unsigned int rowB);
    void TryPushFromHand_Tableu(const unsigned int row);
    void TryPushFromHand_Fountain(const unsigned int row);
    void TryPushToFountain(const unsigned int row, const unsigned int fRow);
    
    void PullNewCard();
    void CheckDeck();

    bool CheckWinCondition() const;

    void GetLargestDeck();

private:
    // all the cards int he deck
    Card::Card* m_Deck;
    // the size of the deck
    unsigned short m_DeckSize;

    Card::Card* m_Discards;
    unsigned short m_DiscardSize;

    // 2d rows and decks of cards
    Card::Card** m_CardTableu;
    // the sizes of each deck
    unsigned short* m_TableSizes;
    unsigned short m_LargestDeck;

    // the fountain
    Card::Card** m_Fountain;
    // size of each fountain deck
    unsigned short* m_FountainSizes;

    Painter* m_Painter;
};