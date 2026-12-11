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