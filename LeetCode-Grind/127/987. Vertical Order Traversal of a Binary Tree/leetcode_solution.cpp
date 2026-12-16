class Solution
{
public:
    vector<vector<int>> node;

    vector<vector<int>> verticalTraversal(TreeNode *root)
    {
        solve(root, 0, 0);

        sort(node.begin(), node.end(), compare);

        vector<vector<int>> ans;
        int prevcol = INT_MIN;

        for (int i = 0; i < node.size(); i++)
        {
            if (node[i][0] != prevcol)
            {
                ans.push_back({});
                prevcol = node[i][0];
            }

            ans.back().push_back(node[i][2]);
        }

        return ans;
    }

    void solve(TreeNode *root, int row, int col)
    {
        if (root == NULL)
        {
            return;
        }

        node.push_back({col, row, root->val});

        solve(root->left, row + 1, col - 1);
        solve(root->right, row + 1, col + 1);
    }

    static bool compare(vector<int> &a, vector<int> &b)
    {
        if (a[0] != b[0])
        {
            return a[0] < b[0];
        }

        if (a[1] != b[1])
        {
            return a[1] < b[1];
        }

        return a[2] < b[2];
    }
};