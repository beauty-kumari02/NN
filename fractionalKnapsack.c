
#include <stdio.h>

struct Item {
    float weight;
    float profit;
    float ratio;
};

// Sort items according to profit/weight ratio
void sortItems(struct Item items[], int n) {
    struct Item temp;

    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {

            if (items[j].ratio < items[j + 1].ratio) {

                temp = items[j];
                items[j] = items[j + 1];
                items[j + 1] = temp;
            }
        }
    }
}

// Fractional Knapsack
void fractionalKnapsack(struct Item items[], int n,
                        float capacity) {

    float totalProfit = 0;

    sortItems(items, n);

    printf("\nSelected Items:\n");

    for (int i = 0; i < n; i++) {

        if (capacity == 0)
            break;

        if (items[i].weight <= capacity) {

            // Take complete item
            capacity -= items[i].weight;
            totalProfit += items[i].profit;

            printf("Weight: %.2f Profit: %.2f Fraction: 1\n",
                   items[i].weight, items[i].profit);
        }

        else {

            // Take fractional item
            float fraction = capacity / items[i].weight;

            totalProfit += items[i].profit * fraction;

            printf("Weight: %.2f Profit: %.2f Fraction: %.2f\n",
                   items[i].weight, items[i].profit, fraction);

            capacity = 0;
        }
    }

    printf("\nMaximum Profit: %.2f\n", totalProfit);
}

int main() {

    int n;
    float capacity;

    struct Item items[100];

    printf("Enter number of items: ");
    scanf("%d", &n);

    if (n <= 0 || n > 100) {
        printf("Invalid number of items.\n");
        return 0;
    }

    for (int i = 0; i < n; i++) {

        printf("Enter weight and profit of item %d: ", i + 1);

        scanf("%f %f", &items[i].weight,
                       &items[i].profit);

        if (items[i].weight <= 0 || items[i].profit < 0) {
            printf("Invalid weight or profit.\n");
            return 0;
        }

        items[i].ratio = items[i].profit / items[i].weight;
    }

    printf("Enter knapsack capacity: ");
    scanf("%f", &capacity);

    if (capacity < 0) {
        printf("Invalid capacity.\n");
        return 0;
    }

    fractionalKnapsack(items, n, capacity);

    return 0;
}
