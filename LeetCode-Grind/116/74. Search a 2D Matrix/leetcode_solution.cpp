class Solution {
public:
    bool searchMatrix(vector<vector<int>>& nums, int target) {
        int m = nums.size();
        int n = nums[0].size() ;
        int low = 0 ;
        int high = m * n - 1 ;

        while (low <= high)
        {
            int mid = low + (high - low) / 2 ;
            int row = mid / n ;
            int col = mid % n ;

            if (nums[row][col] == target)
            {
                return true ;
            } 

            else if (nums[row][col] < target)
            {
                low = mid + 1 ;
            }

            else 
            {
                high = mid - 1 ;
            }

        }

        return false ;
    }
};