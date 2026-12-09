# LeetCode 145: Binary Tree Postorder Traversal - Detailed Explanation

## 1. Problem Understanding & Core Intuition

* We are given the `root` of a binary tree and need to return a list of all node values visited in **Postorder** sequence.

* **Postorder Traversal Rule (`Left -> Right -> Root`):**

  1. Recursively traverse the **left subtree**.

  2. Recursively traverse the **right subtree**.

  3. Visit (record) the **current node's value** last.

* **Why Recursion Fits Naturally:**

  * A binary tree is recursively defined—every child pointer is itself the root of a smaller binary tree.

  * Passing the result vector `ans` **by reference** (`vector < int >& ans`) allows every recursive call to append directly to the same vector in $\mathcal{O}(1)$ amortized time without copying it.

## 2. Code Implementation Walkthrough

```cpp
class Solution {
public:
    vector<int> postorderTraversal(TreeNode* root) {
        vector < int > ans ;
        postorder (root , ans) ;
        return ans ;
    }

    void postorder (TreeNode* root , vector < int >& ans)
    {
        if (root == NULL)
        {
            return ;
        }

        postorder (root -> left , ans) ;
        postorder (root -> right , ans) ;
        ans.push_back(root -> val) ;

    }
};
```

### Detailed Logic Breakdown:

1. **Wrapper Function (`postorderTraversal`):**

   * Initializes an empty `vector < int > ans`.

   * Invokes the recursive helper `postorder(root, ans)` to populate `ans` in-place.

   * Returns `ans`.

2. **Base Case (`if (root == NULL) return;`):**

   * Immediately returns when reaching an empty subtree (`NULL`).

3. **Recursive Steps (`Left -> Right -> Root`):**

   * `postorder (root -> left , ans) ;` exhausts the entire left subtree first.

   * `postorder (root -> right , ans) ;` then exhausts the entire right subtree.

   * `ans.push_back(root -> val) ;` records the current node's value only after both subtrees have been completely processed.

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
| **1** | `postorder(1)` | Go left $\rightarrow$ `postorder(NULL)` | `[]` |
| **2** | `postorder(NULL)` | Base case $\rightarrow$ return to `1` | `[]` |
| **3** | `postorder(1)` | Go right $\rightarrow$ `postorder(2)` | `[]` |
| **4** | `postorder(2)` | Go left $\rightarrow$ `postorder(3)` | `[]` |
| **5** | `postorder(3)` | Go left $\rightarrow$ `postorder(NULL)` (returns), go right $\rightarrow$ `postorder(NULL)` (returns) | `[]` |
| **6** | `postorder(3)` | Push `3` into `ans`, return to `2` | `[3]` |
| **7** | `postorder(2)` | Go right $\rightarrow$ `postorder(NULL)` (returns) | `[3]` |
| **8** | `postorder(2)` | Push `2` into `ans`, return to `1` | `[3, 2]` |
| **9** | `postorder(1)` | Push `1` into `ans`, return `ans` | `[3, 2, 1]` |

* **Final Output:** `[3, 2, 1]`.

### Test Case 2: `root = [1, 2, 3, 4, 5, null, 8, null, null, 6, 7, 9]`

* Left subtree of `1` (`2`):

  * Left of `2` $\rightarrow$ `4`

  * Right of `2` (`5`) $\rightarrow$ `6`, `7`, `5`

  * Root `2` $\rightarrow$ `2`

* Right subtree of `1` (`3`):

  * Left of `3` $\rightarrow$ `NULL`

  * Right of `3` (`8`) $\rightarrow$ `9`, `8`

  * Root `3` $\rightarrow$ `3`

* Root `1` $\rightarrow$ `1`

* **Final Output:** `[4, 6, 7, 5, 2, 9, 8, 3, 1]`.

## 4. Complexity Analysis

* **Time Complexity:** $\mathcal{O}(n)$

  * Every node in the tree is visited **exactly once**, performing $\mathcal{O}(1)$ work (`NULL` check and `push_back`) per node, where $n$ is the total number of nodes.

* **Space Complexity:** $\mathcal{O}(h)$ auxiliary space ($\mathcal{O}(n)$ worst-case)

  * The recursion call stack grows to the height $h$ of the binary tree:

    * **Balanced Tree:** $\mathcal{O}(\log n)$ call stack space.

    * **Skewed Tree (worst case):** $\mathcal{O}(n)$ call stack space.

  * *(Excluding the* $\mathcal{O}(n)$ *space required for the output vector `ans`.)*

## 5. Edge Cases Handled

1. **Empty Tree (`root = NULL`):**

   * `postorder(NULL, ans)` immediately hits the base case and returns, yielding `[]`.

2. **Single Node Tree (`root = [1]`):**

   * Both child calls hit `NULL`, `1` is pushed last, and `[1]` is returned.

3. **Completely Skewed Tree (Left or Right):**

   * Records every node in bottom-up order from the deepest leaf back up to the root without any special-case logic.