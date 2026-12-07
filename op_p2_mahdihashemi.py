import multiprocessing
import threading
import time

def partial_sum(start, end, results, index):
    total = 0
    for i in range(start, end + 1):
        total += i
    results[index] = total

def process_one():
    results = [0, 0, 0]
    ranges = [(1, 33333), (33334, 66666), (66667, 100000)]
    threads = []

    for i in range(3):
        t = threading.Thread(target=partial_sum, args=(ranges[i][0], ranges[i][1], results, i))
        threads.append(t)
        t.start()

    for t in threads:
        t.join()

    total_sum = sum(results)
    print(f"Process 1 - Sum (1 to 100000): {total_sum}")

def calc_factorial(n, results, index):
    fact = 1
    for i in range(1, n + 1):
        fact *= i
    results[index] = fact

def process_two():
    numbers = [5, 8, 10]
    results = [0, 0, 0]
    threads = []

    for i in range(3):
        t = threading.Thread(target=calc_factorial, args=(numbers[i], results, i))
        threads.append(t)
        t.start()

    for t in threads:
        t.join()

    print(f"Process 2 - Factorials: 5!={results[0]}, 8!={results[1]}, 10!={results[2]}")

if __name__ == "__main__":
    start_time = time.time()

    p1 = multiprocessing.Process(target=process_one)
    p2 = multiprocessing.Process(target=process_two)

    p1.start()
    p2.start()

    p1.join()
    p2.join()

    end_time = time.time()
    print(f"Time: {end_time - start_time:.5f}")