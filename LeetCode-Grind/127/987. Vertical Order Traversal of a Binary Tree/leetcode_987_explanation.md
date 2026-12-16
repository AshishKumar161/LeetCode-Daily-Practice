# LeetCode 987: Vertical Order Traversal of a Binary Tree - Detailed Explanation

## 1. Problem Understanding & Core Intuition

* Every node in the binary tree can be assigned a 2D coordinate `(row, col)`:
  * Root starts at `(0, 0)`.
  * Moving to `root -> left` updates coordinates to `(row + 1, col - 1)`.
  * Moving to `root -> right` updates coordinates to `(row + 1, col + 1)`.

* **Sorting Priority:**
  To group nodes into vertical columns from left to right and order them properly within each column, every node tuple `{col, row, val}` must be sorted by:
  1. **Column (`col`)** ascending (leftmost column to rightmost column).
  2. **Row (`row`)** ascending (top to bottom within the same column).
  3. **Value (`val`)** ascending (tie-breaker when two nodes share the exact same `(row, col)`).

* **Three-Step Strategy:**
  1. **DFS Traversal (`solve`):** Visit every node and store `{col, row, root -> val}` in a 2D vector `node`.
  2. **Custom Sort (`compare`):** Sort all collected tuples by `(col, row, val)`.
  3. **Group by Column:** Sweep through the sorted `node` list once; whenever `col` changes (`node[i][0] != prevcol`), start a new column vector in `ans` and append `node[i][2]` (`val`).

## 2. Code Implementation Walkthrough

```cpp
class Solution {
public:

    vector < vector < int >> node ;

    vector<vector<int>> verticalTraversal(TreeNode* root) 
    {
        solve(root , 0 , 0 ) ;

        sort (node.begin() , node.end() , compare) ;

        vector < vector < int >> ans ;
        int prevcol = INT_MIN ;

        for (int i = 0 ; i < node.size() ; i++)
        {
            if (node[i][0] != prevcol)
            {
                ans.push_back({}) ;
                prevcol = node[i][0] ;
            }

            ans.back().push_back(node[i][2]) ;
        }

        return ans ;
    }

    void solve (TreeNode* root , int row , int col)
    {
        if (root == NULL)
        {
            return ;
        }

        node.push_back({col , row , root -> val}) ;

        solve (root -> left , row + 1 , col - 1) ;
        solve (root -> right , row + 1 , col + 1 ) ;
    }

    static  bool compare (vector < int >& a , vector < int >& b)
    {
        if (a[0] != b[0])
        {
            return a[0] < b[0] ;
        }

        if (a[1] != b[1])
        {
            return a[1] < b[1] ;
        }

        return a[2] < b[2] ;
    }
};
```

### Detailed Logic Breakdown:

1. **DFS Coordinate Collection (`solve`):**
   * Base case: if `root == NULL`, return.
   * Records `{col, row, root -> val}` into the member vector `node`.
   * Recurses left with `(row + 1, col - 1)` and right with `(row + 1, col + 1)`.

2. **Custom Comparator (`static bool compare`):**
   * Declared `static` so `std::sort` can invoke it without needing a `this` pointer.
   * Compares `a[0]` vs `b[0]` (`col`), then `a[1]` vs `b[1]` (`row`), and finally `a[2]` vs `b[2]` (`val`).

3. **Grouping Sorted Nodes into Columns:**
   * Initializes `prevcol = INT_MIN` so the very first node always triggers `ans.push_back({})`.
   * For each sorted tuple `node[i]`, if its column differs from `prevcol`, opens a new column bucket and updates `prevcol`.
   * Appends the node's value (`node[i][2]`) to `ans.back()`.

## 3. Comprehensive Dry Run

### Test Case 1: `root = [3, 9, 20, null, null, 15, 7]`

```text
          3 (0,0)
        /   \
(1,-1) 9     20 (1,1)
            /  \
     (2,0) 15   7 (2,2)
```

1. **After `solve(root, 0, 0)` (Unsorted `node`):**
   * `[{0, 0, 3}, {-1, 1, 9}, {1, 1, 20}, {0, 2, 15}, {2, 2, 7}]`

2. **After `sort(node.begin(), node.end(), compare)`:**
   * `[{-1, 1, 9}, {0, 0, 3}, {0, 2, 15}, {1, 1, 20}, {2, 2, 7}]`

3. **Grouping Loop:**

| `i` | `node[i]` (`{col, row, val}`) | `prevcol` Before | New Column? | `ans` After Step |
| :---: | :---: | :---: | :---: | :--- |
| **0** | `{-1, 1, 9}` | `INT_MIN` | Yes (`prevcol = -1`) | `[[9]]` |
| **1** | `{0, 0, 3}` | `-1` | Yes (`prevcol = 0`) | `[[9], [3]]` |
| **2** | `{0, 2, 15}` | `0` | No | `[[9], [3, 15]]` |
| **3** | `{1, 1, 20}` | `0` | Yes (`prevcol = 1`) | `[[9], [3, 15], [20]]` |
| **4** | `{2, 2, 7}` | `1` | Yes (`prevcol = 2`) | `[[9], [3, 15], [20], [7]]` |

* **Final Output:** `[[9], [3, 15], [20], [7]]`.

## 4. Complexity Analysis

* **Time Complexity:** $\mathcal{O}(n \log n)$
  * **DFS Traversal (`solve`):** Visits every node once in $\mathcal{O}(n)$ time.
  * **Sorting:** Sorting $n$ tuples takes $\mathcal{O}(n \log n)$ time.
  * **Grouping:** Single linear pass over $n$ elements takes $\mathcal{O}(n)$ time.
  * **Total:** $\mathcal{O}(n \log n)$.

* **Space Complexity:** $\mathcal{O}(n)$
  * `node` stores $n$ tuples of size $3$ $\rightarrow \mathcal{O}(n)$.
  * Recursion stack takes $\mathcal{O}(h)$ space ($\mathcal{O}(n)$ worst-case for skewed trees).
  * Output vector `ans` stores all $n$ node values $\rightarrow \mathcal{O}(n)$.

## 5. Edge Cases Handled

1. **Multiple Nodes at Exact Same `(row, col)` (e.g., Example 2 & 3):**
   * `compare` falls through to `return a[2] < b[2];`, ensuring smaller values always appear first.
2. **Single Node Tree (`root = [1]`):**
   * `node` has `[{0, 0, 1}]`, `prevcol` triggers one bucket, returning `[[1]]`.
3. **Negative Column Indices:**
   * Using `prevcol = INT_MIN` guarantees that even deeply left-skewed trees with large negative column indices are grouped properly.