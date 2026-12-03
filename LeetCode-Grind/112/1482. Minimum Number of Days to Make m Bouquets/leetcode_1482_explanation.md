# LeetCode 1482: Minimum Number of Days to Make m Bouquets - Detailed Explanation

## 1. Problem Understanding & Core Intuition

* We have $n$ flowers where flower $i$ blooms on day `nums[i]`. We need to form $m$ bouquets, each requiring $k$ **adjacent** bloomed flowers.

* **Impossible Case & Overflow Guard:**

  * Total flowers required is $m \times k$. If $m \times k > n$, it is impossible to form $m$ bouquets regardless of how many days we wait, so we immediately return `-1`.

  * Since $m \le 10^6$ and $k \le 10^5$, their product can reach $10^{11}$, which overflows a 32-bit signed `int`. Casting `(long long)m * k > n` safely avoids overflow.

* **Monotonicity Property (Binary Search on Answer):**

  * If we can make at least $m$ bouquets on day $d$, then we can also make at least $m$ bouquets on every day $> d$ (flowers stay bloomed once they bloom).

  * **Search Space Bounds:**

    * **Lower Bound (`low = 1`):** Minimum possible bloom day is $1$.

    * **Upper Bound (`high = max(nums)`):** On day $\max(\text{nums})$, every flower in the garden has bloomed.

  * We binary search `mid` in $[1, \max(\text{nums})]$:

    * If `bouquet >= m`: Day `mid` is feasible! Save `ans = mid` and search the left half (`high = mid - 1`) to minimize the waiting days.

    * If `bouquet < m`: Too few bouquets formed $\rightarrow$ wait longer by searching the right half (`low = mid + 1`).

---

## 2. Approach 1 (Primary): Optimal Single-Pass Binary Search ($\mathcal{O}(1)$ Space)

### Code Implementation (Code 1)

```cpp
class Solution {
public:
    int minDays(vector<int>& nums, int m, int k) {

        int n = nums.size() ;

        if ((long long)m * k > n)
        {
            return -1 ;
        }

        int low = 1 ;
        int high = 0 ;
        int ans = -1 ;

        for (int i = 0 ; i < n ; i++)
        {
            if (nums[i] > high)
            {
                high = nums[i] ;
            }
        }

        while (low <= high)
        {
            int mid = low + (high - low) / 2 ;

            int count = 0 ;
            int bouquet = 0 ;

            for (int i = 0 ; i < n ; i++)
            {
                if (nums[i] <= mid)
                {
                    count++ ;

                    if (count == k)
                    {
                        bouquet++ ;
                        count = 0 ;
                    }
                }
                else
                {
                    count = 0 ;
                }
            }

            if (bouquet >= m)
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

1. **Direct Streak Counting:**

   * For each candidate day `mid`, traverse `nums` once while tracking `count` (consecutive bloomed flowers) and `bouquet` (completed bouquets).

   * If `nums[i] <= mid`, increment `count`. As soon as `count == k`, we complete a bouquet (`bouquet++`) and reset `count = 0`.

   * If `nums[i] > mid`, the flower has not bloomed yet, breaking adjacency $\rightarrow$ reset `count = 0`.

---

## 3. Approach 2: Binary Search with Auxiliary Bloomed Vector ($\mathcal{O}(n)$ Space)

### Code Implementation (Code 2)

```cpp
class Solution {
public:
    int minDays(vector<int>& nums, int m, int k) {

        int n = nums.size() ;
        int low = 1 ;
        int high = 0 ;
        int ans = -1 ;
        
        if ((long long)m * k > n)
        {
            return -1 ;
        }

        for (int i = 0 ; i < n ; i++)
        {
            if (nums[i] > high)
            {
                high = nums[i] ;
            } 
        }

        while (low <= high)
        {
            int mid = low + (high -  low) / 2 ;
            vector < int > temp ;

            for (int i = 0 ; i < n ; i++)
            {
                if (nums[i] <= mid)
                {
                    temp.push_back(nums[i]) ;
                }
            }

            int count = 0 ;
            int j = 0 ;
            int bouquet = 0 ;

            for (int i = 0 ; i < n ; i++)
            {
                if (j < temp.size() && nums[i] == temp[j])
                {
                    count++ ;
                    j++ ;
                    
                    if (count == k)
                    {
                        bouquet++ ;
                        count = 0 ; 
                    }

                }

                else
                {
                    count = 0 ;
                }

            }

            if (bouquet >= m)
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

### How It Works:

1. Inside each binary search step, collect all bloomed flowers (`nums[i] <= mid`) in order into `vector<int> temp`.

2. Walk through `nums` with a pointer `j` on `temp`:

   * Since every element in `temp` satisfies $\text{temp}[j] \le \text{mid}$ and every unbloomed flower has $\text{nums}[i] > \text{mid}$, `nums[i] == temp[j]` holds **if and only if** flower `i` has bloomed.

   * Increment `count` and `j` on a match (forming a bouquet whenever `count == k`), and reset `count = 0` on a mismatch.

---

## 4. Comprehensive Dry Run

### Test Case 1: `nums = [1, 10, 3, 10, 2]`, `m = 3`, `k = 1`

* `(long long)3 * 1 = 3 <= 5` (possible). `low = 1`, `high = 10`, `ans = -1`.

| Iteration | `low` | `high` | `mid` | Bloomed Pattern (`<= mid`) | `bouquet` | `bouquet >= 3`? | Action | `ans` |
| ----- | ----- | ----- | ----- | ----- | ----- | ----- | ----- | ----- |
| **1** | $1$ | $10$ | $5$ | `[x, _, x, _, x]` | $3$ | **True** | `ans = 5`, `high = 4` | $5$ |
| **2** | $1$ | $4$ | $2$ | `[x, _, _, _, x]` | $2$ | **False** | `low = 3` | $5$ |
| **3** | $3$ | $4$ | $3$ | `[x, _, x, _, x]` | $3$ | **True** | `ans = 3`, `high = 2` | $3$ |

* Loop terminates because `low (3) <= high (2)` is **false**.
* **Final Output:** `ans = 3`.

### Test Case 2 (Adjacency Reset): `nums = [7, 7, 7, 7, 12, 7, 7]`, `m = 2`, `k = 3`

* `(long long)2 * 3 = 6 <= 7` (possible). `low = 1`, `high = 12`, `ans = -1`.

| Iteration | `low` | `high` | `mid` | Bloomed Pattern (`<= mid`) | `bouquet` | `bouquet >= 2`? | Action | `ans` |
| ----- | ----- | ----- | ----- | ----- | ----- | ----- | ----- | ----- |
| **1** | $1$ | $12$ | $6$ | `[_, _, _, _, _, _, _]` | $0$ | **False** | `low = 7` | $-1$ |
| **2** | $7$ | $12$ | $9$ | `[x, x, x, x, _, x, x]` | $1$ | **False** | `low = 10` | $-1$ |
| **3** | $10$ | $12$ | $11$ | `[x, x, x, x, _, x, x]` | $1$ | **False** | `low = 12` | $-1$ |
| **4** | $12$ | $12$ | $12$ | `[x, x, x, x, x, x, x]` | $2$ | **True** | `ans = 12`, `high = 11` | $12$ |

* **Final Output:** `ans = 12`.

---

## 5. Complexity Analysis & Comparison

Let $n = \text{nums.size()}$ and $D = \max(\text{nums}) \le 10^9$.

| Metric | Code 1 (Direct Single-Pass) | Code 2 (Auxiliary `temp` Vector) |
| ----- | ----- | ----- |
| **Time Complexity** | $\mathcal{O}(n \log D)$ | $\mathcal{O}(n \log D)$ |
| **Space Complexity** | $\mathcal{O}(1)$ | $\mathcal{O}(n)$ |
| **Passes per Step** | $1$ pass over `nums` | $2$ passes + vector allocation |
| **Recommendation** | Primary / Optimal | Good alternative, uses extra memory |

---

## 6. Edge Cases Handled

1. **Not Enough Flowers (`m * k > n`):**

   * Immediately caught before binary search using `(long long)m * k > n`, returning `-1`.

2. **Large `m` and `k` Overflow:**

   * Casting `m` to `long long` prevents 32-bit overflow when $m = 10^6$ and $k = 10^5$.

3. **All Flowers Bloom on the Same Day (`nums = [5, 5, 5, 5]`, `m = 2`, `k = 2`):**

   * `low = 1`, `high = 5`. Any `mid < 5` yields `bouquet = 0`; converges to `ans = 5`.