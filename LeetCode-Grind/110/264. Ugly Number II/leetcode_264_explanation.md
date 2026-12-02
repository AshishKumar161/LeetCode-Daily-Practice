# LeetCode 264: Ugly Number II - Detailed Explanation

## 1. Problem Understanding & Core Intuition

* An **ugly number** is a positive integer of the form $2^a \cdot 3^b \cdot 5^c$ ($a, b, c \ge 0$). We need to find the $n^{\text{th}}$ ugly number in ascending order for $1 \le n \le 1690$.
* A naive trial-division loop checking every integer $1, 2, 3, \dots$ up to the $1690^{\text{th}}$ ugly number ($2,123,366,400$) would be far too slow due to expensive integer division (`/` and `%`) instructions.
* This solution optimizes trial-checking to run in milliseconds using **four low-level mathematical and algorithmic optimizations**:

  1. **Division-Free Factor Stripping (Modular Multiplicative Inverse):**
     * In 32-bit unsigned arithmetic ($\pmod{2^{32}}$), multiplying by the modular inverse of $3$ (`0xAAAAAAABu`, since $3 \times \text{0xAAAAAAAB} \equiv 1 \pmod{2^{32}}$) computes $i / 3$ whenever $3 \mid i$.
     * Furthermore, $3 \mid i$ **if and only if** $(i \times \text{0xAAAAAAABu}) \le \lfloor (2^{32} - 1) / 3 \rfloor = \text{0x55555555u}$.
     * Similarly, for $5$, the modular inverse is `0xCCCCCCCDu` and the divisibility threshold is $\lfloor (2^{32} - 1) / 5 \rfloor = \text{0x33333333u}$.
     * This replaces slow CPU division/modulo instructions with a single fast multiplication and comparison!

  2. **Bitwise Power-of-Two Check (`isPow2`):**
     * After stripping all factors of $3$ and $5$, a positive integer is ugly if and only if it is a power of $2$.
     * `(i & (i - 1)) == 0` checks this in $\mathcal{O}(1)$ with two bitwise operations instead of a `while (i % 2 == 0)` loop.

  3. **Mod-30 Wheel Factorization ($30 = 2 \times 3 \times 5$):**
     * Every block of $30$ numbers `[30k, 30k + 29]` has $12$ offsets coprime to $30$ (`+1, +7, +11, +13, +17, +19, +23, +29`, plus offsets whose only factor is outside `{2, 3, 5}`—wait: `+1, +7, +11, +13, +17, +19, +23, +29` are coprime to $30$, and `+14, +22, +26, +28` are $2 \times \text{coprime}$? Wait: `+14, +22, +26, +28` are NOT powers of 2 and have no factor of 3 or 5, so they can never be ugly!).
     * Only **18 offsets** out of every 30 can possibly be ugly, and for each offset we know *in advance* which of $\{2, 3, 5\}$ can divide it, allowing us to pre-divide out the known factor (e.g., $30k + 6 = 6(5k + 1)$ only needs `strip3` and `isPow2` on $5k + 1$).

  4. **Static Caching Across Test Cases:**
     * `static vector<int> ans` and `static unsigned int k` persist across multiple LeetCode test case calls, so the sequence is only computed up to the maximum `n` requested once.

## 2. Code Implementation Walkthrough

```cpp
#pragma GCC optimize("O3,unroll-loops")

class Solution {
    // Same as: while (i % 3 == 0) i /= 3; (divides & checks in 1 multiply)
    static inline unsigned int strip3(unsigned int i) {
        while (true) {
            unsigned int q = i * 0xAAAAAAABu;
            if (q > 0x55555555u) return i;
            i = q;
        }
    }

    // Same as: while (i % 5 == 0) i /= 5; (divides & checks in 1 multiply)
    static inline unsigned int strip5(unsigned int i) {
        while (true) {
            unsigned int q = i * 0xCCCCCCCDu;
            if (q > 0x33333333u) return i;
            i = q;
        }
    }

    // Same as: stripping all factors of 2 and checking if i == 1
    static inline bool isPow2(unsigned int i) {
        return (i & (i - 1)) == 0;
    }

public:
    int nthUglyNumber(int n) {
        static vector<int> ans;
        static unsigned int k = 1;

        if (ans.empty()) {
            ans.reserve(1700);
            for (unsigned int c = 1; c < 30; c++) {
                if (isPow2(strip5(strip3(c)))) {
                    ans.push_back(c);
                }
            }
        }

        while (ans.size() < static_cast<size_t>(n)) {
            unsigned int base = 30 * k;

            // Only check offsets mod 30 that can possibly be ugly,
            // and only divide by the factors (2, 3, 5) that can divide them
            if (isPow2(strip5(strip3(k))))      ans.push_back(base);      // +0  (2,3,5)
            if (isPow2(base + 2))               ans.push_back(base + 2);  // +2  (2)
            if (strip3(10 * k + 1) == 1)        ans.push_back(base + 3);  // +3  (3)
            if (isPow2(base + 4))               ans.push_back(base + 4);  // +4  (2)
            if (strip5(6 * k + 1) == 1)         ans.push_back(base + 5);  // +5  (5)
            if (isPow2(strip3(5 * k + 1)))      ans.push_back(base + 6);  // +6  (2,3)
            if (isPow2(base + 8))               ans.push_back(base + 8);  // +8  (2)
            if (strip3(10 * k + 3) == 1)        ans.push_back(base + 9);  // +9  (3)
            if (isPow2(strip5(3 * k + 1)))      ans.push_back(base + 10); // +10 (2,5)
            if (isPow2(strip3(5 * k + 2)))      ans.push_back(base + 12); // +12 (2,3)
            if (strip5(strip3(2 * k + 1)) == 1) ans.push_back(base + 15); // +15 (3,5)
            if (isPow2(base + 16))              ans.push_back(base + 16); // +16 (2)
            if (isPow2(strip3(5 * k + 3)))      ans.push_back(base + 18); // +18 (2,3)
            if (isPow2(strip5(3 * k + 2)))      ans.push_back(base + 20); // +20 (2,5)
            if (strip3(10 * k + 7) == 1)        ans.push_back(base + 21); // +21 (3)
            if (isPow2(strip3(5 * k + 4)))      ans.push_back(base + 24); // +24 (2,3)
            if (strip5(6 * k + 5) == 1)         ans.push_back(base + 25); // +25 (5)
            if (strip3(10 * k + 9) == 1)        ans.push_back(base + 27); // +27 (3)

            k++;
        }

        return ans[n - 1];
    }
};
```

### Detailed Execution Flow:

1. **Initialization (`c = 1` to `29`):**
   * On the very first call (`ans.empty()`), pre-allocates capacity for $1700$ elements and populates all ugly numbers in $[1, 29]$:
     `[1, 2, 3, 4, 5, 6, 8, 9, 10, 12, 15, 16, 18, 20, 24, 25, 27]` ($17$ numbers).
2. **Mod-30 Wheel Loop (`while (ans.size() < n)`):**
   * Processes numbers in chunks of $30$ starting at `base = 30 * k` ($k = 1, 2, \dots$).
   * Each of the $18$ candidate offsets is checked in strictly ascending order, guaranteeing `ans` remains sorted:
     * **Pure power-of-2 offsets (`+2, +4, +8, +16`):** Cannot be divisible by $3$ or $5$, so only `isPow2(base + offset)` is needed.
     * **Pure power-of-3 offsets (`+3, +9, +21, +27`):** Odd and not divisible by $5$; factoring out $3$ leaves $10k + r$, so we check `strip3(...) == 1`.
     * **Pure power-of-5 offsets (`+5, +25`):** Odd and not divisible by $3$; factoring out $5$ leaves $6k + r$, so we check `strip5(...) == 1`.
     * **Mixed offsets (`+0, +6, +10, +12, +15, +18, +20, +24`):** Factor out the known GCD with $30$ and apply only the relevant `strip3`, `strip5`, and `isPow2` checks.
3. **Return:**
   * Returns `ans[n - 1]` (0-indexed).

## 3. Comprehensive Dry Run

### Test Case 1: `n = 10`

* `ans.empty()` is `true` $\rightarrow$ runs initialization loop for $c \in [1, 29]$:
  * `ans = [1, 2, 3, 4, 5, 6, 8, 9, 10, 12, 15, 16, 18, 20, 24, 25, 27]` (`ans.size() = 17`).
* `while (ans.size() < 10)` is immediately `false` ($17 < 10$ is false).
* Returns `ans[9] = 12`.

### Test Case 2: First Wheel Iteration (`k = 1`, `base = 30`)

| Offset | Value (`30 + offset`) | Expression Checked | Result | Added to `ans`? |
| ----- | ----- | ----- | ----- | ----- |
| `+0` | `30` | `isPow2(strip5(strip3(1)))` $\rightarrow$ `isPow2(1)` | **True** | Yes (`30`) |
| `+2` | `32` | `isPow2(32)` | **True** | Yes (`32`) |
| `+3` | `33` | `strip3(11) == 1` | False | No |
| `+4` | `34` | `isPow2(34)` | False | No |
| `+5` | `35` | `strip5(7) == 1` | False | No |
| `+6` | `36` | `isPow2(strip3(6))` $\rightarrow$ `isPow2(2)` | **True** | Yes (`36`) |
| `+8` | `38` | `isPow2(38)` | False | No |
| `+9` | `39` | `strip3(13) == 1` | False | No |
| `+10` | `40` | `isPow2(strip5(4))` $\rightarrow$ `isPow2(4)` | **True** | Yes (`40`) |
| `+12` | `42` | `isPow2(strip3(7))` $\rightarrow$ `isPow2(7)` | False | No |
| `+15` | `45` | `strip5(strip3(3)) == 1` $\rightarrow$ `1 == 1` | **True** | Yes (`45`) |
| `+16` | `46` | `isPow2(46)` | False | No |
| `+18` | `48` | `isPow2(strip3(8))` $\rightarrow$ `isPow2(8)` | **True** | Yes (`48`) |
| `+20` | `50` | `isPow2(strip5(5))` $\rightarrow$ `isPow2(1)` | **True** | Yes (`50`) |
| `+21` | `51` | `strip3(17) == 1` | False | No |
| `+24` | `54` | `isPow2(strip3(9))` $\rightarrow$ `isPow2(1)` | **True** | Yes (`54`) |
| `+25` | `55` | `strip5(11) == 1` | False | No |
| `+27` | `57` | `strip3(19) == 1` | False | No |

* Appended for $k = 1$: `[30, 32, 36, 40, 45, 48, 50, 54]`.

## 4. Complexity Analysis

* **Time Complexity:** $\mathcal{O}(U_n)$ amortized across all queries, where $U_n$ is the value of the $n^{\text{th}}$ ugly number.
  * For $n \le 1690$, $U_{1690} = 2,123,366,400$, requiring $k \approx 7.08 \times 10^7$ wheel iterations in the worst case. Because each iteration uses branch-friendly, division-free 32-bit multiplications and bitwise ops (and `ans` is cached statically), subsequent calls for smaller or equal `n` run in $\mathcal{O}(1)$ time.
* **Space Complexity:** $\mathcal{O}(n)$
  * The static `ans` vector stores at most $n + 17$ integers (reserved to $1700$ integers $\approx 6.8\text{ KB}$).

## 5. Edge Cases Handled

1. **Minimum Input (`n = 1`):**
   * Initialization loop adds `1` at `ans[0]`, skips the `while` loop, and returns `ans[0] = 1`.
2. **Maximum Constraint (`n = 1690`):**
   * $U_{1690} = 2,123,366,400 < 2^{31} - 1$ (`2,147,483,647`), so using `unsigned int` for `base` and `k` safely avoids any signed 32-bit overflow during intermediate arithmetic (`base + 27`).
3. **Repeated Calls with Varying `n`:**
   * Because `ans` and `k` are `static`, calling `nthUglyNumber(100)` followed by `nthUglyNumber(50)` returns `ans[49]` immediately in $\mathcal{O}(1)$ without recomputing.