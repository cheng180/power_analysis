import random
import time
import heapq

# -----------------------
# 快速排序（Quick Sort）
# -----------------------
def quick_sort(arr):
    if len(arr) <= 1:
        return arr
    pivot = arr[len(arr)//2]
    left = [x for x in arr if x < pivot]
    middle = [x for x in arr if x == pivot]
    right = [x for x in arr if x > pivot]
    return quick_sort(left) + middle + quick_sort(right)

# -----------------------
# 归并排序（Merge Sort）
# -----------------------
def merge_sort(arr):
    if len(arr) <= 1:
        return arr

    mid = len(arr)//2
    left = merge_sort(arr[:mid])
    right = merge_sort(arr[mid:])

    return merge(left, right)

def merge(left, right):
    result = []
    i = j = 0
    while i < len(left) and j < len(right):
        if left[i] < right[j]:
            result.append(left[i])
            i += 1
        else:
            result.append(right[j])
            j += 1
    result.extend(left[i:])
    result.extend(right[j:])
    return result

# -----------------------
# 堆排序（Heap Sort）
# -----------------------
def heap_sort(arr):
    heap = arr[:]
    heapq.heapify(heap)
    return [heapq.heappop(heap) for _ in range(len(heap))]

# -----------------------
# 运行测试并计时
# -----------------------
def measure_time(func, arr):
    start = time.perf_counter()
    result = func(arr)
    end = time.perf_counter()
    return result, end - start

if __name__ == "__main__":
    # 生成随机数据
    n = 100000
    data = [random.randint(0, 100000) for _ in range(n)]

    print(f"排序元素数量：{n}")

    # 测试快速排序
    _, quick_time = measure_time(quick_sort, data)
    print(f"快速排序耗时: {quick_time:.6f} 秒")

    # 测试归并排序
    _, merge_time = measure_time(merge_sort, data)
    print(f"归并排序耗时: {merge_time:.6f} 秒")

    # 测试堆排序
    _, heap_time = measure_time(heap_sort, data)
    print(f"堆排序耗时: {heap_time:.6f} 秒")
