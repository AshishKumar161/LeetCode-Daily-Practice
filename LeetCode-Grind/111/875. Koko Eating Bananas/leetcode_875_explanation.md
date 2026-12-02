# LeetCode 875: Koko Eating Bananas - Detailed Explanation

## 1. Problem Understanding & Core Intuition

* Koko has $n$ piles of bananas and $h$ hours to finish all of them. At an eating speed of $k$ bananas/hour, finishing pile `nums[i]` takes:

  $$
  \left\lceil \frac{\text{nums}[i]}{k} \right\rceil \text{ hours}
  $$

* Therefore, the total hours required at speed $k$ is:

  $$
  \text{hours}(k) = \sum_{i=0}^{n-1} \left\lceil \frac{\text{nums}[i]}{k} \right\rceil
  $$

* **Monotonicity Property (Binary Search on Answer):**

  * As Koko's eating speed $k$ **increases**, the total time required $\text{hours}(k)$ **monotonically decreases** (or stays the same).

  * **Search Space Bounds:**

    * **Lower Bound (`low = 1`):** Koko must eat at least $1$ banana per hour.

    * **Upper Bound (`high = max(nums)`):** At speed $k = \max(\text{nums})$, Koko finishes every pile in exactly $1$ hour, taking $n$ hours total. Since the constraints guarantee $h \ge n$, `max(nums)` is always a valid speed.

  * We binary search `mid` in $[1, \max(\text{nums})]$:

    * If `hours <= h`: `mid` is fast enough! Record `result = mid` and try to eat even slower by searching the left half (`high = mid - 1`).

    * If `hours > h`: `mid` is too slow $\rightarrow$ search the right half (`low = mid + 1`).

## 2. Code Implementation Walkthrough

```cpp
class Solution {
public:
    int minEatingSpeed(vector<int>& nums, int h) {
        int n = nums.size() ;
        int high = 0 ;
        int low = 1 ;

        for (int i = 0 ; i < n ;i++)
        {
            if (nums[i] > high)
            {
                high = nums[i] ;
            }

        }

        int result = high ;

        while (low <= high)
        {
            int mid = low + (high - low) / 2 ;
            long long hours = 0 ;

            for (int i = 0 ; i < n ; i++)
            {
                if (nums[i] % mid == 0)
                {
                    hours += nums[i] / mid ;
                }

                else
                {
                    hours += (nums[i] / mid) + 1 ;
                }
            }

            if (hours <= h)
            {
                result = mid ;
                high = mid - 1 ;
            }

            else 
            {
                low = mid + 1 ;
            }

        }

        return result ;
    }
};
```

### Detailed Logic Breakdown:

1. **Finding the Upper Bound (`high`):**

   * Scans `nums` once to find the largest pile size and sets `high` and `result` to that value.

2. **Why `long long hours` Is Essential:**

   * With up to $n = 10^4$ piles and each pile containing up to $10^9$ bananas, when `mid = 1`, `hours` can reach $10^4 \times 10^9 = 10^{13}$, which overflows a 32-bit `int` ($\approx 2.14 \times 10^9$). Using 64-bit `long long` prevents signed integer overflow.

3. **Ceiling Division:**

   * If `nums[i]` is evenly divisible by `mid`, it takes `nums[i] / mid` hours.

   * Otherwise, the leftover bananas require one extra hour: `(nums[i] / mid) + 1`.

4. **Binary Search Updates:**

   * **`hours <= h`:** Valid speed found; save `result = mid` and narrow to `[low, mid - 1]` to minimize $k$.

   * **`hours > h`:** Too slow; move `low = mid + 1`.

## 3. Comprehensive Dry Run

### Test Case 1: `nums = [3, 6, 7, 11]`, `h = 8`

* `high = 11`, `low = 1`, `result = 11`

| Iteration | `low` | `high` | `mid` | Hours per Pile $\lceil \text{nums}[i] / \text{mid} \rceil$ | Total `hours` | `hours <= 8`? | Action | `result` |
| :---: | :---: | :---: | :---: | :---: | :---: | :---: | :---: | :---: |
| **1** | $1$ | $11$ | $6$ | $1 + 1 + 2 + 2$ | $6$ | **True** | `result = 6`, `high = 5` | $6$ |
| **2** | $1$ | $5$ | $3$ | $1 + 2 + 3 + 4$ | $10$ | **False** | `low = 4` | $6$ |
| **3** | $4$ | $5$ | $4$ | $1 + 2 + 2 + 3$ | $8$ | **True** | `result = 4`, `high = 3` | $4$ |

* Loop terminates because `low (4) <= high (3)` is **false**.

* **Final Output:** `result = 4`.

### Test Case 2: `nums = [30, 11, 23, 4, 20]`, `h = 5`

* `high = 30`, `low = 1`, `result = 30`

* Since `h = 5` equals `nums.size() = 5`, Koko has only $1$ hour per pile. Any `mid < 30` takes at least $2$ hours on the pile of `30`, pushing `hours >= 6 > 5`.

* Binary search moves `low` rightward until `mid = 30` produces `hours = 5 <= 5`.

* **Final Output:** `result = 30`.

## 4. Complexity Analysis

* **Time Complexity:** $\mathcal{O}(n \log M)$

  * Finding the maximum pile takes $\mathcal{O}(n)$ time.

  * Binary search runs over $[1, M]$ where $M = \max(\text{nums}) \le 10^9$, taking at most $\lceil \log_2(10^9) \rceil = 30$ iterations.

  * Each iteration traverses all $n$ piles in $\mathcal{O}(n)$ time, giving $\mathcal{O}(n \log M)$ total time.

* **Space Complexity:** $\mathcal{O}(1)$

  * Uses only scalar variables (`n`, `low`, `high`, `result`, `mid`, `hours`). No extra data structures are allocated.

## 5. Edge Cases Handled

1. **Exact Time Limit (`h == nums.size()`):**

   * Every pile must be eaten in $1$ hour, so the minimum speed is `max(nums)`.

2. **Very Large `h` (`h >= sum(nums)`):**

   * Speed `k = 1` is sufficient; binary search narrows `high` down to `0` and returns `result = 1`.

3. **Maximum Pile Values ($10^9$) with Small `mid`:**

   * Declaring `long long hours = 0;` prevents 32-bit integer overflow when summing up to $10^4$ large quotients.