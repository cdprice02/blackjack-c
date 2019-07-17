#ifndef _BANKH_
#define _BANKH_

float pBalance = 10, denominationValue = 0.5;

int canDecreaseBalance(float amount)
{
    if(pBalance - amount > 0 && amount > 0 && specialMod(amount, denominationValue) == 0)
    {
        return 1;
    }
    else
    {
        return 0;
    }
}

void decreaseBalance(float amount)
{
    pBalance -= amount;
}

void increaseBalance(float amount)
{
    pBalance += amount;
}

int specialMod(float value1, float value2)
{
    while(value1 > value2)
    {
        value1 -= value2;
    }
    return value1;
}


#endif