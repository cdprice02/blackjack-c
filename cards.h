#include <stdlib.h>
#include <time.h>

int cardNums[52] = {0};
char cardSuits[52] = {'a'};

void swapCards(int index1, int index2);

void cutCards(int topOfBotCutIndex)
{
    topOfBotCutIndex %= 52;
    int tempCardNums[52] = {0};
    char tempCardSuits[52] = {'a'};

    int counter = 0;
    for(int i = topOfBotCutIndex; i < 52; i++, counter++)
    {
        tempCardNums[i] = cardNums[counter];
        tempCardSuits[i] = cardSuits[counter];
    }
    for(int i = 0; i < topOfBotCutIndex; i++, counter++)
    {
        tempCardNums[i] = cardNums[counter];
        tempCardSuits[i] = cardSuits[counter];
    }
    for(int i = 0; i < 52; i++)
    {
        cardNums[i] = tempCardNums[i];
        cardSuits[i] = tempCardSuits[i];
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

void printCardName(int i)
{
    char tempChar;
    if(cardNums[i] == 1 || cardNums[i] >= 11)
    {
        if(cardNums[i] == 1)
        {
            tempChar = 'A';
        }
        printf("%3c%c", tempChar, cardSuits[i]);
    }
}

void printCards(void)
{
    for(int i = 1; i <= 52; i++)
    {
        if(i == 52)
        {
            printCardName(i - 1);
            printf("\n", cardNums[i - 1], cardSuits[i - 1]);
        }
        else if(i % 8 == 0)
        {
            printCardName(i - 1);
            printf(",\n", cardNums[i - 1], cardSuits[i - 1]);
        }
        else
        {
            printCardName(i - 1);
            printf(", ", cardNums[i - 1], cardSuits[i - 1]);
        }
    }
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
    int tempNum = cardNums[index1];
    char tempSuit = cardSuits[index1];
    cardNums[index1] = cardNums[index2];
    cardSuits[index1] = cardSuits[index2];
    cardNums[index2] = tempNum;
    cardSuits[index2] = tempSuit;
}

