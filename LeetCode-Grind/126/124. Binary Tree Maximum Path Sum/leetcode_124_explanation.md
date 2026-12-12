# LeetCode 124: Binary Tree Maximum Path Sum - Detailed Explanation

## 1. Problem Understanding & Core Intuition

* We need to find the **maximum sum of values** along any valid non-empty path in a binary tree. A path can start and end at any nodes, and does not have to pass through the root.

* **Key Observation (Two Different Quantities at Every Node):**

  1. **Best Path *Through* the Current Node (`currsum`):**
     If the current node acts as the highest turning point (splitting into both its left and right subtrees), the maximum path sum passing through it is:

     $$
     \text{currsum} = \text{root} \rightarrow \text{val} + \text{leftsum} + \text{rightsum}
     $$

     We update the global answer `ans = max(currsum, ans)` with this value.

  2. **Best Single-Branch Gain Returned to Parent:**
     When returning a value up to the parent node, a path **cannot fork** (otherwise a node would be visited more than once). Therefore, a node can only contribute **at most one** of its child branches upward:

     $$
     \text{gain}(\text{root}) = \text{root} \rightarrow \text{val} + \max(\text{leftsum}, \text{rightsum})
     $$

* **Ignoring Negative Subtrees (`max(0, ...)`):**

  * If a left or right subtree produces a negative sum, including it would only **decrease** the total path sum. Clamping with `max(0, maxSum(...))` effectively discards any negative branch.

* **Initializing `ans = INT_MIN`:**

  * Because the path must be **non-empty** and all node values can be negative (e.g., `root = [-3]`), initializing `ans = INT_MIN` ensures negative maximum path sums are still captured properly.

## 2. Code Implementation Walkthrough

```cpp
class Solution {
public:

    int ans = INT_MIN ;

    int maxPathSum(TreeNode* root) {
        
        maxSum(root) ;
        return ans ;
    }

    int maxSum (TreeNode* root)
    {
        if (root == NULL)
        {
            return 0 ;
        }

        int leftsum = max (0 , maxSum(root -> left)) ;
        int rightsum = max (0 , maxSum(root -> right)) ;

        int currsum = root -> val + leftsum + rightsum ;

        ans = max (currsum , ans) ;

        return root -> val + max(leftsum , rightsum) ;
    }
};
```

### Detailed Logic Breakdown:

1. **Base Case (`if (root == NULL) return 0;`):**

   * An empty subtree contributes `0` to any path sum.

2. **Postorder Computation (`leftsum` and `rightsum`):**

   * Recursively compute the best downward path sum from `root -> left` and `root -> right`, clamping negative results to `0`.

3. **Global Maximum Update:**

   * `currsum = root -> val + leftsum + rightsum` evaluates the best path peaking at `root`.

   * `ans = max(currsum, ans)` tracks the highest path sum seen anywhere in the tree.

4. **Return Upward:**

   * `return root -> val + max(leftsum, rightsum);` passes the best extendable single-branch sum back to the parent node.

## 3. Comprehensive Dry Run

### Test Case 1: `root = [-10, 9, 20, null, null, 15, 7]`

```text
      -10
      /  \
     9    20
         /  \
        15   7
```

| Step | Node Finished | `leftsum` | `rightsum` | `currsum = val + L + R` | Updated `ans` | Returned to Parent (`val + max(L, R)`) |
| :---: | :---: | :---: | :---: | :---: | :---: | :---: |
| **1** | `9` | $0$ | $0$ | $9$ | $9$ | $9$ |
| **2** | `15` | $0$ | $0$ | $15$ | $15$ | $15$ |
| **3** | `7` | $0$ | $0$ | $7$ | $15$ | $7$ |
| **4** | `20` | $15$ | $7$ | $20 + 15 + 7 = 42$ | $42$ | $20 + \max(15, 7) = 35$ |
| **5** | `-10` | $9$ | $35$ | $-10 + 9 + 35 = 34$ | $42$ | $-10 + \max(9, 35) = 25$ |

* **Final Output:** `ans = 42` (corresponding to path `15 -> 20 -> 7`).

## 4. Complexity Analysis

* **Time Complexity:** $\mathcal{O}(n)$

  * Every node in the binary tree is visited **exactly once** during the postorder DFS, performing $\mathcal{O}(1)$ work per node.

* **Space Complexity:** $\mathcal{O}(h)$ auxiliary space ($\mathcal{O}(n)$ worst-case)

  * The recursion call stack grows to the height $h$ of the tree:

    * **Balanced Tree:** $\mathcal{O}(\log n)$

    * **Skewed Tree (worst case):** $\mathcal{O}(n)$

## 5. Edge Cases Handled

1. **All Negative Node Values (`root = [-3]` or `[-2, -1]`):**

   * Initializing `ans = INT_MIN` guarantees that the least negative single node (e.g., `-3` or `-1`) is returned rather than `0`.

2. **Optimal Path Does Not Pass Through Root:**

   * Because `ans` is updated at every node (e.g., node `20` in Example 2), paths strictly inside subtrees are always considered.

3. **Negative Child Branches:**

   * Clamping with `max(0, ...)` prevents negative subtrees from dragging down valid positive paths.