# LeetCode 94: Binary Tree Inorder Traversal - Detailed Explanation

## 1. Problem Understanding & Core Intuition

* We are given the `root` of a binary tree and need to return a list of all node values visited in **Inorder** sequence.

* **Inorder Traversal Rule (`Left -> Root -> Right`):**

  1. Recursively traverse the **left subtree**.

  2. Visit (record) the **current node's value**.

  3. Recursively traverse the **right subtree**.

* **Why Recursion Fits Naturally:**

  * A binary tree is a recursively defined structure—every node's left and right children are themselves roots of smaller binary trees.

  * Passing the result vector `ans` **by reference** (`vector<int>& ans`) allows every recursive call to append directly to the same vector in $\mathcal{O}(1)$ amortized time without copying it on each call.

## 2. Code Implementation Walkthrough

```cpp
class Solution {
public:
    vector<int> inorderTraversal(TreeNode* root) {
        vector < int > ans ;
        inorder (root , ans) ;
        return ans ;
    }

    void inorder(TreeNode* root , vector < int >& ans)
    {
        if (root == NULL)
        {
            return ;
        }

        inorder (root -> left , ans);
        ans.push_back(root -> val) ;
        inorder (root -> right, ans) ;
    }
};
```

### Detailed Logic Breakdown:

1. **Wrapper Function (`inorderTraversal`):**

   * Initializes an empty `vector<int> ans`.

   * Calls the recursive helper `inorder(root, ans)` to populate `ans` in-place.

   * Returns `ans`.

2. **Base Case (`if (root == NULL) return;`):**

   * When a recursive call reaches an empty subtree (`NULL`), it immediately returns without doing any work.

3. **Recursive Steps (`Left -> Node -> Right`):**

   * `inorder(root -> left, ans);` exhausts the entire left subtree first.

   * `ans.push_back(root -> val);` records the current node's value once its left subtree is completely processed.

   * `inorder(root -> right, ans);` then processes the entire right subtree.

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
| ----- | ----- | ----- | ----- |
| **1** | `inorder(1)` | Go left $\rightarrow$ `inorder(NULL)` | `[]` |
| **2** | `inorder(NULL)` | Base case $\rightarrow$ return to `1` | `[]` |
| **3** | `inorder(1)` | Push `1` into `ans`, go right $\rightarrow$ `inorder(2)` | `[1]` |
| **4** | `inorder(2)` | Go left $\rightarrow$ `inorder(3)` | `[1]` |
| **5** | `inorder(3)` | Go left $\rightarrow$ `inorder(NULL)` (returns) | `[1]` |
| **6** | `inorder(3)` | Push `3` into `ans`, go right $\rightarrow$ `inorder(NULL)` (returns) | `[1, 3]` |
| **7** | `inorder(2)` | Push `2` into `ans`, go right $\rightarrow$ `inorder(NULL)` (returns) | `[1, 3, 2]` |
| **8** | `inorder(1)` | All calls finished $\rightarrow$ return `ans` | `[1, 3, 2]` |

* **Final Output:** `[1, 3, 2]`.

### Test Case 2: `root = [1, 2, 3, 4, 5, null, 8, null, null, 6, 7, 9]`

* Left subtree of `1` (`2`):
  * Left of `2` $\rightarrow$ `4`
  * Root `2` $\rightarrow$ `2`
  * Right of `2` (`5`) $\rightarrow$ `6`, `5`, `7`
* Root `1` $\rightarrow$ `1`
* Right subtree of `1` (`3`):
  * Left of `3` $\rightarrow$ `NULL`
  * Root `3` $\rightarrow$ `3`
  * Right of `3` (`8`) $\rightarrow$ `9`, `8`

* **Final Output:** `[4, 2, 6, 5, 7, 1, 3, 9, 8]`.

## 4. Complexity Analysis

* **Time Complexity:** $\mathcal{O}(n)$

  * Every node in the tree is visited **exact once**, performing $\mathcal{O}(1)$ work (a `NULL` check and a `push_back`) per node, where $n$ is the total number of nodes.

* **Space Complexity:** $\mathcal{O}(h)$ auxiliary space (or $\mathcal{O}(n)$ worst-case)

  * The recursion call stack grows to the height $h$ of the binary tree:
    * **Balanced Tree:** $\mathcal{O}(\log n)$ call stack space.
    * **Skewed Tree (worst case):** $\mathcal{O}(n)$ call stack space.
  * *(Excluding the $\mathcal{O}(n)$ space required for the output vector `ans`.)*

## 5. Edge Cases Handled

1. **Empty Tree (`root = NULL`):**

   * `inorder(NULL, ans)` immediately hits the base case and returns, so `inorderTraversal` returns an empty vector `[]`.

2. **Single Node Tree (`root = [1]`):**

   * Both left and right calls hit `NULL`, `1` is pushed, and `[1]` is returned.

3. **Completely Left-Skewed or Right-Skewed Tree:**

   * Visits all nodes cleanly in bottom-up (left-skewed) or top-down (right-skewed) order without any special handling needed.