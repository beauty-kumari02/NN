
def countingSort(arr, exp):
    n = len(arr)
    output = [0] * n
    count = [0] * 10

    # Count occurrences of each digit
    for i in range(n):
        digit = (arr[i] // exp) % 10
        count[digit] += 1

    # Calculate cumulative count
    for i in range(1, 10):
        count[i] += count[i - 1]

    # Build output array
    for i in range(n - 1, -1, -1):
        digit = (arr[i] // exp) % 10
        output[count[digit] - 1] = arr[i]
        count[digit] -= 1

    # Copy output back to original array
    for i in range(n):
        arr[i] = output[i]


def radixSort(arr):
    if not arr:
        return

    max_num = max(arr)

    exp = 1

    # Process each digit
    while max_num // exp > 0:
        countingSort(arr, exp)
        exp *= 10

    # Reverse ascending order to get descending order
    arr.reverse()


# User input
n = int(input("Enter number of elements: "))

arr = list(map(int, input("Enter elements: ").split()))

radixSort(arr)

print("Sorted array in decreasing order:", arr)
