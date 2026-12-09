# LeetCode 144: Binary Tree Preorder Traversal - Detailed Explanation

## 1. Problem Understanding & Core Intuition

* We are given the `root` of a binary tree and need to return a list of all node values visited in **Preorder** sequence.

* **Preorder Traversal Rule (`Root -> Left -> Right`):**

  1. Visit (record) the **current node's value** first.

  2. Recursively traverse the **left subtree**.

  3. Recursively traverse the **right subtree**.

* **Why Recursion Fits Naturally:**

  * A binary tree is recursively defined—every child pointer is itself the root of a smaller binary tree.

  * Passing the result vector `ans` **by reference** (`vector < int > & ans`) ensures all recursive calls append directly to the same vector in $\mathcal{O}(1)$ amortized time without making copies.

## 2. Code Implementation Walkthrough

```cpp
class Solution {
public:
    vector<int> preorderTraversal(TreeNode* root) {
        vector < int > ans ;
        preorder (root , ans) ;
        return ans ;
    }

    void preorder (TreeNode* root , vector < int > & ans)
    {
        if (root == NULL)
        {
            return ;
        }

        ans.push_back(root -> val) ;
        preorder (root -> left , ans) ;
        preorder (root -> right , ans) ;
    }
};
```

### Detailed Logic Breakdown:

1. **Wrapper Function (`preorderTraversal`):**

   * Initializes an empty `vector < int > ans`.

   * Invokes the recursive helper `preorder(root, ans)` to fill `ans` in-place.

   * Returns `ans`.

2. **Base Case (`if (root == NULL) return;`):**

   * Stops recursion immediately when reaching an empty subtree (`NULL`).

3. **Recursive Steps (`Root -> Left -> Right`):**

   * `ans.push_back(root -> val);` records the current node's value immediately upon visiting it.

   * `preorder(root -> left, ans);` traverses the entire left subtree.

   * `preorder(root -> right, ans);` traverses the entire right subtree.

## 3. Comprehensive Dry Run

### Test Case 1: `root = [1, null, 2, 3]`

```text
  1
   \
    2
   /
  3
```

| Step | Current Call | Action | `ans` After Step |
| :---: | :--- | :--- | :--- |
| **1** | `preorder(1)` | Push `1` into `ans`, go left $\rightarrow$ `preorder(NULL)` | `[1]` |
| **2** | `preorder(NULL)` | Base case $\rightarrow$ return to `1` | `[1]` |
| **3** | `preorder(1)` | Go right $\rightarrow$ `preorder(2)` | `[1]` |
| **4** | `preorder(2)` | Push `2` into `ans`, go left $\rightarrow$ `preorder(3)` | `[1, 2]` |
| **5** | `preorder(3)` | Push `3` into `ans`, go left $\rightarrow$ `preorder(NULL)` (returns) | `[1, 2, 3]` |
| **6** | `preorder(3)` | Go right $\rightarrow$ `preorder(NULL)` (returns to `2`) | `[1, 2, 3]` |
| **7** | `preorder(2)` | Go right $\rightarrow$ `preorder(NULL)` (returns to `1`) | `[1, 2, 3]` |
| **8** | `preorder(1)` | All calls finished $\rightarrow$ return `ans` | `[1, 2, 3]` |

* **Final Output:** `[1, 2, 3]`.

### Test Case 2: `root = [1, 2, 3, 4, 5, null, 8, null, null, 6, 7, 9]`

* Root `1` $\rightarrow$ `1`
* Left subtree of `1` (`2`):
  * Root `2` $\rightarrow$ `2`
  * Left of `2` $\rightarrow$ `4`
  * Right of `2` (`5`) $\rightarrow$ `5`, `6`, `7`
* Right subtree of `1` (`3`):
  * Root `3` $\rightarrow$ `3`
  * Left of `3` $\rightarrow$ `NULL`
  * Right of `3` (`8`) $\rightarrow$ `8`, `9`

* **Final Output:** `[1, 2, 4, 5, 6, 7, 3, 8, 9]`.

## 4. Complexity Analysis

* **Time Complexity:** $\mathcal{O}(n)$

  * Every node in the tree is visited **exactly once**, performing $\mathcal{O}(1)$ work (`NULL` check and `push_back`) per node, where $n$ is the total number of nodes.

* **Space Complexity:** $\mathcal{O}(h)$ auxiliary space ($\mathcal{O}(n)$ worst-case)

  * The recursion call stack grows to the height $h$ of the binary tree:

    * **Balanced Tree:** $\mathcal{O}(\log n)$ call stack space.

    * **Skewed Tree (worst case):** $\mathcal{O}(n)$ call stack space.

  * *(Excluding the $\mathcal{O}(n)$ space required for the output vector `ans`.)*

## 5. Edge Cases Handled

1. **Empty Tree (`root = NULL`):**

   * `preorder(NULL, ans)` hits the base case immediately and returns, yielding `[]`.

2. **Single Node Tree (`root = [1]`):**

   * Pushes `1`, both child calls hit `NULL`, and returns `[1]`.

3. **Completely Skewed Tree (Left or Right):**

   * Records every node in top-down order from the root to the deepest leaf without any special-case logic.