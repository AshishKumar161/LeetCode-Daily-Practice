# LeetCode 100: Same Tree - Detailed Explanation

## 1. Problem Understanding & Core Intuition

* Two binary trees `p` and `q` are considered **the same** if and only if:

  1. They have the **exact same structure** (every left/right child exists in the same positions).

  2. Every pair of corresponding nodes holds the **exact same value**.

* We can solve this cleanly in two ways:

  1. **Approach 1 (Preorder Serialization with Null Markers):** Serialize both trees into vectors using Preorder DFS (`Root -> Left -> Right`), recording a sentinel value (`INT_MIN`) whenever a `NULL` pointer is reached. Including `NULL` markers uniquely encodes the tree's structure, so comparing `ans1 == ans2` verifies both structure and values.

  2. **Approach 2 (Direct Simultaneous DFS — Optimal):** Traverse both trees at the same time, comparing `p` and `q` node-by-node. This avoids allocating extra vectors and short-circuits immediately on the very first structural or value mismatch.

## 2. Approach 1: Preorder Serialization with Sentinel Markers ($\mathcal{O}(n)$ Space)

### Code Implementation (Code 1)

```cpp
class Solution {
public:
    bool isSameTree(TreeNode* p, TreeNode* q) {
        vector < int > ans1 ;
        vector < int > ans2 ;
        
        preorder (p , ans1) ;
        preorder (q , ans2) ;

        return ans1 == ans2 ;
    }

    void preorder (TreeNode* root , vector < int >& ans)
    {
        if (root == NULL)
        {
            ans.push_back(INT_MIN) ;
            return ;
        }

        ans.push_back(root -> val) ;

        preorder (root -> left , ans) ;
        preorder (root -> right , ans) ;


    }
};
```

### Detailed Logic Breakdown:

1. **Why `INT_MIN` Is Necessary:**

   * Without recording `NULL` markers, two structurally different trees like `[1, 2]` and `[1, null, 2]` would both produce the preorder sequence `[1, 2]`.

   * Since node values are bounded by $[-10^4, 10^4]$, `INT_MIN` ($-2^{31}$) can never collide with a valid node value and safely marks every `NULL` child.

2. **Vector Comparison (`return ans1 == ans2 ;`):**

   * `std::vector::operator==` checks that both vectors have the same length and identical elements at every index.

## 3. Approach 2 (Primary / Optimal): Direct Simultaneous Recursive DFS ($\mathcal{O}(h)$ Space)

### Code Implementation (Code 2)

```cpp
class Solution {
public:
    bool isSameTree(TreeNode* p, TreeNode* q) {
        
        if (p == NULL && q == NULL) {
            return true;
        }

        if (p == NULL || q == NULL) {
            return false;
        }

        if (p->val != q->val) {
            return false;
        }

        return isSameTree(p->left, q->left) &&
               isSameTree(p->right, q->right);
    }
};
```

### Detailed Logic Breakdown:

1. **Both Null (`p == NULL && q == NULL`):** Both subtrees ended at the same spot $\rightarrow$ structurally identical here, return `true`.

2. **One Null (`p == NULL || q == NULL`):** One tree has a node where the other has `NULL` $\rightarrow$ structural mismatch, return `false`.

3. **Value Mismatch (`p->val != q->val`):** Both nodes exist, but their values differ $\rightarrow$ return `false`.

4. **Recursive Check (`&&`):** Both the left subtrees **and** right subtrees must match. Because `&&` short-circuits, if the left subtrees differ, the right subtrees are not even visited.

## 4. Comprehensive Dry Run

### Test Case 1: `p = [1, 2]`, `q = [1, null, 2]` (Structural Mismatch)

```text
    1           1
   /             \
  2               2
```

* **Approach 1 (Serialization):**

  * `ans1` from `p`: `[1, 2, INT_MIN, INT_MIN, INT_MIN]`

  * `ans2` from `q`: `[1, INT_MIN, 2, INT_MIN, INT_MIN]`

  * `ans1 == ans2` $\rightarrow$ **`false`** (differs at index $1$: `2 != INT_MIN`).

* **Approach 2 (Simultaneous DFS):**

| Step | Call `(p, q)` | Check | Result | 
| ----- | ----- | ----- | ----- | 
| **1** | `(1, 1)` | Both non-null, `1 == 1` | Recurse left `(2, NULL)` | 
| **2** | `(2, NULL)` | `p == NULL \|\| q == NULL` is **True** | Return **`false`** | 
| **3** | `(1, 1)` | `false && ...` short-circuits | Return **`false`** | 

### Test Case 2: `p = [1, 2, 3]`, `q = [1, 2, 3]` (Identical Trees)

| Step | Call `(p, q)` | Check | Result | 
| ----- | ----- | ----- | ----- | 
| **1** | `(1, 1)` | `1 == 1` | Check `(2, 2)` and `(3, 3)` | 
| **2** | `(2, 2)` | `2 == 2`, children are `(NULL, NULL)` | Return **`true`** | 
| **3** | `(3, 3)` | `3 == 3`, children are `(NULL, NULL)` | Return **`true`** | 
| **4** | `(1, 1)` | `true && true` | Return **`true`** | 

## 5. Complexity Analysis & Comparison

Let $n$ be the number of nodes and $h$ be the height of the trees.

| Metric | Code 1 (Preorder Serialization) | Code 2 (Simultaneous DFS) | 
| ----- | ----- | ----- | 
| **Time Complexity** | $\mathcal{O}(n)$ — always traverses both trees completely | $\mathcal{O}(\min(n_p, n_q))$ — short-circuits on first mismatch | 
| **Space Complexity** | $\mathcal{O}(n)$ — stores two vectors of size $2n + 1$ plus recursion stack | $\mathcal{O}(h)$ — recursion stack only ($\mathcal{O}(\log n)$ balanced, $\mathcal{O}(n)$ skewed) | 
| **Recommendation** | Good intuitive alternative | Primary / Optimal | 

## 6. Edge Cases Handled

1. **Both Trees Empty (`p = NULL`, `q = NULL`):**

   * Code 1: Both vectors are `[INT_MIN]` $\rightarrow$ returns `true`.

   * Code 2: Hits `p == NULL && q == NULL` immediately $\rightarrow$ returns `true`.

2. **One Tree Empty (`p = [1]`, `q = NULL`):**

   * Code 1: `[1, INT_MIN, INT_MIN] != [INT_MIN]` $\rightarrow$ returns `false`.

   * Code 2: Hits `p == NULL || q == NULL` immediately $\rightarrow$ returns `false`.