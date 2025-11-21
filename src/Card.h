#pragma once

#include <unordered_map>
#include <cstdlib>
#include <sstream>
#include <string>

// Card Peices for both windows and linux
#ifdef _WIN32
#define DIAMOND_SYMBOL            "D"
#define HEART_SYMBOL              "H"
#define SPADE_SYMBOL              "S"
#define CLUB_SYMBOL               "C"

#define NULL_TOP                  "[--]"
#define HIDDEN_TOP                "[##]"
#define NULL_BOTTOM               "[--]"
#define HIDDEN_BOTTOM             "[##]"
#define CARD_CORNER_TOP_LEFT      "["
#define CARD_CORNER_TOP_RIGHT     "]"
#define CARD_CORNER_BOTTOM_LEFT   "["
#define CARD_CORNER_BOTTOM_RIGHT  "]"
#define CARD_BAR                  "-"
#else
// linux gets fancier symbols because their terminals can handle them
#define DIAMOND_SYMBOL            u8"♦"
#define HEART_SYMBOL              u8"♥"
#define SPADE_SYMBOL              u8"♠"
#define CLUB_SYMBOL               u8"♣"

#define NULL_TOP                  u8"┌──┐"
#define HIDDEN_TOP                u8"┌─#┐"
#define NULL_BOTTOM               u8"└──┘"
#define HIDDEN_BOTTOM             u8"└#─┘"
#define CARD_CORNER_TOP_LEFT      u8"┌"
#define CARD_CORNER_TOP_RIGHT     u8"┐"
#define CARD_CORNER_BOTTOM_LEFT   u8"└"
#define CARD_CORNER_BOTTOM_RIGHT  u8"┘"
#define CARD_BAR                  u8"─"
#endif

#define NULL_CARD 0b01000000    // the 2nd bit is never used so it can be used to indecate if the card is null (bad card)

namespace Card
{
	/* Cards are stored in a single byte */
	typedef unsigned char Card;

	/* Creates a card stored within a single byte 
	 *   | if the card is visible (1 or 0)
	 *   1010 0001 <- the value of the card (0 - 16)  -- This card would be a visible Ace of Spades.
	 *     ^^- the suit of the card (0 - 3)
	*/
	static Card CreateCard(unsigned short Suit, unsigned short Value, bool visible = false)
	{
		Card outCard = 0;
		/* stores the card value in the lower 4 bits */
		if (Value < 16)
		outCard = static_cast<Card>(Value);
		else 
			return NULL_CARD;

		/*stores card's suit in the bits before the value*/
		if (Suit < 4)
		outCard |= static_cast<Card>(Suit << 4);
		else 
			return NULL_CARD;

		/*stores if the card is hidden or not in it top most bit (like its sign)*/
		if (visible)
			outCard |= 0x80; // (1 << 8)

		return outCard;
	}

	/* Stores single options of a card in the minimul amount ob bits */
	struct CardParameter
	{
		union // unioned to allow the reuse of the same struct for all three parameter.
		{
			unsigned short Value : 4; // 4 bits for the value
			unsigned short Suit : 2;  // 2 bits for the suit
			bool Visible : 1;         // 1 bit for its visibility
		};
	};

	/* Returns the Value of the card (packed in the first four bits) 
	 * returned in the value parameter of the returned CardParameter.
	 */
	static CardParameter Value(const Card& card)
	{
		CardParameter out;
		out.Value = card & 0xFF;
		return out;
	}

	/* Returns the face of the card
	 * return stored in the suit value of the CardParameter
	 */
	static CardParameter Suit(const Card& card)
	{
		CardParameter out;
		out.Suit = (card >> 4) & 0xF;
		return out;
	}

	/* Returns the visibility of the card
	 * return stored in the Visible parameter of CarParameters
	 */
	static CardParameter Visible(const Card& card)
	{
		CardParameter out;
		out.Visible = (card >> 7) & 0b1;
		return out;
	}

	/* Returns if the card is null */
	static bool Null(const Card& card)
	{
		return (card & NULL_CARD) == NULL_CARD;
	}

	/*flips the null bit marking the card as null*/
	static void Nullify(Card& card)
	{
		card |= NULL_CARD;
	}

	/* Maps The suit to its symbol - used for to string (str) to get the correct symbol*/
	static std::unordered_map<unsigned short, const std::string> s_SuitMap = {
		{0b0,  DIAMOND_SYMBOL},
		{0b1,  HEART_SYMBOL},
		{0b10, SPADE_SYMBOL},
		{0b11, CLUB_SYMBOL},
	};

	/* Maps certain card values to a face value - used for to string (str) to get a possible face symbol*/
	static std::unordered_map<unsigned short, std::string> s_FaceMap = {
		{1, "A"},
		{11, "J"},
		{12, "Q"},
		{13, "K"},
	};

	/** !DEPRICATED!
	 * prints out the entire card on a single line - for debug purposes and older version
	 */
	static const std::string str(const Card& card)
	{
		if (!Visible(card).Visible) // only need to print if it is visible
			return "[  ]"; // hidden card
		
		std::stringstream out;
		if (Suit(card).Suit < 2)
			out << "\033[31m[";
		else
			out << "\033[34m[";

		if (s_FaceMap.count(Value(card).Value) > 0)
			out << s_FaceMap[Value(card).Value];
		else
			out << Value(card).Value;
		
		out << s_SuitMap[Suit(card).Suit] << "]\033[0m";
		return out.str();
	}

	/**
	 * prints out the top portion of the card
	 */
	static const std::string str_top(const Card& card)
	{
		if (Null(card))
			return NULL_TOP; // blank (none) card
		else if (!Visible(card).Visible) // only need to print if it is visible
			return HIDDEN_TOP; // hidden card

		std::stringstream out;
		out << CARD_CORNER_TOP_LEFT;

		unsigned short val = Value(card).Value;
		if (val == 10)
			out << "10";
		else if (s_FaceMap.count(val))
			out << CARD_BAR << s_FaceMap[val];
		else
			out <<  CARD_BAR << val;

		out << CARD_CORNER_TOP_RIGHT;

		return out.str();
	}
	/**
	 * prints out the lower portion of the card 
	 */
	static const std::string str_bottom(const Card& card)
	{
		if (Null(card))
			return NULL_BOTTOM; // blank (none) card
		else if (!Visible(card).Visible) // only need to print if it is visible
			return HIDDEN_BOTTOM; // hidden card

		std::stringstream out;

		out << CARD_CORNER_BOTTOM_LEFT << s_SuitMap[Suit(card).Suit] << CARD_BAR << CARD_CORNER_BOTTOM_RIGHT;
		return out.str();
	}

	/*Reveals the card by flipping the top (8th) bit*/
	static void Reveal(Card& card)
	{
		card |= 0x80;
	}
}
