#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void calculatorMode(void) {

    // Merchant's deck
    int goldCards = 7;
    int cursedCards = 3;

    // Player's gold and merchant's offer
    double currentGold = 50;
    double reward = 20;

    // Magical charm
    double protection = 40;
    double charmPrice = 5;

    // Calculate probabilities
    int totalCards = goldCards + cursedCards;

    double winChance = (double)goldCards / totalCards;
    double loseChance = (double)cursedCards / totalCards;

    // Option 1: Walk away with gold
    double walkAway = currentGold;

    // Option 2: Draw card without protection
    double normalDraw = winChance * (currentGold + reward);

    // Option 3: Purchase a magical charm and draw
    double remainingGold = currentGold - charmPrice;

    double protectedGold = remainingGold * (protection / 100);

    double charmDraw = winChance * (remainingGold + reward)
                     + loseChance * protectedGold;

    // Display results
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
    else {
        printf("Recommendation: Buy the charm and draw!\n");
    }
}

void merchantMode(void) {

    // Merchant's five rounds
    int goldCards[5] = {100, 85, 65, 40, 15};
    int cursedCards[5] = {0, 15, 35, 60, 85};
    double rewards[5] = {10, 30, 80, 250, 1500};

    // Merchant dialogue for each round
    const char *dialogues[5] = {
        "The first one's a gift. Go on, take it. It's a sign of our friendship.",
        "Told you, didn't I? Shall we continue? Who knows, you might get lucky again.",
        "You're getting comfortable. I like that. Don't give up now!",
        "Are you sure? You're more likely to lose than win now. Quite the gambler you are!",
        "Fifteen hundred gold on the line. The stakes are high, but so are the rewards."
    };

    // Player information
    double currentGold = 50;

    // Magical charm information
    double charmPrice = 15;
    double protection = 80;
    int charmAvailable = 1;

    printf("\n===== THE CURSED MERCHANT =====\n\n");

    // Progress through all five rounds
    for (int i = 0; i < 5; i++) {

        // Calculate probabilities
        int totalCards = goldCards[i] + cursedCards[i];

        double winChance = (double)goldCards[i] / totalCards;
        double loseChance = (double)cursedCards[i] / totalCards;

        // Calculate expected gold for this round
        double normalDraw = winChance * (currentGold + rewards[i]);

        double remainingGold = currentGold - charmPrice;

        double protectedGold = remainingGold * (protection / 100);

        double charmDraw = winChance * (remainingGold + rewards[i])
                         + loseChance * protectedGold;

        // Display round information
        printf("----- ROUND %d -----\n", i + 1);
        printf("Merchant: \"%s\"\n\n", dialogues[i]);

        printf("Current gold: %.2f\n", currentGold);
        printf("Reward: %.2f\n", rewards[i]);

        printf("Winning chance: %.2f%%\n", winChance * 100);
        printf("Losing chance: %.2f%%\n", loseChance * 100);

        // Display expected outcomes
        printf("\nExpected Gold:\n");
        printf("Walk away: %.2f\n", currentGold);
        printf("Draw normally: %.2f\n", normalDraw);

        if (charmAvailable == 1 && currentGold >= charmPrice) {

            printf("Draw with charm: %.2f\n", charmDraw);

            printf("\nCharm price: %.2f\n", charmPrice);
            printf("Protection: %.2f%%\n", protection);
        }
        else {
            printf("Charm unavailable.\n");
        }

        // Recommend the best immediate decision
        if (charmAvailable == 1 && currentGold >= charmPrice
            && charmDraw > normalDraw && charmDraw > currentGold) {

            printf("\nAdvice: Use your magical charm!\n");
        }
        else if (normalDraw > currentGold) {

            printf("\nAdvice: Draw normally!\n");
        }
        else {

            printf("\nAdvice: Walk away!\n");
        }

        // Ask the player to make a decision
        int decision;

        while (1) {

            printf("\n1. Draw a card\n");

            if (charmAvailable == 1 && currentGold >= charmPrice) {
                printf("2. Buy charm and draw\n");
            }

            printf("3. Walk away\n");

            printf("\nYour decision: ");

            // Check for invalid input
            if (scanf("%d", &decision) != 1) {
                printf("Invalid input!\n");
                return;
            }

            // Accept normal draw or walking away
            if (decision == 1 || decision == 3) {
                break;
            }

            // Only allow an available and affordable charm
            if (decision == 2 && charmAvailable == 1
                && currentGold >= charmPrice) {
                break;
            }

            printf("Invalid choice. Try again.\n");
        }

        // Player chooses to leave
        if (decision == 3) {

            printf("\nMerchant: \"Leaving already? Didn't take you for a coward.\"\n");
            printf("You escaped with %.2f gold!\n", currentGold);

            return;
        }

        // Track whether this round is protected
        int charmActive = 0;

        // Purchase and activate the magical charm
        if (decision == 2) {

            currentGold -= charmPrice;

            charmAvailable = 0;
            charmActive = 1;

            printf("\nYou purchased the magical charm!\n");
            printf("Remaining gold: %.2f\n", currentGold);
        }

        // Draw a random card
        int draw = rand() % totalCards;

        if (draw < goldCards[i]) {

            // Golden card
            currentGold += rewards[i];

            printf("\nYou drew a GOLDEN CARD!\n");
            printf("You won %.2f gold!\n", rewards[i]);
            printf("Total gold: %.2f\n", currentGold);
        }
        else {

            // Cursed card
            printf("\nYou drew a CURSED CARD!\n");

            if (charmActive == 1) {

                currentGold = currentGold * (protection / 100);

                printf("Your magical charm protected you!\n");
            }
            else {

                currentGold = 0;

                printf("You lost everything!\n");
            }

            printf("Merchant: \"A pleasure doing business with you.\"\n");

            printf("Final gold: %.2f\n", currentGold);

            return;
        }

        printf("\n");

    } // End of the five-round loop

    // Victory after completing all five rounds
    printf("\n===== VICTORY =====\n");

    printf("Merchant: \"Impossible... Nobody wins five times!\"\n");

    printf("You escaped with %.2f gold!\n", currentGold);
}

int main(void) {

    // Initialize random number generation
    srand((unsigned int)time(NULL));

    int choice;

    // Main menu
    printf("===== THE CURSED MERCHANT =====\n\n");

    printf("1. Calculator Mode\n");
    printf("2. Merchant Mode\n\n");

    printf("Choose a mode: ");

    // Validate menu input
    if (scanf("%d", &choice) != 1) {
        printf("Invalid input!\n");
        return 1;
    }

    // Launch selected mode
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