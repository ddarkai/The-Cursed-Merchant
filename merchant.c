#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Read a whole number from a command argument or the keyboard
int readNumber(const char *text, const char *prompt) {

    char line[64];

    // Ask the user for input if no argument was provided
    if (text == NULL) {

        printf("%s", prompt);
        fflush(stdout);

        if (!fgets(line, sizeof line, stdin)) {
            return -1;
        }

        // Reject inputs that are too long
        if (!strchr(line, '\n') && !feof(stdin)) {
            return -1;
        }

        // Remove the newline from keyboard input
        line[strcspn(line, "\r\n")] = '\0';

        text = line;
    }

    // Only accept digits
    if (*text == '\0' ||
        strspn(text, "0123456789") != strlen(text)) {

        return -1;
    }

    // Convert text into a whole number
    long value = strtol(text, NULL, 10);

    // Prevent excessively large inputs
    if (value > 1000000) {
        return -1;
    }

    return (int)value;
}

// Calculate probabilities and compare the available decisions
void showAdvice(int goldCards, int cursedCards,
                double gold, double reward,
                int protection, double price,
                int available) {

    // Calculate winning and losing probabilities
    double win = (double)goldCards / (goldCards + cursedCards);

    double lose = (double)cursedCards / (goldCards + cursedCards);

    // Expected gold without protection
    double normal = win * (gold + reward);

    // Check whether the player can purchase a charm
    int canBuy = available && gold >= price;

    double charm = 0;

    // Display probabilities
    printf("Winning chance: %.2f%%\n", win * 100);
    printf("Losing chance: %.2f%%\n", lose * 100);

    // Display expected outcomes
    printf("\nExpected gold:\n");
    printf("Walk away: %.2f\n", gold);
    printf("Draw normally: %.2f\n", normal);

    // Calculate protected draw if the charm is available
    if (canBuy) {

        double remaining = gold - price;

        double saved = remaining * protection / 100.0;

        charm = win * (remaining + reward) + lose * saved;

        printf("Draw with charm: %.2f\n", charm);

        printf("Charm price: %.2f | Protection: %d%%\n",
               price, protection);
    }
    else {

        printf("Charm unavailable.\n");
    }

    // Recommend the best immediate decision
    if (canBuy && charm > normal && charm > gold) {

        puts("Advice: Use your magical charm!");
    }
    else if (normal > gold) {

        puts("Advice: Draw normally!");
    }
    else {

        puts("Advice: Walk away!");
    }
}

// Calculator mode supports keyboard input and command-line arguments
int calculatorMode(char **args) {

    // Questions displayed to the user
    const char *prompts[6] = {
        "Gold cards: ",
        "Cursed cards: ",
        "Current gold: ",
        "Reward: ",
        "Protection (0-100): ",
        "Charm price: "
    };

    // Store the six input values
    int values[6];

    for (int i = 0; i < 6; i++) {

        // Use an argument if provided, otherwise request input
        const char *text = args ? args[i] : NULL;

        values[i] = readNumber(text, prompts[i]);

        // Validate numbers and protection percentage
        if (values[i] < 0 || (i == 4 && values[i] > 100)) {

            fprintf(stderr,
                    "Invalid %suse 0 to %d, whole numbers only.\n",
                    prompts[i], i == 4 ? 100 : 1000000);

            return 1;
        }
    }

    // Prevent division by zero
    if (values[0] + values[1] == 0) {

        fprintf(stderr, "The deck needs at least one card.\n");

        return 1;
    }

    // Perform the calculation
    showAdvice(values[0], values[1],
               values[2], values[3],
               values[4], values[5], 1);

    return 0;
}

// Interactive five-round merchant mode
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
    double gold = 50;

    // Magical charm information
    double price = 15;
    int protection = 80;
    int available = 1;

    // Progress through all five rounds
    for (int i = 0; i < 5; i++) {

        // Display round information
        printf("\n----- ROUND %d -----\n", i + 1);

        printf("Merchant: \"%s\"\n\n", dialogues[i]);

        printf("Current gold: %.2f | Reward: %.2f\n",
               gold, rewards[i]);

        // Calculate expected gold using our shared function
        showAdvice(goldCards[i], cursedCards[i],
                   gold, rewards[i],
                   protection, price, available);

        // Check whether a charm can be purchased
        int canBuy = available && gold >= price;

        int decision;

        // Ask the player for a valid decision
        while (1) {

            puts("\n1. Draw a card");

            if (canBuy) {
                puts("2. Buy charm and draw");
            }

            puts("3. Walk away");

            decision = readNumber(NULL, "Your decision: ");

            if (feof(stdin) || ferror(stdin)) {
                return;
            }

            if (decision == 1 || decision == 3 ||
                (decision == 2 && canBuy)) {

                break;
            }

            puts("Invalid choice. Try again.");
        }

        // Player chooses to leave
        if (decision == 3) {

            puts("Merchant: \"Leaving already? Didn't take you for a coward.\"");

            printf("You escaped with %.2f gold!\n", gold);

            return;
        }

        // Protection only lasts for the current draw
        int active = (decision == 2);

        // Purchase and activate the magical charm
        if (active) {

            gold -= price;

            available = 0;

            printf("Charm purchased. Remaining gold: %.2f\n", gold);
        }

        // Draw a random card
        int draw = rand() % (goldCards[i] + cursedCards[i]);

        if (draw < goldCards[i]) {

            // Golden card
            gold += rewards[i];

            puts("You drew a GOLDEN CARD!");

            printf("You won %.2f gold! Total gold: %.2f\n",
                   rewards[i], gold);
        }
        else {

            // Cursed card
            puts("You drew a CURSED CARD!");

            if (active) {

                gold = gold * protection / 100.0;

                puts("Your magical charm protected you!");
            }
            else {

                gold = 0;

                puts("You lost everything!");
            }

            puts("Merchant: \"A pleasure doing business with you.\"");

            printf("Final gold: %.2f\n", gold);

            return;
        }
    }

    // Victory after completing all five rounds
    puts("\n===== VICTORY =====");

    puts("Merchant: \"Impossible... Nobody wins five times!\"");

    printf("You escaped with %.2f gold!\n", gold);
}

// Main program
int main(int argc, char *argv[]) {

    // Six arguments were supplied
    if (argc == 7) {

        return calculatorMode(argv + 1);
    }

    // Reject an incorrect number of arguments
    if (argc != 1) {

        fprintf(stderr,
                "Usage: %s goldCards cursedCards gold reward protection price\n",
                argv[0]);

        return 1;
    }

    // Display the interactive menu
    puts("===== THE CURSED MERCHANT =====");
    puts("1. Calculator Mode");
    puts("2. Merchant Mode");

    int choice = readNumber(NULL, "Choose a mode: ");

    // Launch calculator mode
    if (choice == 1) {

        return calculatorMode(NULL);
    }

    // Launch merchant mode
    if (choice == 2) {

        srand((unsigned int)time(NULL));

        merchantMode();

        return 0;
    }

    // Invalid menu selection
    fprintf(stderr, "Invalid mode.\n");

    return 1;
}