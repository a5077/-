#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

// Global comparison counter and recursion tracking
long long compare_count = 0;
int *merge_subproblems = NULL;
int merge_sub_count = 0;
int *quick_subproblems = NULL;
int quick_sub_count = 0;
int depth = 0;
int silent_mode = 0;  // 0 = verbose, 1 = silent (for performance testing)

// ==================== Sorting Algorithms ====================

// Bubble Sort
void bubbleSort(int arr[], int n) {
    compare_count = 0;
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            compare_count++;
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

// Merge Sort Helper
void merge(int arr[], int left[], int right[], int left_len, int right_len) {
    int i = 0, j = 0, k = 0;
    while (i < left_len && j < right_len) {
        compare_count++;
        if (left[i] <= right[j]) {
            arr[k++] = left[i++];
        } else {
            arr[k++] = right[j++];
        }
    }
    while (i < left_len) {
        arr[k++] = left[i++];
    }
    while (j < right_len) {
        arr[k++] = right[j++];
    }
}

void mergeSort(int arr[], int n) {
    if (n <= 1) return;
    
    // Record subproblem size
    merge_subproblems = (int *)realloc(merge_subproblems, (merge_sub_count + 1) * sizeof(int));
    merge_subproblems[merge_sub_count++] = n;
    
    int mid = n / 2;
    int *left = (int *)malloc(mid * sizeof(int));
    int *right = (int *)malloc((n - mid) * sizeof(int));
    
    for (int i = 0; i < mid; i++) left[i] = arr[i];
    for (int i = mid; i < n; i++) right[i - mid] = arr[i];
    
    mergeSort(left, mid);
    mergeSort(right, n - mid);
    merge(arr, left, right, mid, n - mid);
    
    free(left);
    free(right);
}

// Quick Sort
int partition(int arr[], int low, int high) {
    int pivot = arr[high];
    int i = low - 1;
    for (int j = low; j < high; j++) {
        compare_count++;
        if (arr[j] <= pivot) {
            i++;
            int temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
        }
    }
    int temp = arr[i + 1];
    arr[i + 1] = arr[high];
    arr[high] = temp;
    return i + 1;
}

void quickSort(int arr[], int low, int high) {
    if (low < high) {
        // Record subproblem size (high - low + 1)
        int size = high - low + 1;
        quick_subproblems = (int *)realloc(quick_subproblems, (quick_sub_count + 1) * sizeof(int));
        quick_subproblems[quick_sub_count++] = size;
        
        int pi = partition(arr, low, high);
        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

void quickSortWrapper(int arr[], int n) {
    compare_count = 0;
    // Reset quick sort subproblem tracking
    quick_sub_count = 0;
    free(quick_subproblems);
    quick_subproblems = NULL;
    quickSort(arr, 0, n - 1);
}

// ==================== 0-1 Knapsack Problem ====================

typedef struct {
    int index;
    double weight;
    double value;
} Item;

// Brute Force Knapsack
void bruteForceKnapsack(Item items[], int n, double capacity) {
    clock_t start = clock();
    
    double max_value = 0;
    int best_subset = 0;
    
    // Enumerate all subsets (2^n)
    for (int i = 0; i < (1 << n); i++) {
        double total_weight = 0;
        double total_value = 0;
        
        for (int j = 0; j < n; j++) {
            if (i & (1 << j)) {
                total_weight += items[j].weight;
                total_value += items[j].value;
            }
        }
        
        if (total_weight <= capacity && total_value > max_value) {
            max_value = total_value;
            best_subset = i;
        }
    }
    
    clock_t end = clock();
    double time_used = (double)(end - start) * 1000 / CLOCKS_PER_SEC;
    
    if (!silent_mode) {
        printf("\n=== Brute Force ===\n");
        printf("Selected Items: ");
        double total_w = 0;
        for (int j = 0; j < n; j++) {
            if (best_subset & (1 << j)) {
                printf("%d ", items[j].index);
                total_w += items[j].weight;
            }
        }
        printf("\nTotal Weight: %.2f\n", total_w);
        printf("Total Value: %.2f\n", max_value);
        printf("Time: %.2f ms\n", time_used);
    }
}

// Dynamic Programming Knapsack
void dynamicProgrammingKnapsack(Item items[], int n, double capacity) {
    clock_t start = clock();
    
    int C = (int)capacity;
    double **dp = (double **)malloc((n + 1) * sizeof(double *));
    for (int i = 0; i <= n; i++) {
        dp[i] = (double *)malloc((C + 1) * sizeof(double));
        memset(dp[i], 0, (C + 1) * sizeof(double));
    }
    
    for (int i = 1; i <= n; i++) {
        for (int j = 0; j <= C; j++) {
            int w = (int)items[i-1].weight;
            if (w <= j) {
                dp[i][j] = dp[i-1][j] > dp[i-1][j-w] + items[i-1].value ? 
                           dp[i-1][j] : dp[i-1][j-w] + items[i-1].value;
            } else {
                dp[i][j] = dp[i-1][j];
            }
        }
    }
    
    // Backtrack to find solution
    int w = C;
    if (!silent_mode) {
        printf("\n=== Dynamic Programming ===\n");
        printf("Selected Items: ");
        for (int i = n; i > 0 && w > 0; i--) {
            if (dp[i][w] != dp[i-1][w]) {
                printf("%d ", items[i-1].index);
                w -= (int)items[i-1].weight;
            }
        }
        printf("\nTotal Value: %.2f\n", dp[n][C]);
    }
    
    clock_t end = clock();
    double time_used = (double)(end - start) * 1000 / CLOCKS_PER_SEC;
    if (!silent_mode) {
        printf("Time: %.2f ms\n", time_used);
    }
    
    for (int i = 0; i <= n; i++) {
        free(dp[i]);
    }
    free(dp);
}

// Greedy Knapsack (by value/weight ratio)
void greedyKnapsack(Item items[], int n, double capacity) {
    clock_t start = clock();
    
    // Sort by value/weight ratio
    double *ratio = (double *)malloc(n * sizeof(double));
    int *order = (int *)malloc(n * sizeof(int));
    
    for (int i = 0; i < n; i++) {
        ratio[i] = items[i].value / items[i].weight;
        order[i] = i;
    }
    
    // Bubble sort by ratio descending
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (ratio[j] < ratio[j + 1]) {
                double temp_ratio = ratio[j];
                ratio[j] = ratio[j + 1];
                ratio[j + 1] = temp_ratio;
                
                int temp_order = order[j];
                order[j] = order[j + 1];
                order[j + 1] = temp_order;
            }
        }
    }
    
    double total_weight = 0;
    double total_value = 0;
    
    if (!silent_mode) {
        printf("\n=== Greedy ===\n");
        printf("Selected Items: ");
    }
    for (int i = 0; i < n; i++) {
        int idx = order[i];
        if (total_weight + items[idx].weight <= capacity) {
            if (!silent_mode) printf("%d ", items[idx].index);
            total_weight += items[idx].weight;
            total_value += items[idx].value;
        }
    }
    if (!silent_mode) {
        printf("\nTotal Weight: %.2f\n", total_weight);
        printf("Total Value: %.2f\n", total_value);
    }
    
    clock_t end = clock();
    double time_used = (double)(end - start) * 1000 / CLOCKS_PER_SEC;
    if (!silent_mode) {
        printf("Time: %.2f ms\n", time_used);
    }
    
    free(ratio);
    free(order);
}

// Backtracking Knapsack
typedef struct {
    int *items;
    int size;
} Subset;

int best_count;
double best_value;
int *best_items;
double capacity_global;
Item *items_global;
int n_global;

void backtrack(int i, double curr_weight, double curr_value, int *selected) {
    if (i == n_global) {
        if (curr_value > best_value) {
            best_value = curr_value;
            best_count = 0;
            for (int j = 0; j < n_global; j++) {
                if (selected[j]) best_count++;
            }
            best_items = (int *)realloc(best_items, best_count * sizeof(int));
            int idx = 0;
            for (int j = 0; j < n_global; j++) {
                if (selected[j]) {
                    best_items[idx++] = items_global[j].index;
                }
            }
        }
        return;
    }
    
    // Not select item i
    backtrack(i + 1, curr_weight, curr_value, selected);
    
    // Select item i
    if (curr_weight + items_global[i].weight <= capacity_global) {
        selected[i] = 1;
        backtrack(i + 1, curr_weight + items_global[i].weight, 
                  curr_value + items_global[i].value, selected);
        selected[i] = 0;
    }
}

void backtrackingKnapsack(Item items[], int n, double capacity) {
    clock_t start = clock();
    
    items_global = items;
    n_global = n;
    capacity_global = capacity;
    best_value = 0;
    best_count = 0;
    best_items = NULL;
    
    int *selected = (int *)calloc(n, sizeof(int));
    backtrack(0, 0, 0, selected);
    
    if (!silent_mode) {
        printf("\n=== Backtracking ===\n");
        printf("Selected Items: ");
        for (int i = 0; i < best_count; i++) {
            printf("%d ", best_items[i]);
        }
        printf("\nTotal Value: %.2f\n", best_value);
    }
    
    clock_t end = clock();
    double time_used = (double)(end - start) * 1000 / CLOCKS_PER_SEC;
    if (!silent_mode) {
        printf("Time: %.2f ms\n", time_used);
    }
    
    free(selected);
    free(best_items);
}

// ==================== Test Functions ====================

// Test 100 random numbers twice (for equivalence class experiment)
void testSorting100() {
    // Test 1: First 100 random numbers
    printf("\n========== Test 1: First 100 Random Numbers ==========\n");
    int n = 100;
    int *arr1 = (int *)malloc(n * sizeof(int));
    int *arr2 = (int *)malloc(n * sizeof(int));
    int *arr3 = (int *)malloc(n * sizeof(int));
    
    printf("Data: ");
    for (int i = 0; i < n; i++) {
        arr1[i] = rand() % 100000;
        printf("%d ", arr1[i]);
        arr2[i] = arr1[i];
        arr3[i] = arr1[i];
    }
    printf("\n\n");
    
    // Bubble Sort
    bubbleSort(arr1, n);
    long long bubble_count1 = compare_count;
    
    // Merge Sort
    compare_count = 0;
    mergeSort(arr2, n);
    long long merge_count1 = compare_count;
    
    // Quick Sort
    compare_count = 0;
    quickSortWrapper(arr3, n);
    long long quick_count1 = compare_count;
    
    printf("Bubble Sort comparisons: %lld\n", bubble_count1);
    printf("Merge Sort comparisons: %lld\n", merge_count1);
    printf("Quick Sort comparisons: %lld\n", quick_count1);
    
    free(arr1);
    free(arr2);
    free(arr3);
    
    // Test 2: Second 100 random numbers
    printf("\n========== Test 2: Second 100 Random Numbers ==========\n");
    arr1 = (int *)malloc(n * sizeof(int));
    arr2 = (int *)malloc(n * sizeof(int));
    arr3 = (int *)malloc(n * sizeof(int));
    
    printf("Data: ");
    for (int i = 0; i < n; i++) {
        arr1[i] = rand() % 100000;
        printf("%d ", arr1[i]);
        arr2[i] = arr1[i];
        arr3[i] = arr1[i];
    }
    printf("\n\n");
    
    // Bubble Sort
    bubbleSort(arr1, n);
    long long bubble_count2 = compare_count;
    
    // Merge Sort
    compare_count = 0;
    mergeSort(arr2, n);
    long long merge_count2 = compare_count;
    
    // Quick Sort
    compare_count = 0;
    quickSortWrapper(arr3, n);
    long long quick_count2 = compare_count;
    
    printf("Bubble Sort comparisons: %lld\n", bubble_count2);
    printf("Merge Sort comparisons: %lld\n", merge_count2);
    printf("Quick Sort comparisons: %lld\n", quick_count2);
    
    free(arr1);
    free(arr2);
    free(arr3);
    
    // Comparison
    printf("\n========== Comparison ==========\n");
    printf("%-20s %-15s %-15s\n", "Algorithm", "Test 1", "Test 2");
    printf("%-20s %-15lld %-15lld\n", "Bubble Sort", bubble_count1, bubble_count2);
    printf("%-20s %-15lld %-15lld\n", "Merge Sort", merge_count1, merge_count2);
    printf("%-20s %-15lld %-15lld\n", "Quick Sort", quick_count1, quick_count2);
    printf("\nNote: Different input data produces different comparison counts.\n");
    printf("This demonstrates the concept of input equivalence classes in algorithm analysis.\n");
}

// Test sorting with different sizes
void testSorting() {
    int sizes[] = {10, 100, 1000, 2000, 5000, 10000, 100000};
    int num_sizes = sizeof(sizes) / sizeof(sizes[0]);
    
    printf("\n========== Sorting Algorithm Comparison ==========\n");
    printf("%-10s %-20s %-20s %-20s\n", "Size", "Bubble Sort", "Merge Sort", "Quick Sort");
    printf("---------------------------------------------------\n");
    
    for (int s = 0; s < num_sizes; s++) {
        int n = sizes[s];
        int *arr1 = (int *)malloc(n * sizeof(int));
        int *arr2 = (int *)malloc(n * sizeof(int));
        int *arr3 = (int *)malloc(n * sizeof(int));
        
        // Generate random data
        for (int i = 0; i < n; i++) {
            int val = rand() % 100000;
            arr1[i] = val;
            arr2[i] = val;
            arr3[i] = val;
        }
        
        // Bubble Sort
        bubbleSort(arr1, n);
        long long bubble_count = compare_count;
        
        // Merge Sort
        compare_count = 0;
        mergeSort(arr2, n);
        long long merge_count = compare_count;
        
        // Quick Sort
        compare_count = 0;
        quickSortWrapper(arr3, n);
        long long quick_count = compare_count;
        
        printf("%-10d %-20lld %-20lld %-20lld\n", n, bubble_count, merge_count, quick_count);
        
        free(arr1);
        free(arr2);
        free(arr3);
    }
}

void testKnapsack(char *filename) {
    // Read item count and capacity
    int n;
    double capacity;
    
    FILE *fp = stdin;
    if (filename != NULL) {
        fp = fopen(filename, "r");
        if (fp == NULL) {
            printf("Cannot open file: %s\n", filename);
            return;
        }
    }
    
    printf("Reading from %s...\n", filename ? filename : "stdin");
    fscanf(fp, "%d %lf", &n, &capacity);
    printf("Items: %d, Capacity: %.2f\n", n, capacity);
    
    // Read item data
    Item *items = (Item *)malloc(n * sizeof(Item));
    for (int i = 0; i < n; i++) {
        int idx;
        double weight, value;
        fscanf(fp, "%d %lf %lf", &idx, &weight, &value);
        items[i].index = idx;
        items[i].weight = weight;
        items[i].value = value;
    }
    
    if (filename) fclose(fp);
    
    // Run all four algorithms
    bruteForceKnapsack(items, n, capacity);
    dynamicProgrammingKnapsack(items, n, capacity);
    greedyKnapsack(items, n, capacity);
    backtrackingKnapsack(items, n, capacity);
    
    free(items);
}

// Test subproblem sizes for merge sort and quick sort
void testSubproblemSizes() {
    int sizes[] = {10, 100, 1000, 2000, 5000, 10000, 100000};
    int num_sizes = sizeof(sizes) / sizeof(sizes[0]);
    
    printf("\n========== Subproblem Size Analysis ==========\n\n");
    
    // Table header
    printf("%-10s | %-15s | %-20s | %-15s | %-20s\n", 
           "n", "Merge Subs", "Merge Comparisons", "Quick Subs", "Quick Comparisons");
    printf("-----------|-----------------|----------------------|-----------------|----------------------\n");
    
    for (int s = 0; s < num_sizes; s++) {
        int n = sizes[s];
        int *arr = (int *)malloc(n * sizeof(int));
        
        for (int i = 0; i < n; i++) {
            arr[i] = rand() % 100000;
        }
        
        // Reset merge sort tracking
        merge_sub_count = 0;
        free(merge_subproblems);
        merge_subproblems = NULL;
        
        // Run merge sort
        mergeSort(arr, n);
        long long merge_comp = compare_count;
        int merge_subs = merge_sub_count;
        
        // Reset and test quick sort
        quick_sub_count = 0;
        free(quick_subproblems);
        quick_subproblems = NULL;
        
        for (int i = 0; i < n; i++) arr[i] = rand() % 100000;
        quickSortWrapper(arr, n);
        long long quick_comp = compare_count;
        int quick_subs = quick_sub_count;
        
        // Print table row
        printf("%-10d | %-15d | %-20lld | %-15d | %-20lld\n", 
               n, merge_subs, merge_comp, quick_subs, quick_comp);
        
        free(merge_subproblems);
        merge_subproblems = NULL;
        merge_sub_count = 0;
        
        free(quick_subproblems);
        quick_subproblems = NULL;
        
        free(arr);
    }
    
    printf("\n\n========== Subproblem Size Details ==========\n\n");
    
    for (int s = 0; s < num_sizes; s++) {
        int n = sizes[s];
        int *arr = (int *)malloc(n * sizeof(int));
        
        for (int i = 0; i < n; i++) arr[i] = rand() % 100000;
        
        // Merge sort
        merge_sub_count = 0;
        free(merge_subproblems);
        merge_subproblems = NULL;
        mergeSort(arr, n);
        
        printf("--- n = %d ---\n", n);
        printf("Merge Sort subproblems (%d total):\n", merge_sub_count);
        
        // Group by size
        int size_counts[20] = {0};
        int max_size = 0;
        for (int i = 0; i < merge_sub_count; i++) {
            int sz = merge_subproblems[i];
            if (sz <= 20) size_counts[sz-1]++;
            if (sz > max_size) max_size = sz;
        }
        printf("  Size distribution (sizes <= 20): ");
        for (int i = 0; i < 20; i++) {
            if (size_counts[i] > 0) printf("size=%d: %d, ", i+1, size_counts[i]);
        }
        printf("\n");
        
        // Quick sort
        quick_sub_count = 0;
        free(quick_subproblems);
        quick_subproblems = NULL;
        
        for (int i = 0; i < n; i++) arr[i] = rand() % 100000;
        quickSortWrapper(arr, n);
        
        printf("Quick Sort subproblems (%d total):\n", quick_sub_count);
        
        int qsize_counts[20] = {0};
        for (int i = 0; i < quick_sub_count; i++) {
            int sz = quick_subproblems[i];
            if (sz <= 20) qsize_counts[sz-1]++;
        }
        printf("  Size distribution (sizes <= 20): ");
        for (int i = 0; i < 20; i++) {
            if (qsize_counts[i] > 0) printf("size=%d: %d, ", i+1, qsize_counts[i]);
        }
        printf("\n\n");
        
        free(merge_subproblems);
        merge_subproblems = NULL;
        merge_sub_count = 0;
        free(quick_subproblems);
        quick_subproblems = NULL;
        free(arr);
    }
    
    printf("\nNote:\n");
    printf("1. Merge sort always has exactly n-1 subproblems (deterministic pattern).\n");
    printf("2. Quick sort subproblem count varies based on pivot selection.\n");
    printf("3. Merge sort: O(n log n) - always same complexity.\n");
    printf("4. Quick sort: O(n log n) average, O(n^2) worst case.\n");
}

// Test knapsack performance with different sizes
void testKnapsackPerformance() {
    silent_mode = 1;  // Enable silent mode
    
    // Small test sizes for quick results
    int item_counts[] = {10, 15, 20, 25, 30};
    int capacities[] = {100, 500, 1000};
    int num_items = sizeof(item_counts) / sizeof(item_counts[0]);
    int num_caps = sizeof(capacities) / sizeof(capacities[0]);
    
    printf("\n========== Knapsack Performance Test ==========\n\n");
    
    // For each capacity
    for (int c = 0; c < num_caps; c++) {
        int capacity = capacities[c];
        printf("\n=== Capacity = %d ===\n\n", capacity);
        
        // Table header - all 4 algorithms for small data
        printf("%-10s | %-15s | %-20s | %-15s | %-15s | %-15s | %-15s\n", 
               "Items", "BF Time(ms)", "DP Time(ms)", "Greedy(ms)", "Backtrack(ms)", "DP Mem(KB)", "BF Mem(KB)");
        printf("------------|-----------------|----------------------|-----------------|-----------------|-----------------|-----------------\n");
        
        for (int i = 0; i < num_items; i++) {
            int n = item_counts[i];
            
            // Generate random items
            Item *items = (Item *)malloc(n * sizeof(Item));
            for (int j = 0; j < n; j++) {
                items[j].index = j + 1;
                items[j].weight = (rand() % 10000) / 100.0 + 1.0;  // 1-100
                items[j].value = (rand() % 90000) / 100.0 + 100.0;  // 100-1000
            }
            
            // Test Brute Force
            clock_t start = clock();
            bruteForceKnapsack(items, n, capacity);
            clock_t end = clock();
            double bf_time = (double)(end - start) * 1000 / CLOCKS_PER_SEC;
            long bf_mem = (long)(1 << n) * sizeof(double) / 1024;
            
            // Test Dynamic Programming
            start = clock();
            dynamicProgrammingKnapsack(items, n, capacity);
            end = clock();
            double dp_time = (double)(end - start) * 1000 / CLOCKS_PER_SEC;
            long dp_mem = ((long)n * (long)capacity * sizeof(double)) / 1024;
            
            // Test Greedy
            start = clock();
            greedyKnapsack(items, n, capacity);
            end = clock();
            double greedy_time = (double)(end - start) * 1000 / CLOCKS_PER_SEC;
            
            // Test Backtracking
            start = clock();
            backtrackingKnapsack(items, n, capacity);
            end = clock();
            double bt_time = (double)(end - start) * 1000 / CLOCKS_PER_SEC;
            
            // Print row
            printf("%-10d | %-15.2f | %-20.2f | %-15.2f | %-15.2f | %-15ld | %-15ld\n", 
                   n, bf_time, dp_time, greedy_time, bt_time, dp_mem, bf_mem);
            
            free(items);
        }
    }
    
    printf("\nNote:\n");
    printf("- BF: Brute Force O(2^n)\n");
    printf("- DP: Dynamic Programming O(n*C)\n");
    printf("- Greedy: Heuristic O(n log n)\n");
    printf("- Backtrack: O(2^n) with pruning\n");
    printf("- Memory in KB\n");
    
    silent_mode = 0;  // Disable silent mode
}

int main(int argc, char *argv[]) {
    srand(time(NULL));
    
    if (argc < 2) {
        printf("Usage: %s <mode> [args]\n", argv[0]);
        printf("  mode 1: Sorting test (various sizes)\n");
        printf("  mode 2: Knapsack (specify data file)\n");
        printf("  mode 3: 100 numbers test (equivalence class)\n");
        printf("  mode 4: Subproblem size analysis\n");
        printf("  mode 5: Knapsack performance test\n");
        printf("  Example: %s 5\n", argv[0]);
        return 1;
    }
    
    int mode = atoi(argv[1]);
    
    if (mode == 1) {
        testSorting();
    } else if (mode == 2) {
        char *filename = (argc >= 3) ? argv[2] : NULL;
        testKnapsack(filename);
    } else if (mode == 3) {
        testSorting100();
    } else if (mode == 4) {
        testSubproblemSizes();
    } else if (mode == 5) {
        testKnapsackPerformance();
    } else {
        printf("Invalid mode\n");
        return 1;
    }
    
    return 0;
}
