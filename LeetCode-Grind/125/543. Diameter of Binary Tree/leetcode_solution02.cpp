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