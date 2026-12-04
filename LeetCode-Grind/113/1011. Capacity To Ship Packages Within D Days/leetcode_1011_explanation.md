# LeetCode 1011: Capacity To Ship Packages Within D Days - Detailed Explanation

## 1. Problem Understanding & Core Intuition

* We must ship $n$ packages in their **exact given order** within `days` days, without exceeding the ship's weight capacity $C$ on any single day.

* **Monotonicity Property (Binary Search on Answer):**

  * If a ship with capacity $C$ can ship all packages within `days` days, then any ship with capacity $> C$ can also ship them within `days` days.

  * Conversely, if capacity $C$ requires more than `days` days, any capacity $< C$ will also fail.

* **Search Space Bounds:**

  * **Lower Bound (`low = max(nums)`):** The ship must be able to carry at least the single heaviest package without splitting it.

  * **Upper Bound (`high = sum(nums)`):** A ship with capacity equal to the total weight of all packages can ship everything in $1$ day.

* **Greedy Feasibility Check:**

  * For a candidate capacity `mid`, load packages sequentially into the current day's shipment (`temp`) until adding the next package `nums[i]` would exceed `mid`.

  * Whenever `temp + nums[i] > mid`, start a new day (`count++`, `temp = 0`) and place `nums[i]` onto the new day.

  * If `count <= days`, `mid` is feasible! Save `ans = mid` and search left (`high = mid - 1`) for a smaller valid capacity. Otherwise, search right (`low = mid + 1`).

## 2. Code Implementation Walkthrough

```cpp
class Solution {
public:
    int shipWithinDays(vector<int>& nums, int days) {
        
        int n = nums.size() ;
        int low = 0 ;
        int high = 0 ;
        int ans = 0 ;

        for (int i = 0 ; i < n ; i++)
        {
            high += nums[i] ;

            if (nums[i] > low)
            {
                low = nums[i] ;
            }
        }

        while (low <= high)
        {
            int mid = low + (high - low) / 2 ;
            int temp = 0 ;
            int count = 1 ;

            for (int i = 0 ; i < n ; i++)
            {
                if (temp + nums[i] > mid)
                {
                    temp = 0 ;
                    count++ ;
                }

                temp += nums[i] ;

            }

            if (count > days)
            {
                low = mid + 1 ;
            }

            else
            {
                ans = mid ;
                high = mid - 1 ;
            }

        }

        return ans ;

    }
};
```

### Detailed Logic Breakdown:

1. **Establishing Search Bounds (`low` and `high`):**

   * A single linear pass computes `high` as the sum of all weights and `low` as the maximum individual weight.

   * Since $n \le 5 \times 10^4$ and $\text{nums}[i] \le 500$, the maximum possible sum is $2.5 \times 10^7$, which fits comfortably inside a 32-bit `int`.

2. **Simulating Days Required (`count = 1`, `temp = 0`):**

   * We start on Day $1$ (`count = 1`) with an empty ship (`temp = 0`).

   * For each package `nums[i]`:

     * If `temp + nums[i] > mid`, the current day's ship cannot fit `nums[i]`. We dispatch it, increment `count++`, and reset `temp = 0`.

     * Add `nums[i]` to `temp` (since `mid >= low = max(nums)`, `nums[i]` is always guaranteed to fit on a fresh day).

3. **Binary Search Updates:**

   * **`count > days`:** Capacity `mid` is too small $\rightarrow$ move `low = mid + 1`.

   * **`count <= days`:** Capacity `mid` works $\rightarrow$ record `ans = mid` and narrow to `high = mid - 1` to minimize capacity.

## 3. Comprehensive Dry Run

### Test Case 1: `nums = [3, 2, 2, 4, 1, 4]`, `days = 3`

* `low = max(nums) = 4`, `high = sum(nums) = 16`, `ans = 0`

| Iteration | `low` | `high` | `mid` | Daily Shipments | Days Needed (`count`) | `count > 3`? | Action | `ans` | 
| ----- | ----- | ----- | ----- | ----- | ----- | ----- | ----- | ----- | 
| **1** | $4$ | $16$ | $10$ | `[3, 2, 2]`, `[4, 1, 4]` | $2$ | **False** | `ans = 10`, `high = 9` | $10$ | 
| **2** | $4$ | $9$ | $6$ | `[3, 2]`, `[2, 4]`, `[1, 4]` | $3$ | **False** | `ans = 6`, `high = 5` | $6$ | 
| **3** | $4$ | $5$ | $4$ | `[3]`, `[2, 2]`, `[4]`, `[1]`, `[4]` | $5$ | **True** | `low = 5` | $6$ | 
| **4** | $5$ | $5$ | $5$ | `[3, 2]`, `[2]`, `[4, 1]`, `[4]` | $4$ | **True** | `low = 6` | $6$ | 

* Loop terminates because `low (6) <= high (5)` is **false**.

* **Final Output:** `ans = 6`.

### Test Case 2: `nums = [1, 2, 3, 4, 5, 6, 7, 8, 9, 10]`, `days = 5`

* `low = 10`, `high = 55`

* At `mid = 15`:

  * Day 1: `1 + 2 + 3 + 4 + 5 = 15`

  * Day 2: `6 + 7 = 13`

  * Day 3: `8`

  * Day 4: `9`

  * Day 5: `10`

  * Total `count = 5 <= 5` (Valid).

* At `mid = 14`: requires $6$ days (`[1..4]`, `[5, 6]`, `[7]`, `[8]`, `[9]`, `[10]`) $\rightarrow$ invalid.

* **Final Output:** `ans = 15`.

## 4. Complexity Analysis

* **Time Complexity:** $\mathcal{O}(n \log S)$

  * Where $n = \text{nums.size()}$ and $S = \sum \text{nums}[i] - \max(\text{nums}) \le 2.5 \times 10^7$.

  * Binary search performs at most $\lceil \log_2(2.5 \times 10^7) \rceil \approx 25$ iterations, and each iteration scans all $n$ packages in $\mathcal{O}(n)$ time.

* **Space Complexity:** $\mathcal{O}(1)$

  * Uses only scalar integer variables (`n`, `low`, `high`, `ans`, `mid`, `temp`, `count`). No auxiliary data structures are allocated.

## 5. Edge Cases Handled

1. **Single Day Allowed (`days = 1`):**

   * All packages must be shipped together on Day $1$. Every `mid < sum(nums)` yields `count >= 2 > 1`, so binary search converges to `ans = sum(nums)`.

2. **One Package Per Day (`days == nums.size()`):**

   * Each package can be shipped on its own day, so `low = max(nums)` is already valid. Binary search narrows `high` down to `low - 1` and returns `ans = max(nums)`.

3. **Single Package (`nums = [500]`, `days = 1`):**

   * `low = 500`, `high = 500`, `mid = 500`. `count = 1 <= 1` sets `ans = 500`, loop exits and returns `500`.