# 263. Ugly Number

**Difficulty:** Easy  
**Topics:** Math  
**Companies:** Amazon, Google, Microsoft, Facebook, Bloomberg  

---

### Problem Statement

An **ugly number** is a *positive* integer which does not have a prime factor other than `2`, `3`, and `5`.

Given an integer `n`, return `true` *if* `n` *is an **ugly number***.

---

### Example 1:
```text
Input: n = 6
Output: true
Explanation: 6 = 2 * 3
```

### Example 2:
```text
Input: n = 1
Output: true
Explanation: 1 has no prime factors.
```

### Example 3:
```text
Input: n = 14
Output: false
Explanation: 14 is not ugly since it includes the prime factor 7.
```

---

### Constraints:
- $-2^{31} \le n \le 2^{31} - 1$