# LeetCode 410: Split Array Largest Sum - Detailed Explanation

## 1. Problem Understanding & Core Intuition

* We need to partition `nums` into $k$ **contiguous, non-empty subarrays** such that the **maximum subarray sum** among the $k$ subarrays is as small as possible.

* **Monotonicity Property (Binary Search on Answer):**

  * Suppose we enforce a maximum allowed sum `capacity` for every subarray.

  * If we can split `nums` into $\le k$ subarrays where each subarray has sum $\le \text{capacity}$, then any larger capacity will also work (and require the same or fewer subarrays).

  * Conversely, if a given `capacity` requires $> k$ subarrays, any smaller capacity will also require $> k$ subarrays.

* **Search Space Bounds:**

  * **Lower Bound (`low = max(nums)`):** Even if we split `nums` into $n$ single-element subarrays, the largest subarray sum is at least the maximum single element in `nums`.

  * **Upper Bound (`high = sum(nums)`):** If $k = 1$, the entire array is one subarray with sum equal to $\sum \text{nums}[i]$.

* **Greedy Subarray Counting (`countSubarray`):**

  * For a candidate maximum sum `mid`, greedily pack as many consecutive elements as possible into the current subarray without exceeding `mid`.

  * Whenever adding `nums[i]` would exceed `mid`, start a new subarray (`count++`) with `sum = nums[i]`.

  * If `count <= k`: `mid` is feasible! Save `ans = mid` and search left (`high = mid - 1`) to minimize the largest sum. Otherwise, `mid` is too small $\rightarrow$ search right (`low = mid + 1`).

## 2. Code Implementation Walkthrough

```
class Solution {
public:
    int splitArray(vector<int>& nums, int k) {
        
        int n = nums.size() ;
        int low = 0 ;
        int high = 0 ;
        int ans = 0 ;
        
        for (int i = 0 ; i < n ; i++)
        {
            low = max(low , nums[i]) ;
            high += nums[i] ;

        }

        while (low <= high)
        {
            int mid = low + (high - low) / 2 ;
            int count = countSubarray(nums , mid) ;

            if (count <= k)
            {
                ans = mid ;
                high = mid - 1 ;
            }

            else 
            {
                low = mid + 1 ;
            }
        }

        return ans ;
    }

    int countSubarray (vector < int >& nums , int capacity)
    {
        int n = nums.size() ;
        int count = 1 ;
        int sum = 0 ;

        for (int i = 0 ; i < n ; i++)
        {
            if (sum + nums[i] <= capacity)
            {
                sum += nums[i] ;
            }

            else 
            {
                count++ ;
                sum = nums[i] ;
            }
        }

        return count ;
    }
};
```

### Detailed Logic Breakdown:

1. **Setting the Search Range (`low` and `high`):**

   * A single pass computes `low = max(nums)` and `high = sum(nums)`.

   * With $n \le 1000$ and $\text{nums}[i] \le 10^6$, the maximum possible sum is $10^9$, which fits safely inside a 32-bit signed `int`.

2. **Helper Function `countSubarray(nums, capacity)`:**

   * Starts with `count = 1` (at least one subarray) and `sum = 0`.

   * Iterates through `nums`:

     * If `sum + nums[i] <= capacity`, adds `nums[i]` to the current subarray.

     * Otherwise, closes the current subarray, increments `count++`, and starts a new subarray with `sum = nums[i]`.

   * Returns the minimum number of subarrays required so that no subarray exceeds `capacity`.

3. **Binary Search Updates:**

   * **`count <= k`:** Feasible split found (if `count < k`, we can always split existing subarrays further into $k$ pieces without increasing the maximum sum). Record `ans = mid` and narrow to `high = mid - 1`.

   * **`count > k`:** Capacity `mid` is too restrictive; increase it with `low = mid + 1`.

## 3. Comprehensive Dry Run

### Test Case 1: `nums = [7, 2, 5, 10, 8]`, `k = 2`

* `low = max(nums) = 10`, `high = sum(nums) = 32`, `ans = 0`

| Iteration | `low` | `high` | `mid` | Greedy Subarray Split | `count` | `count <= 2`? | Action | `ans` |
| ----- | ----- | ----- | ----- | ----- | ----- | ----- | ----- | ----- |
| **1** | $10$ | $32$ | $21$ | `[7, 2, 5]`, `[10, 8]` | $2$ | **True** | `ans = 21`, `high = 20` | $21$ |
| **2** | $10$ | $20$ | $15$ | `[7, 2, 5]`, `[10]`, `[8]` | $3$ | **False** | `low = 16` | $21$ |
| **3** | $16$ | $20$ | $18$ | `[7, 2, 5]`, `[10, 8]` | $2$ | **True** | `ans = 18`, `high = 17` | $18$ |
| **4** | $16$ | $17$ | $16$ | `[7, 2, 5]`, `[10]`, `[8]` | $3$ | **False** | `low = 17` | $18$ |
| **5** | $17$ | $17$ | $17$ | `[7, 2, 5]`, `[10]`, `[8]` | $3$ | **False** | `low = 18` | $18$ |

* Loop terminates because `low (18) <= high (17)` is **false**.

* **Final Output:** `ans = 18`.

### Test Case 2: `nums = [1, 2, 3, 4, 5]`, `k = 2`

* `low = 5`, `high = 15`

* At `mid = 9`: `[1, 2, 3]` (sum $6$) and `[4, 5]` (sum $9$) $\rightarrow$ `count = 2 <= 2` (Valid).

* At `mid = 8`: `[1, 2, 3]` (sum $6$), `[4]` (sum $4$), `[5]` (sum $5$) $\rightarrow$ `count = 3 > 2` (Invalid).

* **Final Output:** `ans = 9`.

## 4. Complexity Analysis

* **Time Complexity:** $\mathcal{O}(n \log S)$

  * Where $n = \text{nums.size()}$ and $S = \sum \text{nums}[i] - \max(\text{nums}) \le 10^9$.

  * Binary search runs at most $\lceil \log_2(10^9) \rceil = 30$ iterations, and each call to `countSubarray` takes $\mathcal{O}(n)$ time.

* **Space Complexity:** $\mathcal{O}(1)$

  * Uses only scalar integer variables (`n`, `low`, `high`, `ans`, `mid`, `count`, `sum`). No extra data structures are allocated.

## 5. Edge Cases Handled

1. **Single Subarray (`k = 1`):**

   * Any `mid < sum(nums)` requires at least $2$ subarrays (`count >= 2 > 1`), so binary search converges to `ans = sum(nums)`.

2. **All Elements Are Zero (`nums = [0, 0, 0]`, `k = 2`):**

   * `low = 0`, `high = 0`, `mid = 0`. `countSubarray` returns `1 <= 2`, setting `ans = 0` and returning `0`.

3. **Each Element in Its Own Subarray (`k == nums.size()`):**

   * `mid = max(nums)` yields `count <= n = k`, so binary search narrows `high` down to `low - 1` and returns `max(nums)`.