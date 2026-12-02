# LeetCode 263: Ugly Number - Detailed Explanation

## 1. Problem Understanding & Core Intuition

* By definition, an **ugly number** must satisfy two conditions:
  1. It must be strictly **positive** ($n > 0$). Zero and negative integers are never ugly numbers.
  2. Its prime factorization can only consist of $2$, $3$, and $5$:

     $$
     n = 2^a \cdot 3^b \cdot 5^c \quad \text{where } a, b, c \ge 0
     $$

* **Core Strategy (Repeated Prime Factor Stripping):**
  * If we repeatedly divide $n$ by $2$ while it is divisible by $2$, then by $3$ while it is divisible by $3$, and finally by $5$ while it is divisible by $5$, we completely strip away $2^a$, $3^b$, and $5^c$.
  * Once all factors of $2$, $3$, and $5$ have been removed:
    * If $n$ had **no other prime factors**, the remaining quotient must be exactly $1$ (`n == 1` $\rightarrow$ `true`).
    * If $n$ contained **any other prime factor** (like $7, 11, 13, \dots$), that factor remains untouched, leaving $n > 1$ (`n == 1` $\rightarrow$ `false`).

## 2. Code Implementation Walkthrough

```cpp
class Solution {
public:
    bool isUgly(int n) {
        
        if (n <= 0)
        {
            return false ;
        }

        while (n % 2 == 0)
        {
            n = n / 2 ;
        }

        while (n % 3 == 0)
        {
            n = n / 3 ;
        }

        while (n % 5 == 0)
        {
            n = n / 5 ;
        }

        return n == 1 ;
    }
};
```

### Detailed Execution Flow:

1. **Non-Positive Guard (`if (n <= 0)`):**
   * Immediately returns `false` for `0` and all negative integers.
   * This check is also essential to prevent an **infinite loop** when `n == 0` (since `0 % 2 == 0` is always true and `0 / 2` remains `0`).
2. **Stripping Allowed Factors (`2`, `3`, `5`):**
   * `while (n % 2 == 0) n = n / 2;` removes all factors of $2$.
   * `while (n % 3 == 0) n = n / 3;` removes all factors of $3$.
   * `while (n % 5 == 0) n = n / 5;` removes all factors of $5$.
   * Note that the order of the three `while` loops does not matter because multiplication is commutative.
3. **Final Check (`return n == 1;`):**
   * Returns `true` if and only if $n$ has been completely reduced to $1$.

## 3. Comprehensive Dry Run

### Test Case 1: `n = 6` (Ugly Number)

| Step | Loop Checked | Condition | Action | Updated `n` |
| ----- | ----- | ----- | ----- | ----- |
| **Start** | `n <= 0` | `6 <= 0` (False) | Proceed | $6$ |
| **1** | `while (n % 2 == 0)` | `6 % 2 == 0` (True) | `n = 6 / 2` | $3$ |
| **2** | `while (n % 2 == 0)` | `3 % 2 == 0` (False) | Exit loop | $3$ |
| **3** | `while (n % 3 == 0)` | `3 % 3 == 0` (True) | `n = 3 / 3` | $1$ |
| **4** | `while (n % 3 == 0)` | `1 % 3 == 0` (False) | Exit loop | $1$ |
| **5** | `while (n % 5 == 0)` | `1 % 5 == 0` (False) | Exit loop | $1$ |

* **Final Check:** `n == 1` $\rightarrow$ `1 == 1` is **`true`**.

### Test Case 2: `n = 14` (Not an Ugly Number)

| Step | Loop Checked | Condition | Action | Updated `n` |
| ----- | ----- | ----- | ----- | ----- |
| **Start** | `n <= 0` | `14 <= 0` (False) | Proceed | $14$ |
| **1** | `while (n % 2 == 0)` | `14 % 2 == 0` (True) | `n = 14 / 2` | $7$ |
| **2** | `while (n % 2 == 0)` | `7 % 2 == 0` (False) | Exit loop | $7$ |
| **3** | `while (n % 3 == 0)` | `7 % 3 == 0` (False) | Exit loop | $7$ |
| **4** | `while (n % 5 == 0)` | `7 % 5 == 0` (False) | Exit loop | $7$ |

* **Final Check:** `n == 1` $\rightarrow$ `7 == 1` is **`false`** (prime factor $7$ remains).

## 4. Complexity Analysis

* **Time Complexity:** $\mathcal{O}(\log n)$
  * Every successful iteration divides `n` by at least $2$.
  * Therefore, the total number of divisions across all three `while` loops combined is bounded above by $\lfloor \log_2 n \rfloor$. For a 32-bit signed integer ($n \le 2^{31} - 1$), the loops perform at most $30$ divisions.
* **Space Complexity:** $\mathcal{O}(1)$
  * Modifies the parameter `n` directly in-place using no extra variables or data structures.

## 5. Edge Cases Handled

1. **Zero (`n = 0`):**
   * Caught immediately by `if (n <= 0)`, safely returning `false` without entering an infinite loop.
2. **Negative Numbers (`n = -6` or `n = -2147483648`):**
   * Even though $6$ is ugly, negative numbers violate the "positive integer" requirement; `if (n <= 0)` immediately returns `false`.
3. **One (`n = 1`):**
   * Skips all three `while` loops and evaluates `1 == 1`, returning `true` ($1 = 2^0 \cdot 3^0 \cdot 5^0$ has no disallowed prime factors).
4. **Pure Powers of 2, 3, or 5 (`n = 32`, `n = 27`, `n = 125`):**
   * A single `while` loop reduces `n` all the way to `1`, returning `true`.