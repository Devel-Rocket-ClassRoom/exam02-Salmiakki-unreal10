#pragma once
#include <vector>
#include "Card.h"
using namespace std;

//this class is for managing the card piles in a combat, such as the player's hand, the deck, and your opponent's hand.

class CardPile
{
protected:
	//vector<Card> Cards;
public:
	void Shuffle();
	void DrawCard(int howMany = 1);

};

