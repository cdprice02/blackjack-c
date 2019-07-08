#include <stdio.h>
#include <stdlib.h>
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
    initCards();
    printCards();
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