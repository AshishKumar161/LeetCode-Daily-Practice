class Solution {
public:
    int smallestDivisor(vector<int>& nums, int threshold) {
         
        int n = nums.size() ;
        int low = 1 ;
        int high = n - 1 ;
        int largest = nums[0] ;

        for (int i = 1; i < n; i++)
        {
            if (nums[i] > largest)
            {
                largest = nums[i];
            } 
        }
        
        high = largest ;
        int ans = largest ;
        

        while (low <= high)
        {
            int answer = 0 ;
            int mid = low + (high - low) / 2 ;

            for (int i = 0 ; i < n ; i++)
            {
                if (nums[i] % mid == 0)
                {
                    int temp = nums[i] / mid ;
                    answer += temp ;
                }
                else 
                {
                    int temp = (nums[i] / mid) + 1 ;
                    answer += temp ;
                }
            }

            if (answer <= threshold)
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