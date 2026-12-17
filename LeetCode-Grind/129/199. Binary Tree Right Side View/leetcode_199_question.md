# 199. Binary Tree Right Side View

**Difficulty:** Medium  
**Topics:** Tree, Depth-First Search, Breadth-First Search, Binary Tree  
**Companies:** Meta, Amazon, Google, Microsoft, Bloomberg, Apple, ByteDance  

---

### Problem Statement

Given the `root` of a binary tree, imagine yourself standing on the **right side** of it, return *the values of the nodes you can see ordered from top to bottom*.

---

### Example 1:
```text
        1        <---
       / \
      2   3      <---
       \   \
        5   4    <---

Input: root = [1,2,3,null,5,null,4]
Output: [1,3,4]
```

### Example 2:
```text
        1        <---
       / \
      2   3      <---
     /
    4            <---
   /
  5              <---

Input: root = [1,2,3,4,null,null,null,5]
Output: [1,3,4,5]
```

### Example 3:
```text
      1          <---
       \
        3        <---

Input: root = [1,null,3]
Output: [1,3]
```

### Example 4:
```text
Input: root = []
Output: []
```

---

### Constraints:
- The number of nodes in the tree is in the range $[0, 100]$.
- $-100 \le \text{Node.val} \le 100$