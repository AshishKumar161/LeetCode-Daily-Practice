# LeetCode 543: Diameter of Binary Tree - Detailed Explanation

## 1. Problem Understanding & Core Intuition

* The **diameter** of a binary tree is the **maximum number of edges** on a simple path between any two nodes in the tree.

* **Key Observation:**

  * For any node `u`, the longest path that **passes through `u` as its highest point (turning point)** has length:

    $$
    \text{diameter\_through}(u) = \text{height}(u \rightarrow \text{left}) + \text{height}(u \rightarrow \text{right})
    $$

  * However, the overall diameter of the tree does **not** have to pass through the root—it could lie entirely inside the left subtree or entirely inside the right subtree.

  * Therefore, we must consider `leftheight + rightheight` at **every** node in the tree and take the global maximum.

* We can solve this in two ways:

  1. **Approach 1 (Top-Down Recursive DFS — $\mathcal{O}(n^2)$):** At every node, explicitly compute `height(root -> left) + height(root -> right)` and compare it with the diameters of the left and right subtrees.

  2. **Approach 2 (Bottom-Up Single-Pass DFS — $\mathcal{O}(n)$ Optimal):** Compute heights bottom-up in a single traversal while updating a member variable `ans = max(ans, leftheight + rightheight)` at every node along the way.

## 2. Approach 1: Top-Down Recursive DFS ($\mathcal{O}(n^2)$ Time)

### Code Implementation (Code 1)

```cpp
class Solution {
public:
    int diameterOfBinaryTree(TreeNode* root) {

        if (root == NULL)
        {
            return 0 ;
        }        

        int leftheight = height (root -> left) ;
        int rightheight = height (root -> right) ;

        int throughroot =  leftheight + rightheight ;
        int leftdiameter = diameterOfBinaryTree (root -> left) ;
        int rightdiameter = diameterOfBinaryTree (root -> right) ;

        return max ({throughroot , leftdiameter , rightdiameter}) ;
    }

    int height (TreeNode* root)
    {
        if (root == NULL)
        {
            return 0 ;
        }

        int leftheight = height (root -> left) ;
        int rightheight = height (root -> right) ;

        return max(leftheight , rightheight) + 1 ;
    }
};
```

### Detailed Logic Breakdown:

1. **Base Case (`root == NULL`):** An empty tree has diameter `0`.

2. **Three Candidates at Every Node:**

   * `throughroot = leftheight + rightheight`: Longest path passing through `root`.

   * `leftdiameter = diameterOfBinaryTree(root -> left)`: Longest path strictly inside the left subtree.

   * `rightdiameter = diameterOfBinaryTree(root -> right)`: Longest path strictly inside the right subtree.

3. **Combine:** Returns `max({throughroot, leftdiameter, rightdiameter})`.

## 3. Approach 2 (Primary / Optimal): Bottom-Up Single-Pass DFS ($\mathcal{O}(n)$ Time)

### Code Implementation (Code 2)

```cpp
class Solution {
public:

    int ans = INT_MIN ;

    int diameterOfBinaryTree(TreeNode* root) {
        height(root) ;

        return ans ;
    }

    int height (TreeNode*  root)
    {
        if (root == NULL)
        {
            return NULL ;
        }

        int leftheight = height (root -> left) ;
        int rightheight = height (root -> right) ;

        ans =  max(ans , (leftheight + rightheight)) ;

        return max (leftheight , rightheight) + 1 ;
    }
};
```

### Detailed Logic Breakdown:

1. **Eliminating Redundant Height Calculations:**

   * Instead of calling `height()` separately from `diameterOfBinaryTree()` at every node, `height()` does **both jobs in one pass**:

     * Updates the global maximum diameter: `ans = max(ans, (leftheight + rightheight));`

     * Returns the current subtree's height: `max(leftheight, rightheight) + 1` to its parent.

2. **Base Case Note:** `return NULL;` evaluates to `0` in C++ (returning `0` explicitly is also standard practice for `int` functions).

## 4. Comprehensive Dry Run (Approach 2 — Bottom-Up)

### Test Case 1: `root = [1, 2, 3, 4, 5]`

```text
        1
       / \
      2   3
     / \
    4   5
```

| Step | Node Finished | `leftheight` | `rightheight` | `leftheight + rightheight` | Updated `ans` | Returned Height | 
| ----- | ----- | ----- | ----- | ----- | ----- | ----- | 
| **1** | `4` | $0$ | $0$ | $0$ | $0$ | $1$ | 
| **2** | `5` | $0$ | $0$ | $0$ | $0$ | $1$ | 
| **3** | `2` | $1$ | $1$ | $2$ | $2$ | $2$ | 
| **4** | `3` | $0$ | $0$ | $0$ | $2$ | $1$ | 
| **5** | `1` | $2$ | $1$ | $3$ | $3$ | $3$ | 

* **Final Output:** `ans = 3` (corresponding to path `4 -> 2 -> 1 -> 3` or `5 -> 2 -> 1 -> 3`).

## 5. Complexity Analysis & Comparison

Let $n$ be the number of nodes and $h$ be the height of the tree.

| Metric | Code 1 (Top-Down DFS) | Code 2 (Bottom-Up Single-Pass DFS) | 
| ----- | ----- | ----- | 
| **Time Complexity** | $\mathcal{O}(n^2)$ worst-case (skewed tree), $\mathcal{O}(n \log n)$ balanced | $\mathcal{O}(n)$ — visits every node **exact once** | 
| **Space Complexity** | $\mathcal{O}(h)$ recursion stack ($\mathcal{O}(n)$ worst-case) | $\mathcal{O}(h)$ recursion stack ($\mathcal{O}(n)$ worst-case) | 
| **Recommendation** | Easy to reason about initially | Primary / Optimal | 

## 6. Edge Cases Handled

1. **Single Node Tree (`root = [1]`):**

   * `leftheight = 0`, `rightheight = 0` $\rightarrow$ `ans = max(INT_MIN, 0) = 0`. Returns `0` (zero edges).

2. **Two Node Tree (`root = [1, 2]`):**

   * Node `2` returns height `1`; Node `1` has `leftheight = 1, rightheight = 0` $\rightarrow$ `ans = 1`.

3. **Longest Path Does Not Pass Through Root:**

   * Because `ans` is updated at **every** node during the postorder traversal, any longer path contained inside a deeper subtree is still captured.