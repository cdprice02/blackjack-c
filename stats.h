#ifndef _STATSH_
#define _STATSH_

#include "artist.h"
#include "bank.h"

int gameWins[1000] = {-1}, numWinsEach[3] = {0}, balanceChanges[1000] = {0};
int currentGame = 1;

void removeGameWin(int index);

// adds a win in numWinsEach and gameWins to a specific winner
void addGameWin(int winner)
{
    if(winner >= 0 && winner < 4)
    {
        numWinsEach[winner]++;
        if(winner == 0)
        {
            balanceChanges[currentGame] = bet;
        }
        else if(winner == 1)
        {
            balanceChanges[currentGame] = -bet;
        }
        else
        {
            balanceChanges[currentGame] = 0;
        }
    }
    else
    {
        printf("Error in computing stats");
    }
    gameWins[currentGame] = winner;
    currentGame++;
}

// clears gameWins
void clearGameWins(void)
{
    for(int i = 0; i < currentGame; i++)
    {
        removeGameWin(i);
    }
}

// prints the stats with necessary parameters
void printGameStats(void)
{
    printStats(gameWins, numWinsEach, balanceChanges, currentGame, startingBal, pBalance);
}

// removes a game win at index
void removeGameWin(int index)
{
    gameWins[index] = -1;
    balanceChanges[index] = 0;
}


#endif