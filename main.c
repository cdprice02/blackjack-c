#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "bank.h"
#include "cards.h"
#include "stats.h"

#define TRUE 1;
#define FALSE 0;

int started = FALSE;
int result = 0;
char play = 'a';

// checks if the game is able to be played again
int checkPlayAgain(void)
{
    if(checkBalancePlayAgain())
    {
        return TRUE;
    }
    else
    {
        printf("\tYou are unable to play again, your balance is not full enough\n\n");
        return FALSE;
    }
}

// initiates dealer's actions
void dealerTurn(void)
{
    if(!dealer.standing)
    {
        // gets dealer sums
        int cardSums[2] = {0};
        if(containsAce("dealer"))
        {
            cardSums[0] = cardSum("dealer");
            cardSums[1] = cardSumAce("dealer");
        }
        else
        {
            cardSums[0] = cardSum("dealer");
        }
        // determines dealer play
        if(!dealer.blackJack)
        {
            // if cardSums[1] exists and is less than 17, hit
            if(cardSums[1] != 0 && cardSums[1] < 17)
            {
                hit("dealer");
                printHit("dealer", dealer.nums[dealer.handSize - 1], dealer.suits[dealer.handSize - 1]);
            }
            // if cardSums[1] exists and is between 17 and 21, stand
            else if(cardSums[1] != 0 && cardSums[1] >= 17 && cardSums[1] <= 21)
            {
                stand("dealer");
                printStand("dealer", cardSums[1]);
            }
            // if cardSums[0] less than 17, hit
            else if(cardSums[0] < 17)
            {
                hit("dealer");
                printHit("dealer", dealer.nums[dealer.handSize - 1], dealer.suits[dealer.handSize - 1]);
            }
            // else stand
            else
            {
                stand("dealer");
                printStand("dealer", cardSums[0]);
            }
        }
    }
}

// initiates the player's actions
void playerTurn(void)
{
    if(!player.standing)
    {
        // gets best sum
        int sums[2] = {0};
        int sum = 0;
        if(containsAce("player"))
        {
            sums[1] = cardSumAce("player");
        }
        sums[0] = cardSum("player");
        if(sums[0] < sums[1] && sums[1] <= 21)
        {
            sum = sums[1];
        }
        else
        {
            sum = sums[0];
        }
        // allows play if player not at 21
        if(!player.blackJack && sum != 21)
        {
            char garbage;
            play = 'a';
            while(!result)// && (play == 'h' || play == 's'))
            {
                printf("\tHit(h) or Stand(s): ");
                result = scanf("%c%c", &play, &garbage);
            }
            printf("\n\tPlay = %c\n\n", play);
            result = 0;
            if(play == 'h')
            {
                hit("player");
                printHit("player", player.nums[player.handSize - 1], player.suits[player.handSize - 1]);
            }
            else if(play == 's')
            {
                stand("player");
                printStand("player", sum);
            }
            // stand by default if entered action invalid
            else
            {
                stand("player");
                printStandByDefault(sum);
            }
        }
        // auto stands if player's sum is 21
        else if(sum == 21)
        {
            stand("player");
            printStand("player", sum);
        }
    }
}

// initializes the game
void start(void)
{
    started = TRUE;
    initCards();
    shuffleCards(10000);
    deal("player");
    deal("dealer");
    deal("player");
    deal("dealer");
}

// stops the game loop
void stop(void)
{
    started = FALSE;
}

int main(void)
{
    char startChar, garbage, again = 'y';
    int first = TRUE;

    // starts game on Enter
    printf("\n\tPress Enter to Start...");
    result = scanf("%c", &startChar);
    printf("\n");

    if(result)
    {
        start();
        result = 0;
    }
    else
    {
        stop();
    }

    // game loop
    while(started && (again == 'y' || again == 'Y'))
    {
        // ensures shuffle after the first game
        if(!first)
        {
            start();
        }
        first = FALSE;

        // betting system to be implemented here
        promptBet();
        
        
        checkCards();
        // player loop
        while(!player.standing)
        {
            printTable();
            playerTurn();
            checkCards();
        }
        dealer.cardsHidden = FALSE;
        // dealer stand if player busted
        if(player.busted == 2)
        {
            stand("dealer");
            if(containsAce("dealer"))
            {
                printStand("dealer", cardSumAce("dealer"));
            }
            else
            {
                printStand("dealer", cardSum("dealer"));
            }
        }
        // dealer loop
        while(!dealer.standing)
        {
            printTable();
            // waits until player desires to see next dealer move
            while(!result)
            {
                printf("\tPress Enter to See the Dealer's Next Move...");
                result = scanf("%c", &startChar);
            }
            result = 0;
            printf("\n");
            dealerTurn();
            checkCards();
        }
        // prints the end state and gets winner
        printf("\tEnd Table State: \n\n");
        printTable();
        int winner = getWinner();
        printWinner(winner);
        addGameWin(winner);
        updateBalance(winner);
        if(!checkPlayAgain())
        {
            again = 'n';
        }
        else
        {
            again = 'e';
        }

        // finds if player wants to play again or see the game stats
        while(again != 'y' && again != 'n' && again != 's' && again != 'Y' && again != 'N' && again != 'S')
        {
            printf("\tPlay Again(y/n) or Stats(s): ");
            scanf("%c%c", &again, &garbage);
        }
        printf("\n");
        if(again == 's' || again == 'S')
        {
            printGameStats();
            again = 'a';
            while(again != 'y' && again != 'n' && again != 'Y' && again != 'N')
            {
                printf("\n\tPlay Again(y/n): ");
                scanf("%c%c", &again, &garbage);
            }
            printf("\n");
        }
    }
    printGameStats();
    printf("\n");
    return 0;
}