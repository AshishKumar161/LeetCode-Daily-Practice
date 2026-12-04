class Solution {
public:
    int findKthPositive(vector<int>& nums, int k) {
        
        int n = nums.size() ;
        int low = 0 ;
        int high = n - 1 ;

        while (low <= high)
        {
            int mid = low + (high - low) / 2 ;
            int temp = nums[mid] - (mid + 1) ;

            if (temp < k)
            {
                low = mid + 1 ;
            }

            else 
            {
                high = mid - 1 ;
            }

        }

        return low + k ;

    }
};