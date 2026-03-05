// Coin Flip Strategy Game (Fair Coin, p = 0.5)
// By Andre Jasprizza

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <ctype.h>
#include <time.h>

static long next_checkpoint(long c) {
    if (c < 1) return 1;
    if (c == 1) return 2;
    if (c == 2) return 5;
    return c * 2;
}

int main(void) {

    long trials;
    int flips;

    const double p = 0.5;

    printf("--- Monte Carlo Coin Flip Simulation ---\n\n");

    printf("Enter number of trials: ");
    if (scanf("%ld", &trials) != 1 || trials <= 0) {
        printf("Trials must be positive.\n");
        return 1;
    }

    printf("Enter number of flips per trial: ");
    if (scanf("%d", &flips) != 1 || flips <= 0) {
        printf("Flips must be positive.\n");
        return 1;
    }

    long N = trials * (long)flips;

    // random seed automatically
    srand(time(NULL));

    printf("\nInformation:\n");
    printf("Trials: %ld\n", trials);
    printf("Flips per trial: %d\n", flips);
    printf("True p: 0.5\n");
    printf("Money won/lost per flip: $1\n");

    printf("\nHow to read the table:\n");
    printf("p_hat = (heads so far) / n, so it is the observed proportion of heads so far.\n");
    printf("error = p_hat - 0.5.\n");
    printf("%%error = (error / 0.5) * 100.\n");
    printf("If %%error is positive: more heads than tails so far.\n");
    printf("If %%error is negative: more tails than heads so far.\n");

    printf("\nGame has started:\n");
    printf("-------------------------------------------------\n");
    printf("%10s %12s %12s %12s\n", "n", "p_hat", "error", "%error");
    printf("-------------------------------------------------\n");

    long n = 0;
    long heads = 0;
    long money = 0;

    long checkpoint = 1;

    while (n < N) {

        long target = checkpoint;
        if (target > N) target = N;

        long block = target - n;

        char guess;

        printf("Heads or Tails? ");
        if (scanf(" %c", &guess) != 1) {
            printf("Invalid input.\n");
            return 1;
        }

        guess = toupper(guess);

        if (guess != 'H' && guess != 'T') {
            printf("Please enter H or T.\n");
            continue;
        }

        for (long i = 0; i < block; i++) {

            double r = (double)rand() / RAND_MAX;
            char outcome = (r < p) ? 'H' : 'T';

            if (outcome == 'H') heads++;

            if (guess == outcome) money++;
            else money--;

            n++;
        }

        double p_hat = (double)heads / n;
        double error = p_hat - p;
        double pct_error = (error / p) * 100.0;

        printf("%10ld %12.6f %12.6f %11.3f%%\n",
               n, p_hat, error, pct_error);

        checkpoint = next_checkpoint(checkpoint);
    }

    printf("-------------------------------------------------\n");

    double final_p_hat = (double)heads / N;
    double abs_error = final_p_hat - p;
    double pct_error = (abs_error / p) * 100.0;
    double se = sqrt(final_p_hat * (1.0 - final_p_hat) / N);

    double ci_low = final_p_hat - 1.96 * se;
    double ci_high = final_p_hat + 1.96 * se;

    if (ci_low < 0) ci_low = 0;
    if (ci_high > 1) ci_high = 1;

    printf("\nTotal money made/lost: $%ld\n", money);

    printf("\nFinal statistics:\n");
    printf("Estimated p_hat: %.6f\n", final_p_hat);
    printf("Absolute error: %.6f\n", abs_error);
    printf("Percentage error: %.3f%%\n", pct_error);
    printf("Std error (SE): %.6f\n", se);
    printf("95%% CI: [%.6f, %.6f]\n", ci_low, ci_high);

    return 0;
}
