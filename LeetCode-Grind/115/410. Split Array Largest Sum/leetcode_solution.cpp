class Solution {
public:
    int splitArray(vector<int>& nums, int k) {
        
        int n = nums.size() ;
        int low = 0 ;
        int high = 0 ;
        int ans = 0 ;
        
        for (int i = 0 ; i < n ; i++)
        {
            low = max(low , nums[i]) ;
            high += nums[i] ;

        }

        while (low <= high)
        {
            int mid = low + (high - low) / 2 ;
            int count = countSubarray(nums , mid) ;

            if (count <= k)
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

    int countSubarray (vector < int >& nums , int capacity)
    {
        int n = nums.size() ;
        int count = 1 ;
        int sum = 0 ;

        for (int i = 0 ; i < n ; i++)
        {
            if (sum + nums[i] <= capacity)
            {
                sum += nums[i] ;
            }

            else 
            {
                count++ ;
                sum = nums[i] ;
            }
        }

        return count ;
    }
};