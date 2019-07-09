#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "cards.h"

int started = 0;

void start(void)
{
    started = 1;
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
        ///////////////////////////// start(); ///////////////////////

        initCards();
        printf("Full Deck: \n");
        printDeck();
        shuffleCards(10000);
        printf("\nFull Deck After Shuffle: \n");
        printDeck();
        printf("\n");
        printTable();
    }
    else
    {
        stop();
    }
    
/*
    start();

    while(started)
    {


        if(end condition)
        {
            stop();
        }
}*/

    return 0;
}