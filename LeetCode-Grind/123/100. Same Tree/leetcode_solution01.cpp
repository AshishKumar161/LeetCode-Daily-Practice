class Solution {
public:
    bool isSameTree(TreeNode* p, TreeNode* q) {
        vector < int > ans1 ;
        vector < int > ans2 ;
        
        preorder (p , ans1) ;
        preorder (q , ans2) ;

        return ans1 == ans2 ;
    }

    void preorder (TreeNode* root , vector < int >& ans)
    {
        if (root == NULL)
        {
            ans.push_back(INT_MIN) ;
            return ;
        }

        ans.push_back(root -> val) ;

        preorder (root -> left , ans) ;
        preorder (root -> right , ans) ;


    }
};