# 74. Search a 2D Matrix

**Difficulty:** Medium  
**Topics:** Array, Binary Search, Matrix  
**Companies:** Amazon, Microsoft, Meta, Google, Bloomberg, Apple, Goldman Sachs  

---

### Problem Statement

You are given an `m x n` integer matrix `matrix` with the following two properties:

- Each row is sorted in non-decreasing order.
- The first integer of each row is greater than the last integer of the previous row.

Given an integer `target`, return `true` *if* `target` *is in* `matrix` *or* `false` *otherwise*.

You must write a solution in $\mathcal{O}(\log(m \times n))$ time complexity.

---

### Example 1:
```text
+----+----+----+----+
|  1 | [3]|  5 |  7 |
+----+----+----+----+
| 10 | 11 | 16 | 20 |
+----+----+----+----+
| 23 | 30 | 34 | 60 |
+----+----+----+----+

Input: matrix = [[1,3,5,7],[10,11,16,20],[23,30,34,60]], target = 3
Output: true
Explanation: Target 3 is found at matrix[0][1].
```

### Example 2:
```text
+----+----+----+----+
|  1 |  3 |  5 |  7 |
+----+----+----+----+
| 10 | 11 | 16 | 20 |
+----+----+----+----+
| 23 | 30 | 34 | 60 |
+----+----+----+----+

Input: matrix = [[1,3,5,7],[10,11,16,20],[23,30,34,60]], target = 13
Output: false
Explanation: Target 13 does not exist in the matrix.
```

---

### Constraints:
- $m == \text{matrix.length}$
- $n == \text{matrix}[i].\text{length}$
- $1 \le m, n \le 100$
- $-10^4 \le \text{matrix}[i][j], \text{target} \le 10^4$