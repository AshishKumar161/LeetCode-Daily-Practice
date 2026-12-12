class Solution {
public:

    int ans = INT_MIN ;

    int maxPathSum(TreeNode* root) {        
        
        maxSum(root) ;
        return ans ;
    }

    int maxSum (TreeNode* root)
    {
        if (root == NULL)
        {
            return 0 ;
        }

        int leftsum = max (0 , maxSum(root -> left)) ;
        int rightsum = max (0 , maxSum(root -> right)) ;

        int currsum = root -> val + leftsum + rightsum ;

        ans = max (currsum , ans) ;

        return root -> val + max(leftsum , rightsum) ;
    }
};