#include <stdlib.h>

int cardNums[52] = {0};
char cardSuits[52] = {'a'};

void initCards(void)
{
    int numCounter = 1, suitCounter = 0;
    for(int i = 0; i < 52; i++)
    {
        if(numCounter > 13)
        {
            numCounter = 1;
            suitCounter++;
        }
        if(suitCounter == 0)
        {
            cardSuits[i] = 'H';
        }
        else if(suitCounter == 1)
        {
            cardSuits[i] = 'D';
        }
        else if(suitCounter == 2)
        {
            cardSuits[i] = 'C';
        }
        else
        {
            cardSuits[i] = 'S';
        }
        cardNums[i] = numCounter;
        numCounter++;
    }
}

void printCards(void)
{
    for(int i = 0; i < 52; i++)
    {
        if(i != 51)
        {
            printf("%d%c, ", cardNums[i], cardSuits[i]);
        }
        else
        {
            printf("%d%c\n", cardNums[i], cardSuits[i]);
        }
        
    }
}