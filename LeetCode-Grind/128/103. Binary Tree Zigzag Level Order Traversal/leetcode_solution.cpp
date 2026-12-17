class Solution
{
public:
    vector<vector<int>> zigzagLevelOrder(TreeNode *root)
    {
        vector<vector<int>> ans;
        if (root == NULL)
        {
            return ans;
        }

        bool LeftToRight = true;

        queue<TreeNode *> q;
        q.push(root);

        while (q.size() > 0)
        {
            vector<int> level;
            int n = q.size();

            for (int i = 0; i < n; i++)
            {
                TreeNode *curr = q.front();
                q.pop();

                level.push_back(curr->val);

                if (curr->left != NULL)
                {
                    q.push(curr->left);
                }

                if (curr->right != NULL)
                {
                    q.push(curr->right);
                }
            }

            if (!LeftToRight)
            {
                reverse(level.begin(), level.end());
            }

            ans.push_back(level);
            LeftToRight = !LeftToRight;
        }

        return ans;
    }
};