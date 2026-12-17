# LeetCode 103: Binary Tree Zigzag Level Order Traversal - Detailed Explanation

## 1. Problem Understanding & Core Intuition

* We are given the `root` of a binary tree and need to return its nodes level by level, **alternating direction** on every level:

  * **Even levels** ($0, 2, 4, \dots$): Left-to-Right.

  * **Odd levels** ($1, 3, 5, \dots$): Right-to-Left.

* **Breadth-First Search (BFS) + Direction Flag:**

  * Standard BFS with a `queue` naturally extracts every level from left to right.

  * By maintaining a boolean flag `LeftToRight` (initialized to `true`):

    * Process all `n = q.size()` nodes of the current level into a `level` vector normally (left-to-right), enqueuing left and right children in standard order.

    * If `!LeftToRight`, call `reverse(level.begin(), level.end())` before appending `level` to `ans`.

    * Toggle `LeftToRight = !LeftToRight` at the end of every level so the next level reverses direction.

## 2. Code Implementation Walkthrough

```cpp
class Solution {
public:
    vector<vector<int>> zigzagLevelOrder(TreeNode* root) {
        vector < vector < int >> ans ;
        if (root == NULL)
        {
            return ans ;
        } 

        bool LeftToRight = true ;

        queue < TreeNode* > q ;
        q.push(root) ;

        while (q.size() > 0)
        {
            vector < int > level ;
            int n = q.size() ;

            for (int i = 0 ; i < n ; i++)
            {
                TreeNode* curr = q.front() ;
                q.pop() ;

                level.push_back(curr -> val) ;

                if (curr -> left != NULL)
                {
                    q.push(curr -> left) ;
                }

                if (curr -> right != NULL)
                {
                    q.push(curr -> right) ;
                }

            }

            if (!LeftToRight)
            {
                reverse(level.begin() , level.end()) ;
            }

            ans.push_back(level) ;
            LeftToRight = !LeftToRight ;
        }

        return ans ;
    }
};
```

### Detailed Logic Breakdown:

1. **Empty Tree Guard (`if (root == NULL) return ans;`):**

   * Immediately returns an empty 2D vector `[]` if the tree has no nodes.

2. **Queue & Direction Initialization:**

   * `bool LeftToRight = true;` starts Level 0 in left-to-right order.

   * `q.push(root);` seeds the BFS queue with the root.

3. **Level-by-Level BFS Loop:**

   * Captures `int n = q.size()` so only the current level's nodes are popped in this iteration.

   * Pops each node `curr`, records `curr -> val` in `level`, and pushes `curr -> left` and `curr -> right` (if non-null) into `q`.

4. **Zigzag Reversal & Toggle:**

   * If `!LeftToRight`, reverses `level` in-place so its values are ordered right-to-left.

   * Appends `level` to `ans` and flips `LeftToRight = !LeftToRight` for the next level.

## 3. Comprehensive Dry Run

### Test Case 1: `root = [3, 9, 20, null, null, 15, 7]`

```text
      3
     / \
    9  20
      /  \
     15   7
```

| Level | `LeftToRight` | Queue at Start | `level` Built (L $\to$ R) | Reversed? | `ans` After Level |
| :---: | :---: | :--- | :--- | :---: | :--- |
| **0** | `true` | `[3]` | `[3]` | No | `[[3]]` |
| **1** | `false` | `[9, 20]` | `[9, 20]` | Yes $\rightarrow$ `[20, 9]` | `[[3], [20, 9]]` |
| **2** | `true` | `[15, 7]` | `[15, 7]` | No | `[[3], [20, 9], [15, 7]]` |

* Queue is now empty (`q.size() == 0`) $\rightarrow$ loop terminates.

* **Final Output:** `[[3], [20, 9], [15, 7]]`.

## 4. Complexity Analysis

* **Time Complexity:** $\mathcal{O}(N)$

  * Every node is enqueued once and dequeued once ($\mathcal{O}(N)$).

  * Reversing a level of size $k$ takes $\mathcal{O}(k)$ time; summed across all odd levels, the total reversal work is at most $\mathcal{O}(N)$.

  * **Total:** $\mathcal{O}(N)$, where $N$ is the total number of nodes.

* **Space Complexity:** $\mathcal{O}(N)$

  * In the worst case (a complete binary tree), the queue holds up to $\frac{N}{2}$ nodes at the bottom level, requiring $\mathcal{O}(N)$ auxiliary space.

  * *(The output vector `ans` also stores all $N$ node values.)*

## 5. Edge Cases Handled

1. **Empty Tree (`root = NULL`):**

   * Caught immediately by `if (root == NULL) return ans;`, safely returning `[]`.

2. **Single Node Tree (`root = [1]`):**

   * Level 0 runs with `LeftToRight = true`, appends `[1]`, and returns `[[1]]`.

3. **Skewed Tree (Left-Skewed or Right-Skewed):**

   * Every level has `n = 1`, so reversing a 1-element vector is a no-op and returns `[[v1], [v2], ..., [vN]]`.