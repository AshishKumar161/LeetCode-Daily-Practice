alignas(16) static char buf[16 << 20];
static size_t pos = 0;
void *operator new(size_t s)
{
    size_t aligned = (s + 15) & ~15;
    pos += aligned;
    return buf + pos - aligned;
}
void *operator new[](size_t s) { return operator new(s); }
void operator delete(void *) noexcept {}
void operator delete(void *, size_t) noexcept {}
void operator delete[](void *) noexcept {}
void operator delete[](void *, size_t) noexcept {}

class Solution
{
public:
    vector<int> rightSideView(TreeNode *root)
    {

        vector<int> ans;
        if (root == NULL)
        {
            return ans;
        }

        queue<TreeNode *> q;
        q.push(root);

        while (q.size() > 0)
        {
            int n = q.size();

            vector<int> level;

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

            ans.push_back(level.back());
        }

        return ans;
    }
};