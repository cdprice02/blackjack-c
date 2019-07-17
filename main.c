#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "stats.h"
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
        if(dBlackJack == 0)
        {
            if(cardSums[1] != 0 && cardSums[1] < 17)
            {
                hit(1);
                printHit(1, dNums[dHandSize - 1], dSuits[dHandSize - 1]);
            }
            else if(cardSums[1] != 0 && cardSums[1] >= 17 && cardSums[1] <= 21)
            {
                stand(1);
                printStand(1, cardSums[1]);
            }
            else if(cardSums[0] < 17)
            {
                hit(1);
                printHit(1, dNums[dHandSize - 1], dSuits[dHandSize - 1]);
            }
            else
            {
                stand(1);
                printStand(1, cardSums[0]);
            }
        }
    }
}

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

void playerTurn(void)
{
    if(!pStanding)
    {
        // gets best sum
        int sums[2] = {0};
        int sum;
        if(containsAce(0))
        {
            sums[1] = cardSumAce(0);
        }
        sums[0] = cardSum(0);
        if(sums[0] < sums[1] && sums[1] <= 21)
        {
            sum = sums[1];
        }
        else
        {
            sum = sums[0];
        }
        if(pBlackJack == 0 && sum != 21)
        {
            char garbage;
            play = 'a';
            while(!result)// && (play == 'h' || play == 's'))
            {
                printf("\tHit(h) or Stand(s): ");
                result = scanf("%c%c", &play, &garbage);
            }
            printf("\n\tPlay = %c\n\n", play);
            result = 0;
            if(play == 'h')
            {
                hit(0);
                printHit(0, pNums[pHandSize - 1], pSuits[pHandSize - 1]);
            }
            else if(play == 's')
            {
                stand(0);
                printStand(0, sum);
            }
            else
            {
                stand(0);
                printStandByDefault(sum);
            }
        }
        else if(sum == 21)
        {
            stand(0);
            printStand(0, sum);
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
    char startChar, garbage, again = 'y';
    int first = 1;

    printf("\n\tPress Enter to Start...");
    result = scanf("%c", &startChar);
    printf("\n");

    if(result)
    {
        start();
        result = 0;
    }
    else
    {
        stop();
    }

    while(started && again == 'y')
    {
        if(!first)
        {
            start();
        }
        first = 0;
        checkCards();
        while(!pStanding)
        {
            printTable();
            playerTurn();
            checkCards();
        }
        dCardsHidden = 0;
        if(pBusted == 2)
        {
            stand(1);
            if(containsAce(1))
            {
                printStand(1, cardSumAce(1));
            }
            else
            {
                printStand(1, cardSum(1));
            }
        }
        while(!dStanding)
        {
            printTable();
            while(!result)
            {
                printf("\tPress Enter to See the Dealer's Next Move...");
                result = scanf("%c", &startChar);
            }
            result = 0;
            printf("\n");
            dealerTurn();
            checkCards();
        }
        printf("\tEnd Table State: \n\n");
        printTable();
        int winner = getWinner();
        printWinner(winner);
        addGameWin(winner);
        again = 'e';
        while(again != 'y' && again != 'n' && again != 's')
        {
            printf("\tPlay Again(y/n) or Stats(s): ");
            scanf("%c%c", &again, &garbage);
        }
        printf("\n");
        if(again == 's')
        {
            again = printGameStats();
        }
    }
    return 0;
}