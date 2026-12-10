# LeetCode 105: Construct Binary Tree from Preorder and Inorder Traversal - Detailed Explanation

## 1. Problem Understanding & Core Intuition

* We are given the `preorder` (`Root -> Left -> Right`) and `inorder` (`Left -> Root -> Right`) traversals of a binary tree with **unique** node values, and we need to reconstruct the exact original tree.

* **Key Observation (Divide and Conquer):**

  1. **Root Identification from `preorder`:** The very first element of `preorder` is always the root of the entire tree. More generally, as we advance a pointer `prefix` through `preorder` from left to right, `preorder[prefix]` always gives the root of the current subtree we are building.

  2. **Subtree Partitioning from `inorder`:** Once we know the current root's value, we locate its `index` inside the current `inorder` range `[left, right]`. Because `inorder` visits `Left -> Root -> Right`:

     * All elements in `[left, index - 1]` belong to the **left subtree**.

     * All elements in `[index + 1, right]` belong to the **right subtree**.

  3. **Order of Recursive Calls Matters:** Because `preorder` visits `Root -> Left -> Right` and `prefix` is passed **by reference** (`int& prefix`), we **must** build `root -> left` completely before `root -> right`. By the time the left subtree finishes, `prefix` will automatically point to the exact root of the right subtree.

## 2. Code Implementation Walkthrough

```cpp
class Solution {
public:
    TreeNode* buildTree(vector<int>& preorder, vector<int>& inorder) {
        int prefix = 0 ;
        return traversal (preorder , inorder , prefix , 0 , inorder.size() - 1 ) ;
    }

    TreeNode* traversal (vector < int >& preorder , vector < int > & inorder , int& prefix , int left , int right)
    {
        if (left > right)
        {
            return NULL ;
        }

        TreeNode* root = new TreeNode(preorder[prefix]) ;
        prefix++ ;

        int index = search(inorder , left , right , root -> val) ;

        root -> left = traversal (preorder , inorder , prefix , left , index - 1) ;
        root -> right = traversal (preorder , inorder , prefix , index + 1 , right) ;

        return root ;

    }

    int search (vector < int >& inorder , int left , int right , int vals)
    {
        for (int i = left ; i <= right ; i++)
        {
            if (inorder[i] == vals)
            {
                return i ;
            }
        }

        return -1 ;
    }

};
```

### Detailed Logic Breakdown:

1. **Wrapper Function (`buildTree`):**

   * Initializes `prefix = 0` to track our current position in `preorder`.

   * Calls `traversal(preorder, inorder, prefix, 0, inorder.size() - 1)` covering the entire `inorder` array.

2. **Base Case (`if (left > right) return NULL;`):**

   * When the current `inorder` window `[left, right]` is empty, there are no nodes in this subtree $\rightarrow$ return `NULL`.

3. **Node Creation & Partitioning:**

   * Creates `TreeNode* root = new TreeNode(preorder[prefix])` and increments `prefix++`.

   * Calls `search(inorder, left, right, root -> val)` to find `index`, the position of `root -> val` within `[left, right]`.

4. **Recursive Subtree Construction:**

   * `root -> left = traversal(preorder, inorder, prefix, left, index - 1);` builds the left subtree.

   * `root -> right = traversal(preorder, inorder, prefix, index + 1, right);` builds the right subtree.

   * Returns `root`.

## 3. Comprehensive Dry Run

### Test Case 1: `preorder = [3, 9, 20, 15, 7]`, `inorder = [9, 3, 15, 20, 7]`

| Step | Call (`[left, right]`) | `prefix` Before | Node Created | `index` in `inorder` | Left Range | Right Range |
| ----- | ----- | ----- | ----- | ----- | ----- | ----- |
| **1** | `traversal([0, 4])` | $0$ | `3` | $1$ | `[0, 0]` | `[2, 4]` |
| **2** | `traversal([0, 0])` | $1$ | `9` | $0$ | `[0, -1]` (`NULL`) | `[1, 0]` (`NULL`) |
| **3** | `traversal([2, 4])` | $2$ | `20` | $3$ | `[2, 2]` | `[4, 4]` |
| **4** | `traversal([2, 2])` | $3$ | `15` | $2$ | `[2, 1]` (`NULL`) | `[3, 2]` (`NULL`) |
| **5** | `traversal([4, 4])` | $4$ | `7` | $4$ | `[4, 3]` (`NULL`) | `[5, 4]` (`NULL`) |

* **Reconstructed Tree:**

```text
      3
     / \
    9  20
      /  \
     15   7
```

* **Final Output:** `[3, 9, 20, null, null, 15, 7]`.

## 4. Complexity Analysis

* **Time Complexity:** $\mathcal{O}(n^2)$ worst-case, $\mathcal{O}(n \log n)$ average-case

  * For each of the $n$ nodes, `search` performs a linear scan over the current `[left, right]` subarray.

  * **Balanced Tree:** Each level scans $n$ elements across $\log n$ levels $\rightarrow \mathcal{O}(n \log n)$.

  * **Skewed Tree (worst case):** Scans $n + (n - 1) + \dots + 1 = \frac{n(n + 1)}{2} \rightarrow \mathcal{O}(n^2)$.

  * *(Note: Storing `inorder` value-to-index mappings in an `unordered_map<int, int>` can reduce lookup time to $\mathcal{O}(1)$, bringing total time down to $\mathcal{O}(n)$.)*

* **Space Complexity:** $\mathcal{O}(h)$ auxiliary space ($\mathcal{O}(n)$ worst-case)

  * The recursion call stack grows to the height $h$ of the tree ($\mathcal{O}(\log n)$ for balanced trees, $\mathcal{O}(n)$ for skewed trees), excluding the $\mathcal{O}(n)$ memory allocated for the constructed `TreeNode`s.

## 5. Edge Cases Handled

1. **Single Node Tree (`preorder = [-1]`, `inorder = [-1]`):**

   * `left = 0, right = 0` creates node `-1` with `index = 0`. Both recursive calls `[0, -1]` and `[1, 0]` hit `left > right` and return `NULL`.

2. **Completely Left-Skewed or Right-Skewed Tree:**

   * One of the two recursive calls immediately hits `left > right` and returns `NULL`, while the other continues building the chain cleanly.