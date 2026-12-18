class Solution
{
public:
    int widthOfBinaryTree(TreeNode *root)
    {

        queue<pair<TreeNode *, unsigned long long>> q;

        q.push({root, 0});
        unsigned long long ans = 0;

        while (!q.empty())
        {
            unsigned long long minIndex = q.front().second;
            unsigned long long first = 0;
            unsigned long long last = 0;
            unsigned long long n = q.size();

            for (unsigned long long i = 0; i < n; i++)
            {
                pair<TreeNode *, unsigned long long> p = q.front();
                q.pop();

                TreeNode *Node = p.first;
                unsigned long long index = p.second;

                if (i == 0)
                {
                    first = index;
                }

                if (i == n - 1)
                {
                    last = index;
                }

                if (Node->left != NULL)
                {
                    q.push({Node->left, 2 * index + 1});
                }

                if (Node->right != NULL)
                {
                    q.push({Node->right, 2 * index + 2});
                }
            }

            ans = max(ans, last - first + 1);
        }

        return ans;
    }
};