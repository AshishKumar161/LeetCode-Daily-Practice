# LeetCode 110: Balanced Binary Tree - Detailed Explanation

## 1. Problem Understanding & Core Intuition

* A binary tree is **height-balanced** if, for **every** node in the tree, the absolute difference between the height of its left subtree and the height of its right subtree is at most $1$:

  $$
  |\text{height}(\text{root} \rightarrow \text{left}) - \text{height}(\text{root} \rightarrow \text{right})| \le 1
  $$

* **Top-Down Recursive Strategy:**

  1. **Empty Tree Base Case:** An empty tree (`root == NULL`) has height $0$ and is vacuously height-balanced (`true`).

  2. **Check Current Node:** Compute `leftheight` and `rightheight` using a recursive `height` helper function. If `abs(leftheight - rightheight) > 1`, the balance condition is violated at this node $\rightarrow$ immediately return `false`.

  3. **Verify Both Subtrees:** Even if the current node is balanced, an imbalance could still exist deeper inside its left or right subtree. Therefore, recursively verify `isBalanced(root -> left) && isBalanced(root -> right)`.

## 2. Code Implementation Walkthrough

```cpp
class Solution {
public:
    bool isBalanced(TreeNode* root) {
        if (root == NULL)
        {
            return true ;
        }

        int leftheight = height (root -> left) ;
        int rightheight = height (root -> right) ;

        if (abs(leftheight - rightheight) > 1)
        {
            return false ;
        }

        return isBalanced (root -> left) && isBalanced (root -> right) ;
    }

    int height (TreeNode* root)
    {
        if (root == NULL)
        {
            return 0 ;
        }

        int leftheight = height (root -> left) ;
        int rightheight = height (root -> right) ;

        return max (leftheight , rightheight) + 1 ;
    }
};
```

### Detailed Logic Breakdown:

1. **`height(TreeNode* root)` Helper:**

   * Returns `0` when `root == NULL`.

   * Otherwise, recursively computes the heights of the left and right subtrees and returns `max(leftheight, rightheight) + 1` (adding $1$ for the current node).

2. **`isBalanced(TreeNode* root)` Function:**

   * **Base Case (`root == NULL`):** Returns `true`.

   * **Balance Check:** Computes `leftheight` and `rightheight`. If `abs(leftheight - rightheight) > 1`, returns `false`.

   * **Recursive Subtree Check:** Returns `isBalanced(root -> left) && isBalanced(root -> right)`. Because `&&` short-circuits, if the left subtree is unbalanced, the right subtree is skipped.

## 3. Comprehensive Dry Run

### Test Case 1: `root = [3, 9, 20, null, null, 15, 7]` (Balanced)

```text
      3
     / \
    9  20
      /  \
     15   7
```

| Step | Call `isBalanced(node)` | `leftheight` | `rightheight` | `abs(diff) > 1`? | Result | 
| ----- | ----- | ----- | ----- | ----- | ----- | 
| **1** | `isBalanced(3)` | $1$ (node `9`) | $2$ (subtree `20`) | `1 > 1` (False) | Check `9` and `20` | 
| **2** | `isBalanced(9)` | $0$ | $0$ | `0 > 1` (False) | Returns **`true`** | 
| **3** | `isBalanced(20)` | $1$ (node `15`) | $1$ (node `7`) | `0 > 1` (False) | Check `15` and `7` | 
| **4** | `isBalanced(15)` | $0$ | $0$ | `0 > 1` (False) | Returns **`true`** | 
| **5** | `isBalanced(7)` | $0$ | $0$ | `0 > 1` (False) | Returns **`true`** | 

* All checks return `true` $\rightarrow$ **Final Output:** `true`.

### Test Case 2: `root = [1, 2, 2, 3, 3, null, null, 4, 4]` (Unbalanced)

```text
          1
         / \
        2   2
       / \
      3   3
     / \
    4   4
```

| Step | Call `isBalanced(node)` | `leftheight` | `rightheight` | `abs(diff) > 1`? | Result | 
| ----- | ----- | ----- | ----- | ----- | ----- | 
| **1** | `isBalanced(1)` | $3$ (path `2 -> 3 -> 4`) | $1$ (node `2`) | `2 > 1` (**True**) | Immediately returns **`false`** | 

* **Final Output:** `false`.

## 4. Complexity Analysis

* **Time Complexity:** $\mathcal{O}(n^2)$ worst-case, $\mathcal{O}(n \log n)$ average-case (for balanced trees)

  * At each node, `height` traverses all nodes in its subtrees.

  * **Balanced Tree:** Each level does $\mathcal{O}(n)$ work across $\mathcal{O}(\log n)$ levels $\rightarrow \mathcal{O}(n \log n)$.

  * **Skewed Tree (worst case):** Calling `height` at each node down the chain takes $n + (n - 1) + \dots + 1 = \mathcal{O}(n^2)$.

  * *(Note: A bottom-up DFS that computes height and checks balance in a single pass—returning `-1` on imbalance—can optimize this to $\mathcal{O}(n)$.)*

* **Space Complexity:** $\mathcal{O}(h)$ auxiliary space ($\mathcal{O}(n)$ worst-case)

  * The recursion call stack grows to the height $h$ of the tree ($\mathcal{O}(\log n)$ for balanced trees, $\mathcal{O}(n)$ for skewed trees).

## 5. Edge Cases Handled

1. **Empty Tree (`root = NULL`):**

   * Immediately hits `if (root == NULL) return true;`, returning `true`.

2. **Single Node Tree (`root = [1]`):**

   * `leftheight = 0`, `rightheight = 0`, `abs(0 - 0) = 0 <= 1`, both children are `NULL` $\rightarrow$ returns `true`.

3. **Balanced at Root, Unbalanced Deeper Down:**

   * Even if the root's left and right subtrees have equal heights, `return isBalanced(root -> left) && isBalanced(root -> right)` ensures every descendant node is also checked.