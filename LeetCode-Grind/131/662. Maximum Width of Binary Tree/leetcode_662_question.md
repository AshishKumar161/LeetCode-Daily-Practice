# 662. Maximum Width of Binary Tree

**Difficulty:** Medium  
**Topics:** Tree, Depth-First Search, Breadth-First Search, Binary Tree  
**Companies:** Amazon, Meta, Google, Microsoft, Bloomberg, Apple  

---

### Problem Statement

Given the `root` of a binary tree, find and return the **maximum width** across all levels of the tree.

The **width** of a single level is measured as the span from its leftmost non-null node to its rightmost non-null node, including any `null` gaps between them that would exist in a complete binary tree at that depth.

The result is guaranteed to fit within a 32-bit signed integer.

---

### Example 1:
```text
          1
        /   \
       3     2
      / \     \
     5   3     9

Input: root = [1,3,2,5,3,null,9]
Output: 4
Explanation: The widest level is the third level [5, 3, null, 9], which spans 4 positions.
```

### Example 2:
```text
            1
          /   \
         3     2
        /       \
       5         9
      /         /
     6         7

Input: root = [1,3,2,5,null,null,9,6,null,7]
Output: 7
Explanation: The widest level is the fourth level [6, null, null, null, null, null, 7], which spans 7 positions.
```

### Example 3:
```text
        1
       / \
      3   2
     /
    5

Input: root = [1,3,2,5]
Output: 2
Explanation: The widest level is the second level [3, 2], which spans 2 positions.
```

---

### Constraints:
- The number of nodes in the tree is in the range $[1, 3000]$.
- $-100 \le \text{Node.val} \le 100$