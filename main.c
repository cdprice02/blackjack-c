#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "cards.h"

int started = 0;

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
    char startChar, play;
    int result;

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
        while(!pStanding || !dStanding)
        {
            //printDeck();
            printTable();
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
                if((cardSums[1] != 0 && cardSums[1] < 16))
                {
                    printf("dealer hits\n");
                    hit(1);
                }
                else if(cardSums[1] == 0 && cardSums[0] < 16)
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
        printf("Someone wins!\n"); //////////////////// win state ///////////
        stop();
    }
    return 0;
}