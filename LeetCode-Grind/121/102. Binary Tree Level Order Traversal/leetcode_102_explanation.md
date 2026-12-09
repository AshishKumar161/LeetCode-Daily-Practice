# LeetCode 102: Binary Tree Level Order Traversal - Detailed Explanation

## 1. Problem Understanding & Core Intuition

* We are given the `root` of a binary tree and need to group all node values **level by level**, from left to right.

* **Breadth-First Search (BFS) with a Queue:**

  * A **Queue** (First-In, First-Out) naturally visits nodes in order of their depth: all nodes at depth $d$ are processed before any node at depth $d + 1$.

  * **Separating Levels (`int n = q.size();`):**

    * At the start of each `while` loop iteration, the queue contains **exact** nodes belonging to the current level.

    * By capturing `n = q.size()` *before* pushing any children, we run a `for` loop exactly `n` times to pop and record all nodes of the current level into `level`, while pushing their non-null left and right children for the next level.

    * Once the `for` loop finishes, `level` is complete and pushed into `ans`.

## 2. Code Implementation Walkthrough

```cpp
class Solution {
public:
    vector<vector<int>> levelOrder(TreeNode* root) {
        vector < vector < int >> ans ; 

        if (root == NULL)
        {
            return ans ;
        }

        queue < TreeNode* > q ;
        q.push(root) ;

        while (q.size() > 0 )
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

            ans.push_back(level) ;
        }

        return ans ;
    }
};
```

### Detailed Logic Breakdown:

1. **Empty Tree Guard (`if (root == NULL) return ans;`):**

   * Prevents pushing a `NULL` pointer into the queue and immediately returns an empty 2D vector `[]`.

2. **Queue Initialization (`q.push(root);`):**

   * Seeds the BFS queue with the root node (Level 0).

3. **Level-by-Level Processing (`while (q.size() > 0)`):**

   * Captures `int n = q.size()` so only nodes belonging to the current level are popped in this round.

   * For each of the `n` nodes:

     * Pops `curr = q.front()` and appends `curr -> val` to `level`.

     * Enqueues `curr -> left` (if not `NULL`) and `curr -> right` (if not `NULL`) so the next level is ordered left-to-right.

   * Appends the completed `level` vector to `ans`.

## 3. Comprehensive Dry Run

### Test Case 1: `root = [3, 9, 20, null, null, 15, 7]`

```text
      3
     / \
    9  20
      /  \
     15   7
```

| Level | Queue at Start | `n = q.size()` | Nodes Popped & Enqueued Children | `level` Built | `ans` After Level |
| :---: | :--- | :---: | :--- | :--- | :--- |
| **0** | `[3]` | $1$ | Pop `3` $\rightarrow$ push `9`, `20` | `[3]` | `[[3]]` |
| **1** | `[9, 20]` | $2$ | Pop `9` (no children); Pop `20` $\rightarrow$ push `15`, `7` | `[9, 20]` | `[[3], [9, 20]]` |
| **2** | `[15, 7]` | $2$ | Pop `15` (no children); Pop `7` (no children) | `[15, 7]` | `[[3], [9, 20], [15, 7]]` |

* Queue is now empty (`q.size() == 0`) $\rightarrow$ loop terminates.

* **Final Output:** `[[3], [9, 20], [15, 7]]`.

## 4. Complexity Analysis

* **Time Complexity:** $\mathcal{O}(N)$

  * Every node in the tree is enqueued **once** and dequeued **once**, performing $\mathcal{O}(1)$ work per node, where $N$ is the total number of nodes.

* **Space Complexity:** $\mathcal{O}(N)$

  * In the worst case (a complete/perfect binary tree), the bottom level holds up to $\frac{N}{2}$ nodes simultaneously in the queue `q`, requiring $\mathcal{O}(N)$ auxiliary space.

  * *(The output 2D vector `ans` also stores all $N$ node values.)*

## 5. Edge Cases Handled

1. **Empty Tree (`root = NULL`):**

   * Caught immediately by `if (root == NULL) return ans;`, safely returning `[]`.

2. **Single Node Tree (`root = [1]`):**

   * Level 0 pops `1`, enqueues nothing, appends `[1]` to `ans`, and returns `[[1]]`.

3. **Completely Skewed Tree (Left or Right):**

   * Each level has `n = 1`, producing $N$ single-element vectors `[[v1], [v2], ..., [vN]]`.