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