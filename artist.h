#ifndef _ARTISTH_
#define _ARTISTH_

#include <stdlib.h>

void printBeginning(int numTabs);
void printBoxBar(void);
void printBoxCenter(void);
void printEnd(int numTabs);

void printBeginning(int numTabs)
{
    printBoxBar();
    printBoxCenter();
    printf("||");
    for(int i = 0; i < numTabs; i++)
    {
        printf("\t");
    }
}

void printBlackJack(int entity)
{
    printBeginning(1);
    if(entity == 0)
    {
        printf("Player BlackJack");
    }
    else
    {
        printf("Dealer BlackJack");
    }
    printEnd(9);
}

void printBoxBar(void)
{
    printf("||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||\n");
}

void printBoxCenter(void)
{
    printf("||\t\t\t\t\t\t\t\t\t\t\t\t||\n");
}

void printBusted(int entity)
{
    printBeginning(1);
    if(entity == 0)
    {
        printf("Player Busted");
    }
    else
    {
        printf("Dealer Busted");
    }
    printEnd(10);
}

void printCard(int cardNum, char cardSuit)
{
    char tempChar;
    if(cardNum == 1 || cardNum >= 11)
    {
        if(cardNum == 1)
        {
            tempChar = 'A';
        }
        else if(cardNum == 11)
        {
            tempChar = 'J';
        }
        else if(cardNum == 12)
        {
            tempChar = 'Q';
        }
        else if(cardNum == 13)
        {
            tempChar = 'K';
        }
        else
        {
            tempChar = 'E';
            printf("Not a valid card number");
        }
        
        printf("%5c", tempChar);
    }
    else
    {
        printf("%5d", cardNum);
    }
    if(cardSuit == 'H')
    {
        printf(" ♥");
    }
    else if(cardSuit == 'D')
    {
        printf(" ♦");
    }
    else if(cardSuit == 'S')
    {
        printf(" ♠");
    }
    else if(cardSuit == 'C')
    {
        printf(" ♣");
    }
    else
    {
        printf(" E");
    }
}

void printEnd(int numTabs)
{
    for(int i = 0; i < numTabs; i++)
    {
        printf("\t");
    }
    printf("||\n");
    printBoxCenter();
    printBoxBar();
    printf("\n");
}

void printHit(int entity, int cardNum, char cardSuit)
{
    printBeginning(1);
    if(entity == 0)
    {
        printf("Player Hits and gets a ");
        printCard(cardNum, cardSuit);
    }
    else
    {
        printf("Dealer Hits and gets a ");
        printCard(cardNum, cardSuit);
    }
    printEnd(8);
}

void printStand(int entity, int sum)
{
    printBeginning(1);
    if(entity == 0)
    {
        printf("Player Stands at %d", sum);
    }
    else
    {
        printf("Dealer Stands at %d", sum);
    }
    printEnd(9);
}

void printStandByDefault(int sum)
{
    printBeginning(1);
    printf("Invalid Play, Player Stands by Default at %d", sum);
    printEnd(6);
}

char printStats(int gameWins[], float balanceChanges[], int currentGame)
{
    printBoxBar();
    printBoxCenter();
    for(int i = 0; i < currentGame; i++)
    {
        printf("||\tGame %d: ", currentGame);
        if(gameWins[currentGame] == 0)
        {
            printf("Player Won");
        }
        else if(gameWins[currentGame] == 1)
        {
            printf("Dealer Won");
        }
        else if(gameWins[currentGame] == 2)
        {
            printf("Push");
        }
        else
        {
            printf("Error");
        }
        printf("\t\t\t\t\t\t||");
    }
    printBoxCenter();
    printBoxBar();
    printf("\n\tPlay Again(y/n): ");
    char play, garbage;
    scanf("%c%c", &play, &garbage);
    printf("\n");
    return play;
}

void printWinner(int win)
{
    printBeginning(1);
    if(win == 0)
    {
        printf("Player Wins");
        printEnd(11);
    }
    else if(win == 1)
    {
        printf("Dealer Wins");
        printEnd(11);
    }
    else if(win == 2)
    {
        printf("Push");
        printEnd(12);
    }
    else
    {
        printf("Error in computing winner");
        printEnd(10);
    }
}



#endif