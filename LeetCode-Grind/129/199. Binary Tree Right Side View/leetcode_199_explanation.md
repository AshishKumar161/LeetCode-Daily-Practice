# LeetCode 199: Binary Tree Right Side View - Detailed Explanation

## 1. Problem Understanding & Core Intuition

* Imagine standing to the right of a binary tree and looking left across each horizontal level. From top to bottom, the only node visible at any level is the **rightmost node** of that level.

* **Breadth-First Search (Level Order Traversal):**

  * Using a `queue`, we process the tree **level by level** from left to right.

  * At each level, we record all `n = q.size()` node values into a `level` vector while enqueuing their non-null left and right children for the next level.

  * Because nodes are pushed into `level` from left to right, the **last element** (`level.back()`) is guaranteed to be the rightmost visible node for that level.

  * Appending `level.back()` to `ans` at the end of every level builds the exact right-side view from top to bottom.

* **Custom Bump-Pointer Allocator (Performance Optimization):**

  * The overridden global `operator new` / `operator delete` at the top allocates memory sequentially from a pre-allocated 16 MB static buffer (`buf`) with 16-byte alignment and makes `delete` a no-op, minimizing heap allocation overhead for `std::queue` and `std::vector` during execution.

## 2. Code Implementation Walkthrough

```cpp
alignas(16) static char buf[16 << 20];
static size_t pos = 0;
void* operator new(size_t s) {
    size_t aligned = (s + 15) & ~15;
    pos += aligned;
    return buf + pos - aligned;
}
void* operator new[](size_t s) { return operator new(s); }
void operator delete(void*) noexcept {}
void operator delete(void*, size_t) noexcept {}
void operator delete[](void*) noexcept {}
void operator delete[](void*, size_t) noexcept {}

class Solution {
public:
    vector<int> rightSideView(TreeNode* root) {

        vector < int > ans ; 
        if (root == NULL)
        {
            return ans ;    
        }

        queue < TreeNode* > q ;
        q.push(root) ;

        while (q.size() > 0)
        {
            int n = q.size() ;

            vector < int > level ;
 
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

            ans.push_back(level.back()) ;
        } 

        return ans ;
    }
};
```

### Detailed Logic Breakdown:

1. **Empty Tree Guard (`if (root == NULL) return ans;`):**

   * Immediately returns an empty vector `[]` if the tree has no nodes.

2. **BFS Queue Initialization (`q.push(root);`):**

   * Seeds the queue with the root node (Level 0).

3. **Level-by-Level Processing (`while (q.size() > 0)`):**

   * Captures `int n = q.size()` so the inner loop processes only the nodes belonging to the current level.

   * Pops each node `curr`, pushes `curr -> val` into `level`, and enqueues `curr -> left` then `curr -> right` (if non-null).

4. **Capturing the Rightmost Node (`ans.push_back(level.back());`):**

   * After finishing the level, `level.back()` holds the last (rightmost) node visited at this depth and is added to `ans`.

## 3. Comprehensive Dry Run

### Test Case 1: `root = [1, 2, 3, null, 5, null, 4]`

```text
        1        <---
       / \
      2   3      <---
       \   \
        5   4    <---
```

| Level | Queue at Start | `n = q.size()` | `level` Built (L $\to$ R) | `level.back()` | `ans` After Level |
| ----- | ----- | ----- | ----- | ----- | ----- |
| **0** | `[1]` | $1$ | `[1]` | `1` | `[1]` |
| **1** | `[2, 3]` | $2$ | `[2, 3]` | `3` | `[1, 3]` |
| **2** | `[5, 4]` | $2$ | `[5, 4]` | `4` | `[1, 3, 4]` |

* Queue is now empty (`q.size() == 0`) $\rightarrow$ loop terminates.

* **Final Output:** `[1, 3, 4]`.

## 4. Complexity Analysis

* **Time Complexity:** $\mathcal{O}(N)$

  * Every node in the binary tree is enqueued **once** and dequeued **once**, doing $\mathcal{O}(1)$ work per node, where $N$ is the total number of nodes.

* **Space Complexity:** $\mathcal{O}(N)$

  * In the worst case (a complete binary tree), the queue `q` and `level` vector hold up to $\frac{N}{2}$ nodes at the widest level, requiring $\mathcal{O}(N)$ auxiliary space. *(Note: The static arena `buf` reserves a fixed 16 MB in static storage for fast bump allocation.)*

## 5. Edge Cases Handled

1. **Empty Tree (`root = NULL`):**

   * Caught immediately by `if (root == NULL) return ans;`, safely returning `[]`.

2. **Left Subtree Deeper Than Right Subtree (Example 2):**

   * Even if the right side ends early, BFS continues traversing deeper levels on the left side, so `level.back()` still captures the rightmost visible node at those deeper levels.

3. **Single Node Tree (`root = [1]`):**

   * Level 0 builds `level = [1]`, appends `1` to `ans`, and returns `[1]`.