#include <stdlib.h>
#include <time.h>

int pHandSize = 0, dHandSize = 0;
int deckNums[52] = {0}, pNums[10], dNums[10];
char deckSuits[52] = {'a'}, pSuits[10], dSuits[10];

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

void deal(int entity)
{
    
}

void hit(int entity)
{
    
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
        else if(deckNums[i] == 11)
        {
            tempChar = 'J';
        }
        else if(deckNums[i] == 12)
        {
            tempChar = 'Q';
        }
        else if(deckNums[i] == 13)
        {
            tempChar = 'K';
        }
        else
        {
            tempChar = 'E';
            printf("Not a valid card number");
        }
        
        printf("%3c%c", tempChar, deckSuits[i]);
    }
    else
    {
        printf("%3d%c", deckNums[i], deckSuits[i]);
    }
    
}

void printDeck(void)
{
    for(int i = 1; i <= 52; i++)
    {
        if(i == 52)
        {
            printCardName(i - 1);
            printf("\n");
        }
        else if(i % 8 == 0)
        {
            printCardName(i - 1);
            printf(",\n");
        }
        else
        {
            printCardName(i - 1);
            printf(", ");
        }
    }
}

void printTable(void)
{
    printf("||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||\n");
    printf("||\t\t\t\t\t\t\t\t||\n");
    printf("||\t\t\t\t\t\t\t\t||\n");
    printf("||\tDealer:\t");
    for(int i = 0; i < 2; i++) //////////// make function draw cards to function with hand sizes ///////////
    {
        printCardName(4);
        printf("\t");
    }
    printf("Sum: %3d\t\t\t||\n", 21); ///////////////// use getCardSum()
    printf("||\t\t\t\t\t\t\t\t||\n");
    printf("||\tPlayer:\t");
    for(int i = 0; i < 2; i++) //////////// make function draw cards to function with hand sizes ///////////
    {
        printCardName(4);
        printf("\t");
    }
    printf("Sum: %3d\t\t\t||\n", 21); ///////////////// use getCardSum()
    printf("||\t\t\t\t\t\t\t\t||\n");
    printf("||\t\t\t\t\t\t\t\t||\n");
    printf("||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||\n");
}

void riffleShuffleCards(void)
{
    for(int i = 0; i < 52; i+=2)
    {
        swapCards(i, i+1);
    }
}

void shiftDeck(int numOver)
{
    for(int i = 0; i < numOver; i++)
    {
        for(int j = 1; j < 52; j++)
        {
            swapCards(j-1, j);
        }
    }
}

void shuffleCards(int numShuffles)
{
    for(int i = 0; i < numShuffles; i++)
    {
        cutCards(rand() % 104);
        swapCards(rand() % 104, rand() % 104);
        riffleShuffleCards();
        shiftDeck(2);
        cutCards(rand() % 104);
    }
}

void stand(int entity)
{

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

