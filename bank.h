#ifndef _BANKH_
#define _BANKH_

#define TRUE 1;
#define FALSE 0;

const int denominationValue = 1;
int startingBal = 10, pBalance = 10, bet = 0;

// checks if able to decrease balance by an amount
int canDecreaseBalance(int amount)
{
    if(pBalance - amount >= 0 && amount > 0 && amount % denominationValue == 0)
    {
        return TRUE;
    }
    else
    {
        return FALSE;
    }
}

// checks if player can play again with current balance
int checkBalancePlayAgain(void)
{
    if(pBalance >= denominationValue)
    {
        return TRUE;
    }
    else
    {
        return FALSE;
    }
}

void decreaseBalance(int amount)
{
    pBalance -= amount;
}

void increaseBalance(int amount)
{
    pBalance += amount;
}

void printBalance(void)
{
    printf("\tYour current balance: $%d\n", pBalance);
}

// prompts and analyzes bet
void promptBet(void)
{
    int amount = -1;
    float temp = -1;
    char garbage;
    while(!canDecreaseBalance(amount))
    {
        printBalance();
        printf("\tHow much would you like to bet(denominations of $%d): $ ", denominationValue);
        scanf("%f%c", &temp, &garbage);
        amount = (int)temp;
    }
    bet = amount;
    printf("\tYour bet: %d\n\n", bet);
}

// changes balance based on the winner of the round
void updateBalance(int winner)
{
    printf("\t");
    if(winner == 0)
    {
        increaseBalance(bet);
        printf("You won $%4d\n", bet);
        printBalance();
    }
    else if(winner == 1)
    {
        decreaseBalance(bet);
        printf("You lost $%4d\n", bet);
        printBalance();
    }
    else
    {
        printf("You didn't win or lose $%4d\n", bet);
        printBalance();
    }
    printf("\n");
}


#endif