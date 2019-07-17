#ifndef _STATSH_
#define _STATSH_

#include "artist.h"

int gameWins[1000] = {-1}, numWinsEach[3] = {0};
float balanceChanges[1000] = {0};
int currentGame = 1;

void removeGameWin(int index);

void addGameWin(int winner)
{
    if(winner >= 0 && winner < 4)
    {
        numWinsEach[winner]++;
    }
    else
    {
        printf("Error in computing stats");
    }
    gameWins[currentGame] = winner;
    currentGame++;
}

void clearGameWins(void)
{
    for(int i = 0; i < currentGame; i++)
    {
        removeGameWin(i);
    }
}

char printGameStats(void)
{
    return printStats(gameWins, numWinsEach, balanceChanges, currentGame);
}

void removeGameWin(int index)
{
    gameWins[index] = -1;
}


#endif