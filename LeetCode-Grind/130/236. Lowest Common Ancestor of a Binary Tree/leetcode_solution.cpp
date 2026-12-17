class Solution
{
public:
    TreeNode *lowestCommonAncestor(TreeNode *root, TreeNode *p, TreeNode *q)
    {

        vector<TreeNode *> path1;
        vector<TreeNode *> path2;

        path(root, p, path1);
        path(root, q, path2);

        TreeNode *answer = NULL;

        int i = 0;

        while (i < path1.size() && i < path2.size())
        {
            if (path1[i] != path2[i])
            {
                break;
            }

            answer = path1[i];
            i++;
        }

        return answer;
    }

    bool path(TreeNode *root, TreeNode *target, vector<TreeNode *> &temp)
    {
        if (root == NULL)
        {
            return false;
        }

        temp.push_back(root);

        if (root == target)
        {
            return true;
        }

        if (path(root->left, target, temp))
        {
            return true;
        }

        if (path(root->right, target, temp))
        {
            return true;
        }

        temp.pop_back();

        return false;
    }
};