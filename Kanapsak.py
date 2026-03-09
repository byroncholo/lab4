""""
Name: Byron Cholo
Date: 03/08/2026

This program solves the 0/1 knapsack problem using exhaustive search
"""


import time
import random
import csv

def generate_instance(n, seed=None):
    """
    n = number of items
    seed = 42 default seed for the random number to be reproduced
    Generate a random 0/1 knapsack instance of size n
    """
    rng = random.Random(seed)

    # Choose random weights and values
    weights = [rng.randint(1, 30) for _ in range(n)] # list of n random weights
    values = [rng.randint(1, 80) for _ in range(n)] # list of n random values

    # Capacity (of the kanapsack) as 40% of total weight
    capacity = int(sum(weights) * 0.4)
    return capacity, weights, values



def exhaustive_knapsack(capacity, weights, values):
    """
    This function solves the 0/1 knapsack problem using exhaustive search
    """
    n = len(weights)
    best_value = 0 # best total value found so far
    best_weight = 0 # best total weight found so far
    best_mask = 0 # empty subset

    for mask in range(1 << n): # 1 << n = 2^n
        total_weight = 0
        total_value = 0
        ################### CORE ################################
        # translation from mask(number) -> mask(bitwise) -> items indices so we can access their attributes (weight and value)
        # Evaluate this subset
        for i in range(n):
            if mask & (1 << i):
                total_weight += weights[i]
                ##
                total_value += values[i]
        # Check whether the current subset is better than the best one found so far.
        if total_weight <= capacity and total_value > best_value:
            best_value = total_value
            best_weight = total_weight
            best_mask = mask # the bitmask of the best optimal subset found so far
    """
    go trough all the items i= 0 to n-1, if the bit at position i is 1 in the best_mask, 
    then the item i is selected
    """
    chosen_items = [i for i in range(n) if best_mask & (1 << i)] # reconstruct the selected item indices from best_mask
    return best_value, best_weight, chosen_items



def experiment(start_n=4, max_seconds=600, seed_base=42,
               output_csv="knapsack_exhaustive_consistent.csv"):
    """
    Run exhaustive search for n = start_n, start_n+1, ...
    until one instance takes more than max_seconds.
    Save the results in CSV format.
    """
    
    results = []
    # Save results
    with open(output_csv, "w", newline="", encoding="utf-8") as f:
        writer = csv.writer(f)
        writer.writerow([
            "n", "elapsed_sec", "elapsed_ms", "subsets",
            "best_value", "best_weight", "capacity", "seed"
        ])

        n = start_n
        while True: # solve the problem for the current n.
            seed = seed_base + 100 * n # different seed for each n. Ensures different instances for different sizes.
            capacity, weights, values = generate_instance(n, seed) # generate a random kanapsack instance for size n

            start = time.perf_counter() # start the timer
            best_value, best_weight, chosen_items = exhaustive_knapsack(capacity, weights, values) # solve the problem
            end = time.perf_counter() # stop the timer

            elapsed_sec = end - start # time execution in seconds
           # elapsed_ms = elapsed_sec * 1000.0
            subsets = 1 << n # computes the number of subsets examined. All possible items combinations

            # Print the results for each instance
            print(f"n = {n:2d} | time = {elapsed_sec:.6f} s | best_value = {best_value}")

            writer.writerow([
                n,
                f"{elapsed_sec:.6f}",
                subsets,
                best_value,
                best_weight,
                capacity,
                seed
            ])
            f.flush()

            results.append((n, elapsed_sec, best_value)) # saves a compact version of the results

            if elapsed_sec > max_seconds:
                break

            n += 1

    print(f"\nResults saved to: {output_csv}")

if __name__ == "__main__": # if the script is run directly, run the experiment
    experiment()