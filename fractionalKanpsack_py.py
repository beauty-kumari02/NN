
def fractionalKnapsack(capacity, items, n):

    # Sort items by profit/weight ratio
    items.sort(key=lambda x: x[1] / x[0], reverse=True)

    total_profit = 0

    print("\nSelected Items:")

    for i in range(n):
        weight, profit = items[i]

        if capacity == 0:
            break

        if weight <= capacity:
            # Take complete item
            capacity -= weight
            total_profit += profit

            print("Weight:", weight, "Profit:", profit,
                  "Fraction: 1")

        else:
            # Take fractional item
            fraction = capacity / weight
            total_profit += profit * fraction

            print("Weight:", weight, "Profit:", profit,
                  "Fraction:", round(fraction, 2))

            capacity = 0

    print("\nMaximum Profit:", round(total_profit, 2))


# User input
n = int(input("Enter number of items: "))

items = []

for i in range(n):
    weight, profit = map(float, input(
        f"Enter weight and profit of item {i+1}: "
    ).split())

    items.append((weight, profit))

capacity = float(input("Enter knapsack capacity: "))

fractionalKnapsack(capacity, items, n)
