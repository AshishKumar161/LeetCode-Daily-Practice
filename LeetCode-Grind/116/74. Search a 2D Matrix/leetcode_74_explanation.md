# LeetCode 74: Search a 2D Matrix - Detailed Explanation

## 1. Problem Understanding & Core Intuition

* We are given an $m \times n$ matrix where:
  1. Every row is sorted in non-decreasing order.
  2. The first element of every row is strictly greater than the last element of the previous row.

* **Key Observation (Virtual 1D Sorted Array):**
  * Because of these two properties, if we conceptually flatten the $m \times n$ matrix row by row into a single 1D array of length $m \times n$, the entire array is **completely sorted** in non-decreasing order.
  * We do **not** need to allocate extra memory to actually flatten the matrix. Instead, we can run standard binary search directly over the virtual 1D index range $[0, m \times n - 1]$ and map any 1D index `mid` back to its 2D coordinates `(row, col)` in $\mathcal{O}(1)$ time:

    $$
    \text{row} = \left\lfloor \frac{\text{mid}}{n} \right\rfloor, \qquad \text{col} = \text{mid} \bmod n
    $$

  * Here, $n$ is the number of columns: dividing by $n$ tells us how many full rows precede `mid`, and taking the remainder modulo $n$ gives the column offset within that row.

## 2. Code Implementation Walkthrough

```cpp
class Solution {
public:
    bool searchMatrix(vector<vector<int>>& nums, int target) {
        int m = nums.size();
        int n = nums[0].size() ;
        int low = 0 ;
        int high = m * n - 1 ;

        while (low <= high)
        {
            int mid = low + (high - low) / 2 ;
            int row = mid / n ;
            int col = mid % n ;

            if (nums[row][col] == target)
            {
                return true ;
            } 

            else if (nums[row][col] < target)
            {
                low = mid + 1 ;
            }

            else 
            {
                high = mid - 1 ;
            }

        }

        return false ;
    }
};
```

### Detailed Logic Breakdown:

1. **Initialization:**
   * `m = nums.size()` (total rows) and `n = nums[0].size()` (total columns).
   * `low = 0`, `high = m * n - 1`: bounds of the virtual flattened 1D array.

2. **Index Mapping & Comparison:**
   * Compute `mid = low + (high - low) / 2`.
   * Map `mid` to 2D coordinates: `row = mid / n` and `col = mid % n`.
   * Compare `nums[row][col]` with `target`:
     * **`nums[row][col] == target`:** Found! Return `true`.
     * **`nums[row][col] < target`:** Target must be in the right half $\rightarrow$ `low = mid + 1`.
     * **`nums[row][col] > target`:** Target must be in the left half $\rightarrow$ `high = mid - 1`.

3. **Not Found:**
   * If `low > high`, `target` does not exist in the matrix $\rightarrow$ return `false`.

## 3. Comprehensive Dry Run

### Test Case 1: `nums = [[1, 3, 5, 7], [10, 11, 16, 20], [23, 30, 34, 60]]`, `target = 3`

* Dimensions: $m = 3$, $n = 4$ $\implies$ `low = 0`, `high = 11`

| Iteration | `low` | `high` | `mid` | `row = mid / 4` | `col = mid % 4` | `nums[row][col]` | Comparison with `target = 3` | Action |
| ----- | ----- | ----- | ----- | ----- | ----- | ----- | ----- | ----- |
| **1** | $0$ | $11$ | $5$ | $1$ | $1$ | `11` | `11 > 3` | `high = mid - 1 = 4` |
| **2** | $0$ | $4$ | $2$ | $0$ | $2$ | `5` | `5 > 3` | `high = mid - 1 = 1` |
| **3** | $0$ | $1$ | $0$ | $0$ | $0$ | `1` | `1 < 3` | `low = mid + 1 = 1` |
| **4** | $1$ | $1$ | $1$ | $0$ | $1$ | `3` | `3 == 3` | **Return `true`** |

* **Final Output:** `true`.

### Test Case 2: `nums = [[1, 3, 5, 7], [10, 11, 16, 20], [23, 30, 34, 60]]`, `target = 13`

* Dimensions: $m = 3$, $n = 4$ $\implies$ `low = 0`, `high = 11`

| Iteration | `low` | `high` | `mid` | `(row, col)` | `nums[row][col]` | Comparison with `target = 13` | Action |
| ----- | ----- | ----- | ----- | ----- | ----- | ----- | ----- |
| **1** | $0$ | $11$ | $5$ | `(1, 1)` | `11` | `11 < 13` | `low = 6` |
| **2** | $6$ | $11$ | $8$ | `(2, 0)` | `23` | `23 > 13` | `high = 7` |
| **3** | $6$ | $7$ | $6$ | `(1, 2)` | `16` | `16 > 13` | `high = 5` |

* Loop terminates because `low (6) <= high (5)` is **false**.
* **Final Output:** `false`.

## 4. Complexity Analysis

* **Time Complexity:** $\mathcal{O}(\log(m \times n))$
  * Binary search halves the $m \times n$ search space on each iteration, performing at most $\lceil \log_2(m \times n) \rceil$ comparisons.

* **Space Complexity:** $\mathcal{O}(1)$
  * Uses only scalar integer variables (`m`, `n`, `low`, `high`, `mid`, `row`, `col`). No auxiliary arrays are created.

## 5. Edge Cases Handled

1. **Single Element Matrix (`nums = [[5]]`, `target = 5` or `target = 3`):**
   * $m = 1, n = 1 \implies \text{low} = 0, \text{high} = 0, \text{mid} = 0, \text{row} = 0, \text{col} = 0$. Directly checks `nums[0][0]` and returns `true` or `false`.

2. **Single Row (`m = 1`) or Single Column (`n = 1`):**
   * For $m = 1$: `row = mid / n = 0`, `col = mid % n = mid` (behaves identically to 1D binary search).
   * For $n = 1$: `row = mid / 1 = mid`, `col = mid % 1 = 0` (searches vertically down column 0).

3. **Target Smaller Than Minimum or Larger Than Maximum:**
   * `high` drops to `-1` or `low` advances to `m * n`, cleanly exiting the loop and returning `false`.