#ifndef _CARDSH
#define _CARDSH

#include <stdlib.h>
#include <time.h>
#include "artist.h"

#define TRUE 1;
#define FALSE 0;

typedef struct player
{
    int handSize;
    int standing;
    int busted;
    int blackJack;
    int bustedPrinted;
    int blackJackPrinted;
    int nums[8];
    int sums[2];
    char suits[8];
}playerType;

typedef struct dealer
{
    int handSize;
    int standing;
    int busted;
    int blackJack;
    int bustedPrinted;
    int blackJackPrinted;
    int cardsHidden;
    int nums[8];
    int sums[2];
    char suits[8];
}dealerType;

typedef struct deck
{
    int nums[52];
    char suits[52];
}deckType;

playerType player;
dealerType dealer;
deckType deck;
int first = TRUE;

int containsAce(char entity[]);
void hit(char entity[]);
void initDealer(void);
void initPlayer(void);
void shiftDeck(int numOver);
void stand(char entity[]);
void swapCards(int index1, int index2);

// gets sum of hand for entity with A=1
int cardSum(char entity[])
{
    int sum = 0;
    if(entity == "player")
    {
        for(int i = 0; i < player.handSize; i++)
        {
            if(player.nums[i] >= 10)
            {
                sum += 10;
            }
            else
            {
                sum += player.nums[i];
            }
        }
    }
    else
    {
        for(int i = 0; i < dealer.handSize; i++)
        {
            if(dealer.nums[i] >= 10)
            {
                sum += 10;
            }
            else
            {
                sum += dealer.nums[i];
            }
        }
    }
    return sum;
}

// gets sum of hand for entity with A=11
int cardSumAce(char entity[])
{
    int sum = 0;
    if(entity == "player")
    {
        for(int i = 0; i < player.handSize; i++)
        {
            if(player.nums[i] == 1)
            {
                sum += 11;    
            }
            else if(player.nums[i] >= 10)
            {
                sum += 10;
            }
            else
            {
                sum += player.nums[i];
            }
        }
    }
    else
    {
        for(int i = 0; i < dealer.handSize; i++)
        {
            if(dealer.nums[i] == 1)
            {
                sum += 11;
            }
            else if(dealer.nums[i] >= 10)
            {
                sum += 10;
            }
            else
            {
                sum += dealer.nums[i];
            }
        }
    }
    return sum;
}

// updates entity's blackjack variable
void checkBlackJack(char entity[])
{
    int sums[2] = {0};
    if(entity == "player")
    {
        if(containsAce(0))
        {
            sums[1] = cardSumAce(0);
        }
        sums[0] = cardSum("player");
        if(sums[0] == 21)
        {
            player.blackJack = 2;
        }
        else if(sums[1] == 21)
        {
            player.blackJack = 1;
        }
    }
    else
    {
        if(containsAce("dealer"))
        {
            sums[1] = cardSumAce("dealer");
        }
        sums[0] = cardSum("dealer");
        if(sums[0] == 21)
        {
            dealer.blackJack = 2;
        }
        else if(sums[1] == 21)
        {
            dealer.blackJack = 1;
        }
    }
}

// checks if the entity has busted
void checkBust(char entity[6])
{
    int sums[2] = {0};
    if(entity == "player")
    {
        if(containsAce("player"))
        {
            sums[1] = cardSumAce("player");
        }
        sums[0] = cardSum("player");
        if(sums[0] > 21)
        {
            player.busted = 2;
        }
        else if(sums[1] != 0 && sums[1] > 21)
        {
            player.busted = 1;
        }
    }
    else
    {
        if(containsAce("dealer"))
        {
            sums[1] = cardSumAce("dealer");
        }
        sums[0] = cardSum("dealer");
        if(sums[0] > 21)
        {
            dealer.busted = 2;
        }
        else if(sums[1] != 0 && sums[1] > 21)
        {
            dealer.busted = 1;
        }
    }
}

// updates bust and blackjack checks
void checkCards(void)
{
    checkBust("player");
    checkBust("dealer");
    if(first)
    {
        checkBlackJack("player");
        checkBlackJack("dealer");
    }
    first = FALSE;
    // prints busted or blackjack message once
    if(!player.bustedPrinted && player.busted == 2)
    {
        printBusted("player");
        player.bustedPrinted = TRUE;
        stand("player");
    }
    else if(!player.blackJackPrinted && player.blackJack > 0)
    {
        printBlackJack("player");
        player.blackJackPrinted = TRUE;
        stand("player");
    }
    if(!dealer.bustedPrinted && dealer.busted == 2)
    {
        printBusted("dealer");
        dealer.bustedPrinted = TRUE;
        stand("dealer");
    }
    else if(!dealer.blackJackPrinted && dealer.blackJack > 0)
    {
        printBlackJack("dealer");
        dealer.blackJackPrinted = TRUE;
        stand("dealer");
    }
}

// finds if an entity's hand contains an ace
int containsAce(char entity[])
{
    int contains = FALSE;
    if(entity == "player")
    {
        for(int i = 0; i < player.handSize; i++)
        {
            if(player.nums[i] == 1)
            {
                contains = TRUE;
            }
        }
    }
    else
    {
        for(int i = 0; i < dealer.handSize; i++)
        {
            if(dealer.nums[i] == 1)
            {
                contains = TRUE;
            }
        }
    }
    return contains;
}

// cuts the deck at a desired index
void cutCards(int topOfBotCutIndex)
{
    topOfBotCutIndex %= 52;
    int tempDeckNums[52] = {0};
    char tempDeckSuits[52] = {'a'};

    int counter = 0;
    // puts top pack on bottom
    for(int i = topOfBotCutIndex; i < 52; i++, counter++)
    {
        tempDeckNums[i] = deck.nums[counter];
        tempDeckSuits[i] = deck.suits[counter];
    }
    // puts bottom pack on top
    for(int i = 0; i < topOfBotCutIndex; i++, counter++)
    {
        tempDeckNums[i] = deck.nums[counter];
        tempDeckSuits[i] = deck.suits[counter];
    }
    // sets main deck to temp deck
    for(int i = 0; i < 52; i++)
    {
        deck.nums[i] = tempDeckNums[i];
        deck.suits[i] = tempDeckSuits[i];
    }
}

// deals an entity a card and updates deck
void deal(char entity[6])
{
    if(entity == "player")
    {
        player.nums[player.handSize] = deck.nums[0];
        deck.nums[0] = 0;
        player.suits[player.handSize] = deck.suits[0];
        deck.suits[0] = 'A';
        player.handSize++;
    }
    else
    {
        dealer.nums[dealer.handSize] = deck.nums[0];
        deck.nums[0] = 0;
        dealer.suits[dealer.handSize] = deck.suits[0];
        deck.suits[0] = 'A';
        dealer.handSize++;
    }
    shiftDeck(1);
}

// gets the winner of the game and returns 0(player), 1(dealer), or 2(push)
int getWinner(void)
{
    int winner = -1, pSum = 0, dSum = 0;
    // gets player sums
    int pSums[2] = {0};
    if(containsAce("player"))
    {
        pSums[0] = cardSum("player");
        pSums[1] = cardSumAce("player");
    }
    else
    {
        pSums[0] = cardSum("player");
    }
    if(!player.busted && pSums[1] != 0)
    {
        pSum = pSums[1];
    }
    else 
    {
        pSum = pSums[0];
    }
    // gets dealer sums
    int dSums[2] = {0};
    if(containsAce("dealer"))
    {
        dSums[0] = cardSum("dealer");
        dSums[1] = cardSumAce("dealer");
    }
    else
    {
        dSums[0] = cardSum("dealer");
    }
    if(!dealer.busted && dSums[1] != 0)
    {
        dSum = dSums[1];
    }
    else
    {
        dSum = dSums[0];
    }
    // calculates winner
    if(dealer.busted == 2 && player.busted != 2)
    {
        // p win
        winner = 0;
    }
    else if(player.busted == 2 && dealer.busted != 2)
    {
        // d win
        winner = 1;
    }
    else if(player.busted == 2 && dealer.busted == 2)
    {
        // push
        winner = 2;
    }
    else if(pSum > dSum)
    {
        // p win
        winner = 0;
    }
    else if(dSum > pSum)
    {
        // d win
        winner = 1;
    }
    else
    {
        // push
        winner = 2;
    }

    return winner;
}

// hits an entity
void hit(char entity[6])
{
    if(entity == "player")
    {
        deal("player");
    }
    else
    {
        deal("dealer");
    }
}

// initializes the deck
void initCards(void)
{
    for(int i = 0; i < 52; i++)
    {
        deck.nums[i] = 0;
        deck.suits[i] = 'a';
    }
    srand(time(0));
    int numCounter = 1, suitCounter = 0;
    // populates deckSuits and deckNums with card values
    for(int i = 0; i < 52; i++)
    {
        if(numCounter > 13)
        {
            numCounter = 1;
            suitCounter++;
        }
        if(suitCounter == 0)
        {
            deck.suits[i] = 'H';
        }
        else if(suitCounter == 1)
        {
            deck.suits[i] = 'D';
        }
        else if(suitCounter == 2)
        {
            deck.suits[i] = 'C';
        }
        else if(suitCounter == 3)
        {
            deck.suits[i] = 'S';
        }
        else
        {
            deck.suits[i] = 'A';
        }
        deck.nums[i] = numCounter;
        numCounter++;
    }
    //reset player and dealer hands
    for(int i = 0; i < 10; i++)
    {
        player.nums[i] = 0;
        dealer.nums[i] = 0;
        player.suits[i] = 'A';
        dealer.suits[i] = 'A';
    }
    // resets player and dealer variables
    initDealer();
    initPlayer();
    first = TRUE;
}

void initDealer(void)
{
    dealer.handSize = 0;
    dealer.standing = FALSE;
    dealer.busted = FALSE;
    dealer.blackJack = FALSE;
    dealer.bustedPrinted = FALSE;
    dealer.blackJackPrinted = FALSE;
    dealer.cardsHidden = TRUE;
    for(int i = 0; i < 8; i++)
    {
        dealer.nums[i] = 0;
        dealer.suits[i] = 'a';
    }
    dealer.sums[0] = 0;
    dealer.sums[1] = 0;
}

void initPlayer(void)
{
    player.handSize = 0;
    player.standing = FALSE;
    player.busted = FALSE;
    player.blackJack = FALSE;
    player.bustedPrinted = FALSE;
    player.blackJackPrinted = FALSE;
    for(int i = 0; i < 8; i++)
    {
        player.nums[i] = 0;
        player.suits[i] = 'a';
    }
    player.sums[0] = 0;
    player.sums[1] = 0;
}

// prints a card from a specified pack either hidden or unhidden
void printCardName(int i, int packNums[], char packSuits[], int hidden)
{
    if(hidden)
    {
        printf("    ???");
    }
    else
    {
        printCard(packNums[i], packSuits[i]);
    }
}

// prints the card sum of an entity either hidden or unhidden
void printCardSum(char entity[6], int hidden)
{
    if(entity == "player")
    {
        if(containsAce("player"))
        {
            if(cardSum("player") > 21)
            {
                printf("Sum:     BUSTED");
            }
            else if(player.blackJack > 0)
            {
                printf("Sum:  BLACKJACK");
            }
            else if(cardSumAce(0) > 21)
            {
                printf("Sum: %10d", cardSum("player"));
            }
            else
            {
                printf("Sum: %3d or %3d", cardSum("player"), cardSumAce("player"));   
            }
        }
        else
        {
            if(cardSum("player") > 21)
            {
                printf("Sum:     BUSTED");
            }
            else if(player.blackJack == 1)
            {
                printf("Sum:  BLACKJACK");
            }
            else
            {
                printf("Sum: %10d", cardSum("player"));   
            }
        }
    }
    else
    {
        if(hidden)
        {
            printf("Sum: ??????????");
        }
        else
        {
            if(containsAce("dealer"))
            {
                if(cardSum("dealer") > 21)
                {
                    printf("Sum:     BUSTED");
                }
                else if(dealer.blackJack > 0)
                {
                    printf("Sum:  BLACKJACK");
                }
                else if(cardSumAce("dealer") > 21)
                {
                    printf("Sum: %10d", cardSum("dealer"));
                }
                else
                {
                    printf("Sum: %3d or %3d", cardSum("dealer"), cardSumAce("dealer"));   
                }
            }
            else
            {
                if(cardSum("dealer") > 21)
                {
                    printf("Sum:     BUSTED");
                }
                else if(dealer.blackJack == 1)
                {
                    printf("Sum:  BLACKJACK");
                }
                else
                {
                    printf("Sum: %10d", cardSum("dealer"));   
                }
            }
        }
    }
    
}

// prints the full deck in rows of 8 cards
void printDeck(void)
{
    for(int i = 1; i <= 52; i++)
    {
        if(i == 52)
        {
            printCardName(i - 1, deck.nums, deck.suits, 0);
            printf("\n");
        }
        else if(i % 8 == 0)
        {
            printCardName(i - 1, deck.nums, deck.suits, 0);
            printf(",\n");
        }
        else
        {
            printCardName(i - 1, deck.nums, deck.suits, 0);
            printf(", ");
        }
    }
}

// prints out the hand of an entity with sum
void printHand(char entity[])
{
    int endLine = FALSE;
    if(entity == "player")
    {
        printf("||\tPlayer:\t");
        for(int i = 0; i < 8; i++)
        {
            if(!endLine)
            {
                printCardName(i, player.nums, player.suits, 0);
                if(player.nums[i + 1] == 0) 
                {
                    endLine = TRUE;
                }
            }
            else
            {
                printf("\t");
            }
        }
        printf("\t");
        printCardSum("player", 0);
        printf(" ||\n");
    }
    else
    {
        printf("||\tDealer:\t");
        for(int i = 0; i < 8; i++)
        {
            if(!endLine)
            {
                if(i != 0 && dealer.cardsHidden)
                {
                    printCardName(i, dealer.nums, dealer.suits, dealer.cardsHidden);
                }
                else
                {
                    printCardName(i, dealer.nums, dealer.suits, dealer.cardsHidden);   
                }
                if(dealer.nums[i + 1] == 0) 
                {
                    endLine = TRUE;
                }
            }
            else
            {
                printf("\t");
            }
        }
        printf("\t");
        printCardSum("dealer", dealer.cardsHidden);
        printf(" ||\n");
    }
}

void printTable(void)
{
    printBoxBar();
    printBoxCenter();
    printBoxCenter();
    printHand("dealer");
    printBoxCenter();
    printHand("player");
    printBoxCenter();
    printBoxCenter();
    printBoxBar();
    printf("\n");
}

// riffle shuffles the deck
void riffleShuffleCards(void)
{
    // swaps cards every other
    for(int i = 0; i < 52; i+=2)
    {
        swapCards(i, i+1);
    }
}

// shifts the deck up by a specified number
void shiftDeck(int numOver)
{
    for(int i = 0; i < numOver; i++)
    {
        for(int j = 1; j < 52; j++)
        {
            swapCards(j-1, j);
        }
    }
}

// shuffles the deck a specified number of times
void shuffleCards(int numShuffles)
{
    for(int i = 0; i < numShuffles; i++)
    {
        cutCards(rand() % 52);
        swapCards(rand() % 52, rand() % 52);
        riffleShuffleCards();
        shiftDeck(2);
        cutCards(rand() % 52);
    }
}

// stands an entity
void stand(char entity[])
{
    if(entity == "player")
    {
        player.standing = TRUE;
    }
    else
    {
        dealer.standing = TRUE;
    }
    
}

// swaps cards in deck at index1 and index2
void swapCards(int index1, int index2)
{
    // ensures index2 is after index1
    if(index2 > index1)
    {
        int temp = index1;
        index1 = index2;
        index2 = temp;
    }
    index1 %= 52;
    index2 %= 52;
    int tempNum = deck.nums[index1];
    char tempSuit = deck.suits[index1];
    deck.nums[index1] = deck.nums[index2];
    deck.suits[index1] = deck.suits[index2];
    deck.nums[index2] = tempNum;
    deck.suits[index2] = tempSuit;
}


#endif