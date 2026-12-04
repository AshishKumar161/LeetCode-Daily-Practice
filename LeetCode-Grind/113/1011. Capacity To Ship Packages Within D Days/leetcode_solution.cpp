class Solution {
public:
    int shipWithinDays(vector<int>& nums, int days) {
        
        int n = nums.size() ;
        int low = 0 ;
        int high = 0 ;
        int ans = 0 ;

        for (int i = 0 ; i < n ; i++)
        {
            high += nums[i] ;

            if (nums[i] > low)
            {
                low = nums[i] ;
            }
        }

        while (low <= high)
        {
            int mid = low + (high - low) / 2 ;
            int temp = 0 ;
            int count = 1 ;

            for (int i = 0 ; i < n ; i++)
            {
                if (temp + nums[i] > mid)
                {
                    temp = 0 ;
                    count++ ;
                }

                temp += nums[i] ;

            }

            if (count > days)
            {
                low = mid + 1 ;
            }

            else
            {
                ans = mid ;
                high = mid - 1 ;
            }

        }

        return ans ;

    }
};