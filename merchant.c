#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Read a whole number from a command argument or the keyboard.
int readNumber(const char *text, const char *prompt) {
    char line[64];

    if (text == NULL) {
        printf("%s", prompt);
        fflush(stdout);
        if (!fgets(line, sizeof line, stdin)) return -1;
        if (!strchr(line, '\n') && !feof(stdin)) return -1;
        line[strcspn(line, "\r\n")] = '\0';
        text = line;
    }

    if (*text == '\0' || strspn(text, "0123456789") != strlen(text))
        return -1;

    long value = strtol(text, NULL, 10);
    if (value > 1000000) return -1;
    return (int)value;
}

// The price is paid before drawing. Only the remaining gold is protected.
double expectedGold(double win, double gold, double reward,
                    int protection, double price) {
    double remaining = gold - price;
    double saved = remaining * protection / 100.0;
    return win * (remaining + reward) + (1.0 - win) * saved;
}

// Allow for small rounding errors when comparing decimal values.
int check(const char *name, double actual, double expected) {
    double difference = actual - expected;
    if (difference > -0.000001 && difference < 0.000001) {
        printf("PASS: %s\n", name);
        return 0;
    }
    printf("FAIL: %s (expected %.6f, got %.6f)\n", name, expected, actual);
    return 1;
}

int runTests(void) {
    int failures = 0;

    failures += check("Normal draw", expectedGold(0.7, 50, 20, 0, 0), 49);

    failures += check("Cheap charm", expectedGold(0.7, 50, 20, 40, 5), 50.90);
    
    failures += check("Expensive charm", expectedGold(0.7, 50, 20, 40, 10), 46.80);
    
    failures += check("Guaranteed win", expectedGold(1, 50, 10, 0, 0), 60);
    
    failures += check("Unprotected curse", expectedGold(0, 50, 10, 0, 0), 0);
    
    failures += check("Protected curse", expectedGold(0, 60, 30, 80, 15), 36);
    
    failures += check("Full protection", expectedGold(0, 50, 20, 100, 5), 45);
    
    failures += check("Round four", expectedGold(0.4, 170, 250, 80, 15), 236.40);

    printf("C tests: %d of 8 passed\n", 8 - failures);
    
    return failures != 0;
}

// Compare the three immediate outcomes in either mode.
void showAdvice(int goldCards, int cursedCards, double gold,
                double reward, int protection, double price, int available) {
    double win = (double)goldCards / (goldCards + cursedCards);
    double lose = (double)cursedCards / (goldCards + cursedCards);
    double normal = expectedGold(win, gold, reward, 0, 0);
    int canBuy = available && gold >= price;
    double charm = 0;

    printf("Winning chance: %.2f%%\n", win * 100);
    printf("Losing chance: %.2f%%\n", lose * 100);
    printf("\nExpected gold:\n");
    printf("Walk away: %.2f\n", gold);
    printf("Draw normally: %.2f\n", normal);

    if (canBuy) {
        charm = expectedGold(win, gold, reward, protection, price);
        printf("Draw with charm: %.2f\n", charm);
        printf("Charm price: %.2f | Protection: %d%%\n", price, protection);
    } else {
        printf("Charm unavailable.\n");
    }

    if (canBuy && charm > normal && charm > gold)
        puts("Advice: Use your magical charm!");
    else if (normal > gold)
        puts("Advice: Draw normally!");
    else
        puts("Advice: Walk away!");
}

int calculatorMode(char **args) {
    const char *prompts[6] = {
        "Gold cards: ", "Cursed cards: ", "Current gold: ",
        "Reward: ", "Protection (0-100): ", "Charm price: "
    };
    int values[6];

    for (int i = 0; i < 6; i++) {
        const char *text = args ? args[i] : NULL;
        values[i] = readNumber(text, prompts[i]);
        if (values[i] < 0 || (i == 4 && values[i] > 100)) {
            fprintf(stderr, "Invalid %suse 0 to %d, whole numbers only.\n",
                    prompts[i], i == 4 ? 100 : 1000000);
            return 1;
        }
    }

    if (values[0] + values[1] == 0) {
        fprintf(stderr, "The deck needs at least one card.\n");
        return 1;
    }

    showAdvice(values[0], values[1], values[2], values[3],
               values[4], values[5], 1);
    return 0;
}

void merchantMode(void) {
    int goldCards[5] = {100, 85, 65, 40, 15};
    int cursedCards[5] = {0, 15, 35, 60, 85};
    double rewards[5] = {10, 30, 80, 250, 1500};
    const char *dialogues[5] = {
        "The first one's a gift. Go on, take it. It's a sign of our friendship.",
        "Told you, didn't I? Shall we continue? Who knows, you might get lucky again.",
        "You're getting comfortable. I like that. Don't give up now!",
        "Are you sure? You're more likely to lose than win now. Quite the gambler you are!",
        "Fifteen hundred gold on the line. The stakes are high, but so are the rewards."
    };

    double gold = 50;
    double price = 15;
    int protection = 80;
    int available = 1;

    for (int i = 0; i < 5; i++) {
        printf("\n----- ROUND %d -----\n", i + 1);
        printf("Merchant: \"%s\"\n\n", dialogues[i]);
        printf("Current gold: %.2f | Reward: %.2f\n", gold, rewards[i]);

        showAdvice(goldCards[i], cursedCards[i], gold, rewards[i],
                   protection, price, available);

        int canBuy = available && gold >= price;
        int decision;
        while (1) {
            puts("\n1. Draw a card");
            if (canBuy) puts("2. Buy charm and draw");
            puts("3. Walk away");
            decision = readNumber(NULL, "Your decision: ");
            if (feof(stdin) || ferror(stdin)) return;
            if (decision == 1 || decision == 3 || (decision == 2 && canBuy))
                break;
            puts("Invalid choice. Try again.");
        }

        if (decision == 3) {
            puts("Merchant: \"Leaving already? Didn't take you for a coward.\"");
            printf("You escaped with %.2f gold!\n", gold);
            return;
        }

        // Protection lasts one draw. Availability lasts across rounds.
        int active = (decision == 2);
        if (active) {
            gold -= price;
            available = 0;
            printf("Charm purchased. Remaining gold: %.2f\n", gold);
        }

        int draw = rand() % (goldCards[i] + cursedCards[i]);
        if (draw < goldCards[i]) {
            gold += rewards[i];
            puts("You drew a GOLDEN CARD!");
            printf("You won %.2f gold! Total gold: %.2f\n", rewards[i], gold);
        } else {
            puts("You drew a CURSED CARD!");
            if (active) {
                gold = gold * protection / 100.0;
                puts("Your magical charm protected you!");
            } else {
                gold = 0;
                puts("You lost everything!");
            }
            puts("Merchant: \"A pleasure doing business with you.\"");
            printf("Final gold: %.2f\n", gold);
            return;
        }
    }

    puts("\n===== VICTORY =====");
    puts("Merchant: \"Impossible... Nobody wins five times!\"");
    printf("You escaped with %.2f gold!\n", gold);
}

int main(int argc, char *argv[]) {
    if (argc == 2 && strcmp(argv[1], "--test") == 0) return runTests();
    if (argc == 7) return calculatorMode(argv + 1);

    if (argc != 1) {
        fprintf(stderr, "Usage: %s goldCards cursedCards gold reward protection price\n",
                argv[0]);
        return 1;
    }

    puts("===== THE CURSED MERCHANT =====");
    puts("1. Calculator Mode");
    puts("2. Merchant Mode");
    int choice = readNumber(NULL, "Choose a mode: ");

    if (choice == 1) return calculatorMode(NULL);
    if (choice == 2) {
        srand((unsigned int)time(NULL));
        merchantMode();
        return 0;
    }

    fprintf(stderr, "Invalid mode.\n");
    return 1;
}
