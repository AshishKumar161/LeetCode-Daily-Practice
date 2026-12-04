# LeetCode 1539: Kth Missing Positive Number - Detailed Explanation

## 1. Problem Understanding & Core Intuition

* We are given a strictly increasing array `nums` of positive integers and need to find the $k^{\text{th}}$ missing positive integer.

* **Counting Missing Numbers at Any Index `mid`:**

  * If no positive integers were missing up to index `mid`, the value at `nums[mid]` would be exactly `mid + 1` (since arrays are 0-indexed: index $0 \rightarrow 1$, index $1 \rightarrow 2$, etc.).

  * Therefore, the exact number of positive integers missing *before* `nums[mid]` is:

    $$
    \text{missing}(\text{mid}) = \text{nums}[\text{mid}] - (\text{mid} + 1)
    $$

* **Monotonicity Property (Why Binary Search Works):**

  * Because `nums` is strictly increasing, `missing(mid)` is **monotonically non-decreasing** as `mid` increases.

  * We want to find the first index where `missing(mid) >= k` (or equivalently, the boundary where `low` points to the first index with at least $k$ missing numbers before it):

    * If `temp < k`: Fewer than $k$ numbers are missing up to `mid`, so the $k^{\text{th}}$ missing number must lie to the right $\rightarrow$ `low = mid + 1`.

    * If `temp >= k`: At least $k$ numbers are missing up to `mid`, so the $k^{\text{th}}$ missing number lies to the left $\rightarrow$ `high = mid - 1`.

* **Why `return low + k` Always Gives the Exact Answer:**

  * When the `while (low <= high)` loop terminates, `low` is the exact count of array elements that are **smaller than** the $k^{\text{th}}$ missing positive integer.

  * Since there are `low` present numbers and `k` missing numbers up to (and including) the answer, the $k^{\text{th}}$ missing positive integer is simply:

    $$
    \text{Answer} = \text{low} + k
    $$

## 2. Code Implementation Walkthrough

```cpp
class Solution {
public:
    int findKthPositive(vector<int>& nums, int k) {
        
        int n = nums.size() ;
        int low = 0 ;
        int high = n - 1 ;

        while (low <= high)
        {
            int mid = low + (high - low) / 2 ;
            int temp = nums[mid] - (mid + 1) ;

            if (temp < k)
            {
                low = mid + 1 ;
            }

            else
            {
                high = mid - 1 ;
            }

        }

        return low + k ;

    }
};
```

### Detailed Logic Breakdown:

1. **Initialization:**

   * `low = 0`, `high = n - 1`: Search over all valid indices of `nums`.

2. **Missing Count Computation:**

   * `temp = nums[mid] - (mid + 1)` calculates how many positive integers are missing before `nums[mid]`.

3. **Binary Search Updates:**

   * **`temp < k`:** Not enough missing numbers yet; move `low = mid + 1`.

   * **`temp >= k`:** Enough (or too many) missing numbers; move `high = mid - 1`.

4. **Final Formula (`return low + k`):**

   * At loop exit (`low > high`), `low` represents the number of elements in `nums` preceding the $k^{\text{th}}$ missing number. Adding `k` yields the exact missing value.

## 3. Comprehensive Dry Run

### Test Case 1: `nums = [2, 3, 4, 7, 11]`, `k = 5`

* Initial state: $n = 5$, `low = 0`, `high = 4`

| Iteration | `low` | `high` | `mid` | `nums[mid]` | `temp = nums[mid] - (mid + 1)` | `temp < 5`? | Boundary Update | 
| ----- | ----- | ----- | ----- | ----- | ----- | ----- | ----- | 
| **1** | $0$ | $4$ | $2$ | `4` | $4 - 3 = 1$ | **True** | `low = mid + 1 = 3` | 
| **2** | $3$ | $4$ | $3$ | `7` | $7 - 4 = 3$ | **True** | `low = mid + 1 = 4` | 
| **3** | $4$ | $4$ | $4$ | `11` | $11 - 5 = 6$ | **False** | `high = mid - 1 = 3` | 

* Loop terminates because `low (4) <= high (3)` is **false**.

* **Final Return Value:** `low + k = 4 + 5 = 9`.

### Test Case 2: `nums = [1, 2, 3, 4]`, `k = 2` (Missing Numbers After Array End)

* Initial state: $n = 4$, `low = 0`, `high = 3`

| Iteration | `low` | `high` | `mid` | `nums[mid]` | `temp = nums[mid] - (mid + 1)` | `temp < 2`? | Boundary Update | 
| ----- | ----- | ----- | ----- | ----- | ----- | ----- | ----- | 
| **1** | $0$ | $3$ | $1$ | `2` | $2 - 2 = 0$ | **True** | `low = 2` | 
| **2** | $2$ | $3$ | $2$ | `3` | $3 - 3 = 0$ | **True** | `low = 3` | 
| **3** | $3$ | $3$ | $3$ | `4` | $4 - 4 = 0$ | **True** | `low = 4` | 

* Loop terminates because `low (4) <= high (3)` is **false**.

* **Final Return Value:** `low + k = 4 + 2 = 6`.

## 4. Complexity Analysis

* **Time Complexity:** $\mathcal{O}(\log n)$

  * Standard binary search over the $n$ elements of `nums`, halving the search space on each iteration.

* **Space Complexity:** $\mathcal{O}(1)$

  * Uses only primitive integer variables (`n`, `low`, `high`, `mid`, `temp`). No extra memory is allocated.

## 5. Edge Cases Handled

1. **$k^{\text{th}}$ Missing Number Is Before `nums[0]` (e.g., `nums = [5, 6, 7]`, `k = 2`):**

   * `temp` is always $\ge 4 \ge k$, so `high` moves all the way down to `-1` while `low` stays `0`.

   * Returns `low + k = 0 + 2 = 2`.

2. **$k^{\text{th}}$ Missing Number Is Beyond `nums[n - 1]` (e.g., `nums = [1, 2, 3, 4]`, `k = 2`):**

   * `low` advances to `n` (`4`). Returns `n + k = 6`.

3. **Single Element Array (`nums = [2]`, `k = 1`):**

   * `mid = 0`, `temp = 2 - 1 = 1` (not `< 1`) $\rightarrow$ `high = -1`. Returns `0 + 1 = 1`.