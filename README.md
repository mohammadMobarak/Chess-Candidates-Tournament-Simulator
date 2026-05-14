# Chess Candidates Tournament Probability Simulator

A C++ brute-force simulator that calculates each player's probability of finishing first (or tied for first) in the FIDE Chess Candidates Tournament.

## Overview

The Candidates Tournament determines the challenger for the World Chess Championship. This tool simulates all possible outcomes of the remaining rounds to compute exact win probabilities for each player.

## Methodology

- **Brute-force enumeration**: Every possible game result (win/loss/draw) for all remaining games is evaluated
- **Total scenarios**: 3^(rounds × games_per_round) — for 4 remaining rounds with 4 games each, that's **43,046,721** scenarios
- **Tie handling**: Players tied for first are all counted as "winners" (actual Candidates tiebreak rules not implemented)

## Current Simulation

This simulation covers **Rounds 11–14** of the tournament with the following starting scores:

| Player | Score |
|--------|-------|
| Sindarov | 8.0 |
| Giri | 6.0 |
| Carauana | 5.0 |
| Wei Yi | 4.5 |
| Bluebaum | 4.5 |
| Hikaru | 4.5 |
| Praga | 4.0 |
| Esipenko | 3.5 |

### Round Pairings

**Round 11**
- Giri vs Esipenko
- Wei Yi vs Hikaru
- Sindarov vs Carauana
- Praga vs Bluebaum

**Round 12**
- Praga vs Esipenko
- Carauana vs Bluebaum
- Sindarov vs Hikaru
- Giri vs Wei Yi

**Round 13**
- Esipenko vs Wei Yi
- Sindarov vs Giri
- Bluebaum vs Hikaru
- Carauana vs Praga

**Round 14**
- Carauana vs Esipenko
- Praga vs Hikaru
- Giri vs Bluebaum
- Sindarov vs Wei Yi

## Building

### Using Make
```bash
make
make run