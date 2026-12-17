#include <stdio.h>

void calculatorMode(void) {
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

}

void merchantMode(void) {

    // Merchant's five rounds
    int goldCards[5] = {100, 85, 65, 40, 15};
    int cursedCards[5] = {0, 15, 35, 60, 85};
    double rewards[5] = {10, 30, 80, 250, 1500};

    // Player information
    double currentGold = 50;

    // Magical charm information
    double charmPrice = 15;
    double protection = 80;
    int charmAvailable = 1;

    printf("\n===== THE CURSED MERCHANT =====\n\n");

    // Display all five rounds
    for (int i = 0; i < 5; i++) {

        int totalCards = goldCards[i] + cursedCards[i];

        double winChance = (double)goldCards[i] / totalCards;
        double loseChance = (double)cursedCards[i] / totalCards;

        printf("----- ROUND %d -----\n", i + 1);

        printf("Current gold: %.2f\n", currentGold);
        printf("Reward: %.2f\n", rewards[i]);

        printf("Winning chance: %.2f%%\n", winChance * 100);
        printf("Losing chance: %.2f%%\n", loseChance * 100);

        if (charmAvailable == 1) {
            printf("Charm available!\n");
            printf("Charm price: %.2f\n", charmPrice);
            printf("Protection: %.2f%%\n", protection);
        }

        printf("\n");
    }
}

int main(void) {

    int choice;

    printf("===== THE CURSED MERCHANT =====\n\n");

    printf("1. Calculator Mode\n");
    printf("2. Merchant Mode\n\n");

    printf("Choose a mode: ");

    if (scanf("%d", &choice) != 1) {
        printf("Invalid input!\n");
        return 1;
    }

    if (choice == 1) {
        calculatorMode();
    }
    else if (choice == 2) {
        merchantMode();
    }
    else {
        printf("Invalid choice!\n");
        return 1;
    }

    return 0;
}