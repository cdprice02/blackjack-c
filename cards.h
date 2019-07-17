#ifndef _CARDSH
#define _CARDSH

#include <stdlib.h>
#include <time.h>
#include "artist.h"

int pHandSize = 0, dHandSize = 0, pStanding = 0, dStanding = 0, pBusted = 0, dBusted = 0, pBlackJack = 0, dBlackJack = 0, dCardsHidden = 1;
int first = 1;
int pBustedPrinted = 0, dBustedPrinted = 0, pBlackJackPrinted = 0, dBlackJackPrinted = 0;
int deckNums[52] = {0}, pNums[8], dNums[8], pSums[2] = {0}, dSums[2] = {0};
char deckSuits[52] = {'a'}, pSuits[8], dSuits[8];

int containsAce(int entity);
void hit(int entity);
void shiftDeck(int numOver);
void stand(int entity);
void swapCards(int index1, int index2);

// gets sum of hand for entity with A=1
int cardSum(int entity)
{
    int sum = 0;
    if(entity == 0)
    {
        for(int i = 0; i < pHandSize; i++)
        {
            if(pNums[i] >= 10)
            {
                sum += 10;
            }
            else
            {
                sum += pNums[i];
            }
        }
    }
    else
    {
        for(int i = 0; i < dHandSize; i++)
        {
            if(dNums[i] >= 10)
            {
                sum += 10;
            }
            else
            {
                sum += dNums[i];
            }
        }
    }
    return sum;
}

// gets sum of hand for entity with A=11
int cardSumAce(int entity)
{
    int sum = 0;
    if(entity == 0)
    {
        for(int i = 0; i < pHandSize; i++)
        {
            if(pNums[i] == 1)
            {
                sum += 11;    
            }
            else if(pNums[i] >= 10)
            {
                sum += 10;
            }
            else
            {
                sum += pNums[i];
            }
        }
    }
    else
    {
        for(int i = 0; i < dHandSize; i++)
        {
            if(dNums[i] == 1)
            {
                sum += 11;
            }
            else if(dNums[i] >= 10)
            {
                sum += 10;
            }
            else
            {
                sum += dNums[i];
            }
        }
    }
    return sum;
}

// updates entity's blackjack variable
void checkBlackJack(int entity)
{
    int sums[2] = {0};
    if(entity == 0)
    {
        if(containsAce(0))
        {
            sums[1] = cardSumAce(0);
        }
        sums[0] = cardSum(0);
        if(sums[0] == 21)
        {
            pBlackJack = 2;
        }
        else if(sums[1] == 21)
        {
            pBlackJack = 1;
        }
    }
    else
    {
        if(containsAce(1))
        {
            sums[1] = cardSumAce(1);
        }
        sums[0] = cardSum(1);
        if(sums[0] == 21)
        {
            dBlackJack = 2;
        }
        else if(sums[1] == 21)
        {
            dBlackJack = 1;
        }
    }
}

// checks if the entity has busted
void checkBust(int entity)
{
    int sums[2] = {0};
    if(entity == 0)
    {
        if(containsAce(0))
        {
            sums[1] = cardSumAce(0);
        }
        sums[0] = cardSum(0);
        if(sums[0] > 21)
        {
            pBusted = 2;
        }
        else if(sums[1] != 0 && sums[1] > 21)
        {
            pBusted = 1;
        }
    }
    else
    {
        if(containsAce(1))
        {
            sums[1] = cardSumAce(1);
        }
        sums[0] = cardSum(1);
        if(sums[0] > 21)
        {
            dBusted = 2;
        }
        else if(sums[1] != 0 && sums[1] > 21)
        {
            dBusted = 1;
        }
    }
}

// updates bust and blackjack checks
void checkCards(void)
{
    checkBust(0);
    checkBust(1);
    if(first)
    {
        checkBlackJack(0);
        checkBlackJack(1);
    }
    first = 0;
    // prints busted or blackjack message once
    if(!pBustedPrinted && pBusted == 2)
    {
        printBusted(0);
        pBustedPrinted = 1;
        stand(0);
    }
    else if(!pBlackJackPrinted && pBlackJack > 0)
    {
        printBlackJack(0);
        pBlackJackPrinted = 1;
        stand(0);
    }
    if(!dBustedPrinted && dBusted == 2)
    {
        printBusted(1);
        dBustedPrinted = 1;
        stand(1);
    }
    else if(!dBlackJackPrinted && dBlackJack > 0)
    {
        printBlackJack(1);
        dBlackJackPrinted = 1;
        stand(1);
    }
}

// finds if an entity's hand contains an ace
int containsAce(int entity)
{
    int contains = 0;
    if(entity == 0)
    {
        for(int i = 0; i < pHandSize; i++)
        {
            if(pNums[i] == 1)
            {
                contains = 1;
            }
        }
    }
    else
    {
        for(int i = 0; i < dHandSize; i++)
        {
            if(dNums[i] == 1)
            {
                contains = 1;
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
        tempDeckNums[i] = deckNums[counter];
        tempDeckSuits[i] = deckSuits[counter];
    }
    // puts bottom pack on top
    for(int i = 0; i < topOfBotCutIndex; i++, counter++)
    {
        tempDeckNums[i] = deckNums[counter];
        tempDeckSuits[i] = deckSuits[counter];
    }
    // sets main deck to temp deck
    for(int i = 0; i < 52; i++)
    {
        deckNums[i] = tempDeckNums[i];
        deckSuits[i] = tempDeckSuits[i];
    }
}

// deals an entity a card and updates deck
void deal(int entity)
{
    if(entity == 0)
    {
        pNums[pHandSize] = deckNums[0];
        deckNums[0] = 0;
        pSuits[pHandSize] = deckSuits[0];
        deckSuits[0] = 'A';
        pHandSize++;
    }
    else
    {
        dNums[dHandSize] = deckNums[0];
        deckNums[0] = 0;
        dSuits[dHandSize] = deckSuits[0];
        deckSuits[0] = 'A';
        dHandSize++;
    }
    shiftDeck(1);
}

// gets the winner of the game and returns 0(player), 1(dealer), or 2(push)
int getWinner(void)
{
    int winner = -1, pSum = 0, dSum = 0;
    // gets player sums
    int pSums[2] = {0};
    if(containsAce(0))
    {
        pSums[0] = cardSum(0);
        pSums[1] = cardSumAce(0);
    }
    else
    {
        pSums[0] = cardSum(0);
    }
    if(pBusted == 0 && pSums[1] != 0)
    {
        pSum = pSums[1];
    }
    else 
    {
        pSum = pSums[0];
    }
    // gets dealer sums
    int dSums[2] = {0};
    if(containsAce(1))
    {
        dSums[0] = cardSum(1);
        dSums[1] = cardSumAce(1);
    }
    else
    {
        dSums[0] = cardSum(1);
    }
    if(dBusted == 0 && dSums[1] != 0)
    {
        dSum = dSums[1];
    }
    else
    {
        dSum = dSums[0];
    }
    // calculates winner
    if(dBusted == 2 && pBusted != 2)
    {
        // p win
        winner = 0;
    }
    else if(pBusted == 2 && dBusted != 2)
    {
        // d win
        winner = 1;
    }
    else if(pBusted == 2 && dBusted == 2)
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
void hit(int entity)
{
    if(entity == 0)
    {
        deal(0);
    }
    else
    {
        deal(1);
    }
    
}

// initializes the deck
void initCards(void)
{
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
            deckSuits[i] = 'H';
        }
        else if(suitCounter == 1)
        {
            deckSuits[i] = 'D';
        }
        else if(suitCounter == 2)
        {
            deckSuits[i] = 'C';
        }
        else if(suitCounter == 3)
        {
            deckSuits[i] = 'S';
        }
        else
        {
            deckSuits[i] = 'A';
        }
        deckNums[i] = numCounter;
        numCounter++;
    }
    //reset player and dealer hands
    for(int i = 0; i < 10; i++)
    {
        pNums[i] = 0;
        dNums[i] = 0;
        pSuits[i] = 'A';
        dSuits[i] = 'A';
    }
    // resets player and dealer variables
    dStanding = 0;
    pStanding = 0;
    dBusted = 0;
    pBusted = 0;
    dBlackJack = 0;
    pBlackJack = 0;
    dHandSize = 0;
    pHandSize = 0;
    dCardsHidden = 1;
    pBustedPrinted = 0;
    pBlackJackPrinted = 0;
    dBustedPrinted = 0;
    dBlackJackPrinted = 0;
    first = 1;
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
void printCardSum(int entity, int hidden)
{
    if(entity == 0)
    {
        if(containsAce(0))
        {
            if(cardSum(0) > 21)
            {
                printf("Sum:     BUSTED");
            }
            else if(pBlackJack > 0)
            {
                printf("Sum:  BLACKJACK");
            }
            else if(cardSumAce(0) > 21)
            {
                printf("Sum: %10d", cardSum(0));
            }
            else
            {
                printf("Sum: %3d or %3d", cardSum(0), cardSumAce(0));   
            }
        }
        else
        {
            if(cardSum(0) > 21)
            {
                printf("Sum:     BUSTED");
            }
            else if(pBlackJack == 1)
            {
                printf("Sum:  BLACKJACK");
            }
            else
            {
                printf("Sum: %10d", cardSum(0));   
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
            if(containsAce(1))
            {
                if(cardSum(1) > 21)
                {
                    printf("Sum:     BUSTED");
                }
                else if(dBlackJack > 0)
                {
                    printf("Sum:  BLACKJACK");
                }
                else if(cardSumAce(1) > 21)
                {
                    printf("Sum: %10d", cardSum(1));
                }
                else
                {
                    printf("Sum: %3d or %3d", cardSum(1), cardSumAce(1));   
                }
            }
            else
            {
                if(cardSum(1) > 21)
                {
                    printf("Sum:     BUSTED");
                }
                else if(dBlackJack == 1)
                {
                    printf("Sum:  BLACKJACK");
                }
                else
                {
                    printf("Sum: %10d", cardSum(1));   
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
            printCardName(i - 1, deckNums, deckSuits, 0);
            printf("\n");
        }
        else if(i % 8 == 0)
        {
            printCardName(i - 1, deckNums, deckSuits, 0);
            printf(",\n");
        }
        else
        {
            printCardName(i - 1, deckNums, deckSuits, 0);
            printf(", ");
        }
    }
}

// prints out the hand of an entity with sum
void printHand(int entity)
{
    int endLine = 0;
    if(entity == 0)
    {
        printf("||\tPlayer:\t");
        for(int i = 0; i < 8; i++)
        {
            if(!endLine)
            {
                printCardName(i, pNums, pSuits, 0);
                if(pNums[i + 1] == 0) 
                {
                    endLine = 1;
                }
            }
            else
            {
                printf("\t");
            }
        }
        printf("\t");
        printCardSum(0, 0);
        printf(" ||\n");
    }
    else
    {
        printf("||\tDealer:\t");
        for(int i = 0; i < 8; i++)
        {
            if(!endLine)
            {
                if(i != 0 && dCardsHidden)
                {
                    printCardName(i, dNums, dSuits, 1);
                }
                else
                {
                    printCardName(i, dNums, dSuits, 0);   
                }
                if(dNums[i + 1] == 0) 
                {
                    endLine = 1;
                }
            }
            else
            {
                printf("\t");
            }
        }
        printf("\t");
        if(dCardsHidden)
        {
            printCardSum(1, 1);
        }
        else
        {
            printCardSum(1, 0);
        }
        printf(" ||\n");
    }
}

void printTable(void)
{
    printBoxBar();
    printBoxCenter();
    printBoxCenter();
    printHand(1);
    printBoxCenter();
    printHand(0);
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
        cutCards(rand() % 104);
        swapCards(rand() % 104, rand() % 104);
        riffleShuffleCards();
        shiftDeck(2);
        cutCards(rand() % 104);
    }
}

// stands an entity
void stand(int entity)
{
    if(entity == 0)
    {
        pStanding = 1;
    }
    else
    {
        dStanding = 1;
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
    int tempNum = deckNums[index1];
    char tempSuit = deckSuits[index1];
    deckNums[index1] = deckNums[index2];
    deckSuits[index1] = deckSuits[index2];
    deckNums[index2] = tempNum;
    deckSuits[index2] = tempSuit;
}


#endif