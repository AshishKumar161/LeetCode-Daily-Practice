# LeetCode 1283: Find the Smallest Divisor Given a Threshold - Detailed Explanation

## 1. Problem Understanding & Core Intuition

* We need to find the **smallest positive integer** $d$ (`divisor`) such that:

  $$
  \sum_{i=0}^{n-1} \left\lceil \frac{\text{nums}[i]}{d} \right\rceil \le \text{threshold}
  $$

* **Monotonicity Property (Why Binary Search on Answer Works):**
  * As the divisor $d$ **increases**, every term $\left\lceil \frac{\text{nums}[i]}{d} \right\rceil$ either decreases or stays the same, so the total sum **monotonically decreases**.
  * **Search Space Bounds:**
    * **Lower Bound (`low = 1`):** The divisor must be a positive integer ($\ge 1$).
    * **Upper Bound (`high = max(nums)`):** When $d = \max(\text{nums})$, every element satisfies $\left\lceil \frac{\text{nums}[i]}{d} \right\rceil = 1$, producing the minimum possible sum of $n$. Since the constraints guarantee $\text{threshold} \ge n$, `max(nums)` is always a valid divisor.
  * Therefore, we can binary search for the smallest valid `mid` in the range $[1, \max(\text{nums})]$:
    * If the computed sum `answer <= threshold`: `mid` is a valid divisor! Record `ans = mid` and try to find an even smaller valid divisor by searching the left half (`high = mid - 1`).
    * If `answer > threshold`: `mid` is too small (producing too large a sum) $\rightarrow$ discard `mid` and search the right half (`low = mid + 1`).

## 2. Code Implementation Walkthrough

```cpp
class Solution {
public:
    int smallestDivisor(vector<int>& nums, int threshold) {
         
        int n = nums.size() ;
        int low = 1 ;
        int high = n - 1 ;
        int largest = nums[0] ;

        for (int i = 1; i < n; i++)
        {
            if (nums[i] > largest)
            {
                largest = nums[i];
            } 
        }
        
        high = largest ;
        int ans = largest ;
        

        while (low <= high)
        {
            int answer = 0 ;
            int mid = low + (high - low) / 2 ;

            for (int i = 0 ; i < n ; i++)
            {
                if (nums[i] % mid == 0)
                {
                    int temp = nums[i] / mid ;
                    answer += temp ;
                }
                else 
                {
                    int temp = (nums[i] / mid) + 1 ;
                    answer += temp ;
                }
            }

            if (answer <= threshold)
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
};
```

### Detailed Logic Breakdown:

1. **Finding the Upper Bound (`largest`):**
   * Scans `nums` once to find the maximum element `largest`, then sets `high = largest` and initializes `ans = largest`.
2. **Ceiling Division Inside the Inner Loop:**
   * If `nums[i]` is evenly divisible by `mid` (`nums[i] % mid == 0`), the ceiling quotient is exact: `nums[i] / mid`.
   * Otherwise, integer division truncates the remainder, so adding `1` (`(nums[i] / mid) + 1`) gives $\left\lceil \frac{\text{nums}[i]}{\text{mid}} \right\rceil$.
3. **Binary Search Boundary Updates:**
   * **`answer <= threshold`:** Stores `ans = mid` and narrows to `[low, mid - 1]` to minimize the divisor.
   * **`answer > threshold`:** Moves `low = mid + 1` to increase the divisor and reduce the sum.

## 3. Comprehensive Dry Run

### Test Case 1: `nums = [1, 2, 5, 9]`, `threshold = 6`

* `largest = 9`, `low = 1`, `high = 9`, `ans = 9`

| Iteration | `low` | `high` | `mid` | Ceiling Terms $\lceil \text{nums}[i] / \text{mid} \rceil$ | `answer` (Sum) | `answer <= 6`? | Action | `ans` |
| ----- | ----- | ----- | ----- | ----- | ----- | ----- | ----- | ----- |
| **1** | $1$ | $9$ | $5$ | $\lceil 1/5 \rceil + \lceil 2/5 \rceil + \lceil 5/5 \rceil + \lceil 9/5 \rceil = 1 + 1 + 1 + 2$ | $5$ | **True** | `ans = 5`, `high = 4` | $5$ |
| **2** | $1$ | $4$ | $2$ | $1 + 1 + 3 + 5$ | $10$ | **False** | `low = 3` | $5$ |
| **3** | $3$ | $4$ | $3$ | $1 + 1 + 2 + 3$ | $7$ | **False** | `low = 4` | $5$ |
| **4** | $4$ | $4$ | $4$ | $1 + 1 + 2 + 3$ | $7$ | **False** | `low = 5` | $5$ |

* Loop terminates because `low (5) <= high (4)` is **false**.
* **Final Output:** `ans = 5`.

### Test Case 2: `nums = [44, 22, 33, 11, 1]`, `threshold = 5`

* `largest = 44`, `low = 1`, `high = 44`, `ans = 44`
* Since `threshold = 5` equals `nums.length = 5`, every single element must divide down to `1`.
* Any `mid < 44` yields $\lceil 44 / \text{mid} \rceil \ge 2$, making `answer >= 6 > 5`, so `low` keeps moving right until `mid = 44` produces `answer = 5 <= 5`.
* **Final Output:** `ans = 44`.

## 4. Complexity Analysis

* **Time Complexity:** $\mathcal{O}(n \log M)$
  * Finding `largest` takes $\mathcal{O}(n)$ time.
  * Binary search runs over $[1, M]$ where $M = \max(\text{nums}) \le 10^6$, taking at most $\lceil \log_2 M \rceil \le 20$ iterations.
  * Each iteration scans all $n$ elements in $\mathcal{O}(n)$ time, giving $\mathcal{O}(n \log M)$ total time.
* **Space Complexity:** $\mathcal{O}(1)$
  * Uses only scalar integer variables (`n`, `low`, `high`, `largest`, `ans`, `answer`, `mid`, `temp`). No extra data structures are allocated.

## 5. Edge Cases Handled

1. **Threshold Equals Array Length (`threshold == nums.length`):**
   * Every element must evaluate to $1$, so only `divisor = max(nums)` works. Binary search converges to `ans = largest`.
2. **Large Threshold (`threshold >= sum(nums)`):**
   * `divisor = 1` already satisfies `answer <= threshold`. Binary search narrows `high` all the way down to `0` and returns `ans = 1`.
3. **Single Element Array (`nums = [10]`, `threshold = 3`):**
   * `low = 1, high = 10`. Binary search finds `mid = 4` ($\lceil 10 / 4 \rceil = 3 \le 3$) and returns `4`.