#include <stdlib.h>
#include <time.h>

int deckNums[52] = {0};
char deckSuits[52] = {'a'};

void swapCards(int index1, int index2);

void cutCards(int topOfBotCutIndex)
{
    topOfBotCutIndex %= 52;
    int tempDeckNums[52] = {0};
    char tempDeckSuits[52] = {'a'};

    int counter = 0;
    for(int i = topOfBotCutIndex; i < 52; i++, counter++)
    {
        tempDeckNums[i] = deckNums[counter];
        tempDeckSuits[i] = deckSuits[counter];
    }
    for(int i = 0; i < topOfBotCutIndex; i++, counter++)
    {
        tempDeckNums[i] = deckNums[counter];
        tempDeckSuits[i] = deckSuits[counter];
    }
    for(int i = 0; i < 52; i++)
    {
        deckNums[i] = tempDeckNums[i];
        deckSuits[i] = tempDeckSuits[i];
    }
}

void initCards(void)
{
    srand(time(0));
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
            deckSuits[i] = 'H';
        }
        else if(suitCounter == 1)
        {
            deckSuits[i] = 'D';
        }
        else if(suitCounter == 2)
        {
            deckSuits[i] = 'C';
        }
        else
        {
            deckSuits[i] = 'S';
        }
        deckNums[i] = numCounter;
        numCounter++;
    }
}

void printCardName(int i)
{
    char tempChar;
    if(deckNums[i] == 1 || deckNums[i] >= 11)
    {
        if(deckNums[i] == 1)
        {
            tempChar = 'A';
        }
        printf("%3c%c", tempChar, deckSuits[i]);
    }
}

void printDeck(void)
{
    for(int i = 1; i <= 52; i++)
    {
        if(i == 52)
        {
            printCardName(i - 1);
            printf("\n", deckNums[i - 1], deckSuits[i - 1]);
        }
        else if(i % 8 == 0)
        {
            printCardName(i - 1);
            printf(",\n", deckNums[i - 1], deckSuits[i - 1]);
        }
        else
        {
            printCardName(i - 1);
            printf(", ", deckNums[i - 1], deckSuits[i - 1]);
        }
    }
}

void printTable(void)
{
    printf("||||||||||||||||||||||||||||||||||||||||||||||||||||\n");
    printf("||\tDealer:\t");
    for(int i = 0; i < 2; i++) //////////// make function draw cards to function with hand sizes ///////////
    {
        printCard();
        printf("\t");
    }
    printf("||\n");
    printf("||");
}

void shuffleCards(int numShuffles)
{
    for(int i = 0; i < numShuffles; i++)
    {
        cutCards(rand() % 104);
        swapCards(rand() % 104, rand() % 104);
    }
}

void swapCards(int index1, int index2)
{
    if(index2 > index1)
    {
        int temp = index1;
        index1 = index2;
        index2 = temp;
    }
    index1 %= 52;
    index2 %= 52;
    int tempNum = deckNums[index1];
    char tempSuit = deckSuits[index1];
    deckNums[index1] = deckNums[index2];
    deckSuits[index1] = deckSuits[index2];
    deckNums[index2] = tempNum;
    deckSuits[index2] = tempSuit;
}

