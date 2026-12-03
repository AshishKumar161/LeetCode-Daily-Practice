class Solution {
public:
    int minDays(vector<int>& nums, int m, int k) {

        int n = nums.size() ;

        if ((long long)m * k > n)
        {
            return -1 ;
        }

        int low = 1 ;
        int high = 0 ;
        int ans = -1 ;

        for (int i = 0 ; i < n ; i++)
        {
            if (nums[i] > high)
            {
                high = nums[i] ;
            }
        }

        while (low <= high)
        {
            int mid = low + (high - low) / 2 ;

            int count = 0 ;
            int bouquet = 0 ;

            for (int i = 0 ; i < n ; i++)
            {
                if (nums[i] <= mid)
                {
                    count++ ;

                    if (count == k)
                    {
                        bouquet++ ;
                        count = 0 ;
                    }
                }
                else
                {
                    count = 0 ;
                }
            }

            if (bouquet >= m)
            {
                ans = mid ;
                high = mid - 1 ;
            }
            else
            {
                low = mid + 1 ;
            }
        }

        return ans ;
    }
};
