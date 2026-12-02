class Solution {
public:
    int minEatingSpeed(vector<int>& nums, int h) {
        int n = nums.size() ;
        int high = 0 ;
        int low = 1 ;

        for (int i = 0 ; i < n ;i++)
        {
            if (nums[i] > high)
            {
                high = nums[i] ;
            }

        }

        int result = high ;

        while (low <= high)
        {
            int mid = low + (high - low) / 2 ;
            long long hours = 0 ;

            for (int i = 0 ; i < n ; i++)
            {
                if (nums[i] % mid == 0)
                {
                    hours += nums[i] / mid ;
                }

                else
                {
                    hours += (nums[i] / mid) + 1 ;
                }
            }

            if (hours <= h)
            {
                result = mid ;
                high = mid - 1 ;
            }

            else 
            {
                low = mid + 1 ;
            }

        }

        return result ;
    }
};