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