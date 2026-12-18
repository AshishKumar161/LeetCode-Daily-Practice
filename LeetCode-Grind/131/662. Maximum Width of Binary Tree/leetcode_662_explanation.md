# LeetCode 662: Maximum Width of Binary Tree - Detailed Explanation

## 1. Problem Understanding & Core Intuition

* To measure the width of each level—including any missing (`NULL`) nodes between the leftmost and rightmost non-null nodes—we can assign every node its **0-based complete binary tree (heap) index**:

  * The `root` starts at index $0$.

  * For any node at `index`:

    * Its **left child** is at $2 \times \text{index} + 1$.

    * Its **right child** is at $2 \times \text{index} + 2$.

* **Level Width Formula:**

  * Using Breadth-First Search (BFS) with a queue of `{TreeNode*, unsigned long long}` pairs, we process the tree level by level.

  * If the first (leftmost) node popped at a level has index `first` and the last (rightmost) node popped has index `last`, then the width of that level is:

    $$
    \text{width} = \text{last} - \text{first} + 1
    $$

* **Why `unsigned long long` Works Safely:**

  * In deep skewed trees (up to $3000$ nodes), $2 \times \text{index} + 1$ can exceed 64-bit signed limits. Using `unsigned long long` provides well-defined modulo $2^{64}$ arithmetic in C++ (no undefined behavior), and since the actual width fits in a 32-bit signed integer, `last - first + 1` still evaluates accurately. *(Note: Subtracting `minIndex` from `index` before computing child indices is another common way to keep indices small.)*

## 2. Code Implementation Walkthrough

```cpp
class Solution {
public:
    int widthOfBinaryTree(TreeNode* root) {
        
        queue < pair < TreeNode* , unsigned long long >> q ;

        q.push({root , 0}) ;
        unsigned long long ans = 0 ;

        while (!q.empty())
        {
            unsigned long long minIndex = q.front().second ;
            unsigned long long first = 0 ;
            unsigned long long last = 0 ;
            unsigned long long n = q.size() ;

            for (unsigned long long i = 0 ; i < n ; i++)
            {
                pair < TreeNode* , unsigned long long > p = q.front() ;
                q.pop() ;

                TreeNode* Node = p.first ;
                unsigned long long index = p.second ;

                if (i == 0)
                {
                    first = index ;
                }

                if (i == n - 1)
                {
                    last = index ;
                }

                if (Node -> left != NULL)
                {
                    q.push({Node -> left , 2 * index + 1}) ;
                }

                if (Node -> right != NULL)
                {
                    q.push({Node -> right , 2 * index + 2}) ;
                }

            }
            
            ans = max (ans , last - first + 1) ;
        }

        return ans ;
    }
};
```

### Detailed Logic Breakdown:

1. **BFS Queue Initialization:**

   * Pushes `{root, 0}` into `q` and initializes `ans = 0`.

2. **Level-by-Level Processing (`while (!q.empty())`):**

   * Captures `n = q.size()` to iterate strictly over the nodes of the current level.

   * Tracks `first` (when `i == 0`) and `last` (when `i == n - 1`).

   * For each popped node `Node` with `index`, enqueues its non-null left child with `2 * index + 1` and its non-null right child with `2 * index + 2`.

3. **Updating Maximum Width:**

   * After finishing the level, updates `ans = max(ans, last - first + 1)`.

## 3. Comprehensive Dry Run

### Test Case 1: `root = [1, 3, 2, 5, 3, null, 9]`

```text
          1 (0)
        /       \
     3 (1)     2 (2)
     /   \         \
  5 (3)  3 (4)    9 (6)
```

| Level | Queue at Start (`{val, idx}`) | `first` | `last` | Width (`last - first + 1`) | `ans` After Level |
| ----- | ----- | ----- | ----- | ----- | ----- |
| **0** | `[{1, 0}]` | $0$ | $0$ | $0 - 0 + 1 = 1$ | $1$ |
| **1** | `[{3, 1}, {2, 2}]` | $1$ | $2$ | $2 - 1 + 1 = 2$ | $2$ |
| **2** | `[{5, 3}, {3, 4}, {9, 6}]` | $3$ | $6$ | $6 - 3 + 1 = 4$ | $4$ |

* Queue is now empty $\rightarrow$ loop terminates.

* **Final Output:** `ans = 4`.

## 4. Complexity Analysis

* **Time Complexity:** $\mathcal{O}(N)$

  * Every node in the binary tree is enqueued **once** and dequeued **once**, performing $\mathcal{O}(1)$ work per node, where $N$ is the total number of nodes.

* **Space Complexity:** $\mathcal{O}(N)$

  * In the worst case (a complete binary tree), the queue holds up to $\frac{N}{2}$ nodes at the bottom level, requiring $\mathcal{O}(N)$ auxiliary space.

## 5. Edge Cases Handled

1. **Single Node Tree (`root = [1]`):**

   * `n = 1`, so both `i == 0` and `i == n - 1` trigger for `root`, setting `first = 0`, `last = 0`, and `ans = 1`.

2. **Skewed Tree (All Left or All Right Children):**

   * Every level has `n = 1`, so `first == last` and `last - first + 1 = 1`, returning `1`.

3. **Sparse Deep Levels (Example 2):**

   * Missing internal nodes are never pushed into the queue, yet their positions are accurately accounted for via `2 * index + 1` and `2 * index + 2`.