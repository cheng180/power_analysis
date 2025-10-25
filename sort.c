#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define N 100000  // 排序元素数量

// -----------------------
// 快速排序（Quick Sort）
// -----------------------
void quick_sort(int arr[], int left, int right) {
    if (left >= right) return;
    int i = left, j = right;
    int pivot = arr[(left + right) / 2];

    while (i <= j) {
        while (arr[i] < pivot) i++;
        while (arr[j] > pivot) j--;
        if (i <= j) {
            int temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
            i++; j--;
        }
    }
    if (left < j) quick_sort(arr, left, j);
    if (i < right) quick_sort(arr, i, right);
}

// -----------------------
// 归并排序（Merge Sort）
// -----------------------
void merge(int arr[], int left, int mid, int right, int temp[]) {
    int i = left, j = mid + 1, k = 0;
    while (i <= mid && j <= right) {
        if (arr[i] <= arr[j])
            temp[k++] = arr[i++];
        else
            temp[k++] = arr[j++];
    }
    while (i <= mid) temp[k++] = arr[i++];
    while (j <= right) temp[k++] = arr[j++];

    for (i = 0; i < k; i++)
        arr[left + i] = temp[i];
}

void merge_sort_recursive(int arr[], int left, int right, int temp[]) {
    if (left >= right) return;
    int mid = (left + right) / 2;
    merge_sort_recursive(arr, left, mid, temp);
    merge_sort_recursive(arr, mid + 1, right, temp);
    merge(arr, left, mid, right, temp);
}

void merge_sort(int arr[], int n) {
    int *temp = (int*)malloc(n * sizeof(int));
    merge_sort_recursive(arr, 0, n - 1, temp);
    free(temp);
}

// -----------------------
// 堆排序（Heap Sort）
// -----------------------
void heapify(int arr[], int n, int i) {
    int largest = i;
    int l = 2 * i + 1;
    int r = 2 * i + 2;

    if (l < n && arr[l] > arr[largest])
        largest = l;
    if (r < n && arr[r] > arr[largest])
        largest = r;

    if (largest != i) {
        int temp = arr[i];
        arr[i] = arr[largest];
        arr[largest] = temp;
        heapify(arr, n, largest);
    }
}

void heap_sort(int arr[], int n) {
    for (int i = n / 2 - 1; i >= 0; i--)
        heapify(arr, n, i);

    for (int i = n - 1; i > 0; i--) {
        int temp = arr[0];
        arr[0] = arr[i];
        arr[i] = temp;
        heapify(arr, i, 0);
    }
}

// -----------------------
// 计时函数和主程序
// -----------------------
void copy_array(int *src, int *dst, int n) {
    memcpy(dst, src, n * sizeof(int));
}

int main() {
    srand(time(NULL));

    int *data = (int*)malloc(N * sizeof(int));
    int *arr = (int*)malloc(N * sizeof(int));

    // 生成随机数组
    for (int i = 0; i < N; i++) {
        data[i] = rand() % 100000;
    }

    printf("排序元素数量：%d\n", N);

    clock_t start, end;
    double duration;

    // 快速排序
    copy_array(data, arr, N);
    start = clock();
    quick_sort(arr, 0, N - 1);
    end = clock();
    duration = (double)(end - start) / CLOCKS_PER_SEC;
    printf("快速排序耗时: %.6f 秒\n", duration);

    // 归并排序
    copy_array(data, arr, N);
    start = clock();
    merge_sort(arr, N);
    end = clock();
    duration = (double)(end - start) / CLOCKS_PER_SEC;
    printf("归并排序耗时: %.6f 秒\n", duration);

    // 堆排序
    copy_array(data, arr, N);
    start = clock();
    heap_sort(arr, N);
    end = clock();
    duration = (double)(end - start) / CLOCKS_PER_SEC;
    printf("堆排序耗时: %.6f 秒\n", duration);

    free(data);
    free(arr);

    return 0;
}
