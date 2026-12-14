
def merge(arr, low, mid, high):
    temp = []

    i = low
    j = mid + 1

    # Compare and merge elements
    while i <= mid and j <= high:
        if arr[i] <= arr[j]:
            temp.append(arr[i])
            i += 1
        else:
            temp.append(arr[j])
            j += 1

    # Copy remaining elements of left half
    while i <= mid:
        temp.append(arr[i])
        i += 1

    # Copy remaining elements of right half
    while j <= high:
        temp.append(arr[j])
        j += 1

    # Copy sorted elements back
    for k in range(len(temp)):
        arr[low + k] = temp[k]


def mergeSort(arr, low, high):
    if low < high:
        mid = (low + high) // 2

        # Divide left half
        mergeSort(arr, low, mid)

        # Divide right half
        mergeSort(arr, mid + 1, high)

        # Merge both halves
        merge(arr, low, mid, high)


# User input
n = int(input("Enter number of elements: "))

arr = list(map(int, input("Enter elements: ").split()))

mergeSort(arr, 0, n - 1)

print("Sorted array:", arr)
