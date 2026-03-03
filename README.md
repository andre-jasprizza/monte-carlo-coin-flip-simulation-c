# Monte Carlo Coin Flip Simulation (C)

This project uses Monte Carlo simulation to estimate probabilities from repeated coin-flip experiments and to demonstrate convergence as the number of trials increases.

## What this project demonstrates
- Simulation-based estimation of probabilities
- Law of Large Numbers (convergence of sample proportions)
- Comparison to the Binomial model
- Reproducible results using a fixed random seed

## Experiments
1. Estimate P(Heads) for a coin with probability p
2. Estimate P(k heads in n flips) and compare to the Binomial formula
3. Convergence output as the number of trials increases

## How to build and run
Compile:
```bash
gcc -std=c11 -Wall -Wextra -O2 -o coin_mc src/coin_mc.c -lm
