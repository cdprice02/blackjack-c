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

void printBlackJack(char entity[])
{
    printBeginning(1);
    if(entity == "player")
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

void printBusted(char entity[])
{
    printBeginning(1);
    if(entity == "player")
    {
        printf("Player Busted");
    }
    else
    {
        printf("Dealer Busted");
    }
    printEnd(10);
}

// prints a card with valid formatting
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

void printHit(char entity[], int cardNum, char cardSuit)
{
    printBeginning(1);
    if(entity == "player")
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

void printStand(char entity[], int sum)
{
    printBeginning(1);
    if(entity == "player")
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

// prints out the stats page
void printStats(int gameWins[], int numWinsEach[3], int balanceChanges[], int currentGame, int startingBal, int currentBal)
{
    printBoxBar();
    printBoxCenter();
    printf("||\tGame Statistics:\t\t\t\t\t\t\t\t\t||\n");
    printBoxCenter();
    // prints every games result
    for(int i = 1; i < currentGame; i++)
    {
        printf("||\t   Game %d: ", i);
        if(gameWins[i] == 0)
        {
            printf("\tPlayer Won\t\t\t\t\t\tNet: +$%4d\t||\n", abs(balanceChanges[i]));
        }
        else if(gameWins[i] == 1)
        {
            printf("\tDealer Won\t\t\t\t\t\tNet: -$%4d\t||\n", abs(balanceChanges[i]));
        }
        else if(gameWins[i] == 2)
        {
            printf("\tPush\t\t\t\t\t\t\tNet: +$%4d\t||\n", abs(balanceChanges[i]));
        }
        else
        {
            printf("\tError\t\t\t\t\t\t\t\t\t||\n");
        }
    }
    printBoxCenter();
    printf("||\t   Totals: Player = %d, Dealer = %d, Push = %d\t\t\t\t", numWinsEach[0], numWinsEach[1], numWinsEach[2]);
    if(currentBal - startingBal > 0)
    {
        printf("Net: +$%4d\t||\n", abs(currentBal - startingBal));
    }
    else if(currentBal - startingBal < 0)
    {
        printf("Net: -$%4d\t||\n", abs(currentBal - startingBal));
    }
    else
    {
        printf("Net: +$   0\t||\n");
    }
    printBoxCenter();
    printf("||\t   Starting Balance: $%4d\t\tCurrent Balance: $%4d\t\t\t\t||\n", startingBal, currentBal);
    printBoxCenter();
    printBoxBar();
}

void printWinner(int win)
{
    printBeginning(1);
    if(win == 0)
    {
        printf("Player Wins");
        printEnd(10);
    }
    else if(win == 1)
    {
        printf("Dealer Wins");
        printEnd(10);
    }
    else if(win == 2)
    {
        printf("Push");
        printEnd(11);
    }
    else
    {
        printf("Error in computing winner");
        printEnd(10);
    }
}



#endif