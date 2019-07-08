int cardNums[52];
char cardSuits[52];

void initCards(void)
{
    int numCounter = 1;
    for(int i = 0; i < 52; i++)
    {
        if(numCounter <= 13)
        {
            cardNums[i] = numCounter;
        }
        else
        {
            numCounter = 1;
            cardNums[i] = numCounter;
        }
        
    }
}