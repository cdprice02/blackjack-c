#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "cards.h"

int started = 0, result = 0;
char play = 'a';

void dealerTurn(void)
{
    if(!dStanding)
    {
        // gets dealer sums
        int cardSums[2] = {0};
        if(containsAce(1))
        {
            cardSums[0] = cardSum(1);
            cardSums[1] = cardSumAce(1);
        }
        else
        {
            cardSums[0] = cardSum(1);
        }
        // determines dealer play
        if((cardSums[1] != 0 && cardSums[1] < 17))
        {
            printf("dealer hits\n");
            hit(1);
        }
        else if(cardSums[1] == 0 && cardSums[0] < 17)
        {
            printf("dealer hits\n");
            hit(1);
        }
        else
        {
            printf("dealer stands\n");
            stand(1);
        }
    }
}

int getWinner(void)
{
    int winner = -1, pSum = 0, dSum = 0, pBust = 0, dBust = 0;
    // gets player sums
    int pSums[2] = {0};
    if(containsAce(1))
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

void playerTurn(void)
{
    if(!pStanding)
    {
        char garbage;
        while(!result)
        {
            printf("Hit(h) or Stand(s): ");
            result = scanf("%c%c", &play, &garbage);
        }
        result = 0;
        if(play == 'h')
        {
            printf("player hits\n");
            hit(0);
        }
        else
        {
            printf("player stands\n");
            stand(0);
        }
    }
}

void start(void)
{
    started = 1;
    initCards();
    shuffleCards(10000);
    deal(0);
    deal(1);
    deal(0);
    deal(1);
}

void stop(void)
{
    started = 0;
}

int main(void)
{
    char startChar;

    printf("Press Enter to Start...");
    result = scanf("%c", &startChar);

    if(result)
    {
        start();
        result = 0;
    }
    else
    {
        stop();
    }

    while(started)
    {
        while(!pStanding)
        {
            printTable();
            playerTurn();
            checkCards();
        }
        dCardsHidden = 0;
        while(!pBusted && !dStanding)
        {
            printTable();
            printf("Press Enter to See the Dealer's Next Move...");
            scanf("%c", &startChar);
            dealerTurn();
            checkCards();
        }
        printf("End Table State: \n");
        printTable();
        int win = getWinner();
        if(win == 0)
        {
            printf("Player Wins\n");
        }
        else if(win == 1)
        {
            printf("Dealer Wins\n");
        }
        else if(win == 2)
        {
            printf("Push\n");
        }
        else
        {
            printf("Error in computing winner");
        }
        
        stop();
    }
    return 0;
}