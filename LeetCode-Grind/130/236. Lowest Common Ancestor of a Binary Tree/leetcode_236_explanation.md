# LeetCode 236: Lowest Common Ancestor of a Binary Tree - Detailed Explanation

## 1. Problem Understanding & Core Intuition

* We are given the `root` of a binary tree and two nodes `p` and `q` that are guaranteed to exist in the tree. We need to find their **Lowest Common Ancestor (LCA)**—the deepest node that has both `p` and `q` as descendants (a node can be a descendant of itself).

* **Root-to-Node Path Comparison Strategy:**

  1. **Find Both Paths:** Use DFS with backtracking (`path`) to record the exact sequence of `TreeNode*` pointers from `root` down to `p` (`path1`) and from `root` down to `q` (`path2`).

  2. **Find the Last Common Node:** Both paths start at `root` (`path1[0] == path2[0]`). Walk through both vectors simultaneously from index `0`:

     * As long as `path1[i] == path2[i]`, that node is a common ancestor—update `answer = path1[i]`.

     * The moment `path1[i] != path2[i]` (or one path ends), the paths have diverged, so the last recorded `answer` is guaranteed to be the **lowest** common ancestor.

## 2. Code Implementation Walkthrough

```
class Solution {
public:
    TreeNode* lowestCommonAncestor(TreeNode* root, TreeNode* p, TreeNode* q) {

        vector < TreeNode* > path1 ;
        vector < TreeNode* > path2 ;

        path(root , p , path1) ;
        path(root , q , path2) ;

        TreeNode* answer = NULL ;

        int i = 0 ;

        while (i < path1.size() && i < path2.size())
        {
            if(path1[i] != path2[i])
            {
                break ;
            }

            answer = path1[i] ;
            i++ ;
        }

        return answer ;
    }

    bool path (TreeNode* root , TreeNode* target , vector < TreeNode* >& temp)
    {
        if (root == NULL)
        {
            return false ;
        }

        temp.push_back(root) ;

        if (root == target)
        {
            return true ;
        }
        
        if (path(root -> left , target , temp))
        {
            return true ;
        }

        if (path(root -> right , target , temp))
        {
            return true ;
        }

        temp.pop_back() ;

        return false ;

    }

};

```

### Detailed Logic Breakdown:

1. **Backtracking Path Finder (`bool path(root, target, temp)`):**

   * **Base Case (`root == NULL`):** Target cannot be in an empty subtree $\rightarrow$ return `false`.

   * **Choose (`temp.push_back(root);`):** Add the current node to the active path.

   * **Target Found (`root == target`):** Return `true` immediately, preserving the exact path in `temp`.

   * **Explore Subtrees:** Recursively search `root -> left`, then `root -> right`. If either returns `true`, propagate `true` upward without popping.

   * **Backtrack (`temp.pop_back();`):** If `target` was not found in either subtree, remove `root` from `temp` and return `false`.

2. **Path Divergence Loop (`while (i < path1.size() && i < path2.size())`):**

   * Compares `path1[i]` and `path2[i]` index by index.

   * Breaks on the first mismatch; otherwise updates `answer = path1[i]` and advances `i++`.

   * Returns `answer`.

## 3. Comprehensive Dry Run

### Test Case 1: `root = [3, 5, 1, 6, 2, 0, 8, null, null, 7, 4]`, `p = 5`, `q = 4`

```
          3
        /   \
       5     1
      / \   / \
     6   2 0   8
        / \
       7   4

```

1. **Paths Found:**

   * `path(root, 5, path1)` $\rightarrow$ `path1 = [3, 5]`

   * `path(root, 4, path2)` $\rightarrow$ `path2 = [3, 5, 2, 4]`

2. **Comparison Loop:**

| `i` | `path1[i]` | `path2[i]` | Match? | `answer` Updated | 
| ----- | ----- | ----- | ----- | ----- | 
| **0** | `3` | `3` | Yes | `3` | 
| **1** | `5` | `5` | Yes | `5` | 
| **2** | *(end of `path1`)* | `2` | Loop terminates | `5` | 

* **Final Output:** Node `5`.

### Test Case 2: `p = 5`, `q = 1`

* `path1 = [3, 5]`, `path2 = [3, 1]`

* `i = 0`: `3 == 3` $\rightarrow$ `answer = 3`

* `i = 1`: `5 != 1` $\rightarrow$ `break`

* **Final Output:** Node `3`.

## 4. Complexity Analysis

* **Time Complexity:** $\mathcal{O}(N)$

  * `path(root, p, path1)` visits at most $N$ nodes $\rightarrow \mathcal{O}(N)$.

  * `path(root, q, path2)` visits at most $N$ nodes $\rightarrow \mathcal{O}(N)$.

  * Comparing `path1` and `path2` takes at most $\mathcal{O}(h) \le \mathcal{O}(N)$ time.

  * **Total:** $\mathcal{O}(N)$, where $N$ is the total number of nodes.

* **Space Complexity:** $\mathcal{O}(h)$ ($\mathcal{O}(N)$ worst-case)

  * `path1` and `path2` each store at most $h$ pointers, and the DFS recursion stack grows to height $h$ ($\mathcal{O}(\log N)$ for balanced trees, $\mathcal{O}(N)$ for skewed trees).

## 5. Edge Cases Handled

1. **One Node Is an Ancestor of the Other (Example 2: `p = 5`, `q = 4`):**

   * `path1` is a prefix of `path2`, so the `while` loop ends when `i == path1.size()`, leaving `answer = p` (`5`).

2. **Root Is One of the Target Nodes (Example 3: `p = 1`, `q = 2`):**

   * `path1 = [1]`, `path2 = [1, 2]`. After `i = 0`, the loop exits and returns `1`.

3. **Nodes in Completely Different Subtrees (Example 1: `p = 5`, `q = 1`):**

   * Paths diverge right after `root`, returning `root` (`3`).