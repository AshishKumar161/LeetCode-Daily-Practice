# 1539. Kth Missing Positive Number

**Difficulty:** Easy  
**Topics:** Array, Binary Search  
**Companies:** Meta, Amazon, Google, Microsoft, Apple  

---

### Problem Statement

Given an array `arr` of positive integers sorted in a **strictly increasing order**, and an integer `k`.

Return *the* $k^{\text{th}}$ ***positive** integer that is **missing** from this array*.

---

### Example 1:
```text
Input: arr = [2,3,4,7,11], k = 5
Output: 9
Explanation: The missing positive integers are [1,5,6,8,9,10,12,13,...]. The 5th missing positive integer is 9.
```

### Example 2:
```text
Input: arr = [1,2,3,4], k = 2
Output: 6
Explanation: The missing positive integers are [5,6,7,...]. The 2nd missing positive integer is 6.
```

---

### Constraints:
- $1 \le \text{arr.length} \le 1000$
- $1 \le \text{arr}[i] \le 1000$
- $1 \le k \le 1000$
- $\text{arr}[i] < \text{arr}[j]$ for $1 \le i < j \le \text{arr.length}$