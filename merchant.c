#include <stdio.h>

int main() {
    //Merchant's deck
    int goldCards = 7;
    int cursedCards = 3;

    //Player's gold and merchant's offer
    double currentGold = 50;
    double reward = 20;

    //Magical Charm
    double protection = 40;
    double charmPrice = 5;

    //Calculate probabilities
    int totalCards = goldCards + cursedCards;

    double winChance = (double)goldCards / totalCards;
    double loseChance = (double)cursedCards / totalCards;

    //Option 1: Walk away with gold
    double walkAway = currentGold;

    //Option 2: Draw card without protection
    double normalDraw = winChance * (currentGold + reward);

    //Option 3: Draw card and purchase magical charm
    double remainingGold = currentGold - charmPrice;

    double protectedGold = remainingGold * (protection / 100);

    double charmDraw  = winChance * (remainingGold + reward)
                        + loseChance * protectedGold;

    //Displaying Results
    printf("===== THE CURSED MERCHANT =====\n\n");

    printf("Winning chance: %.2f%%\n", winChance * 100);
    printf("Losing chance: %.2f%%\n\n", loseChance * 100);

    printf("Expected gold:\n");
    printf("Walk away: %.2f\n", walkAway);
    printf("Draw normally: %.2f\n", normalDraw);
    printf("Buy charm and draw: %.2f\n\n", charmDraw);

    // Determine the best decision
    if (walkAway >= normalDraw && walkAway >= charmDraw) {
        printf("Recommendation: Walk away!\n");
    }
    else if (normalDraw >= charmDraw) {
        printf("Recommendation: Draw without protection!\n");
    }
    else{
        printf("Recommendation: Buy the charm and draw!\n");
    }

    return 0;
}