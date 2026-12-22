class Solution {
public:

    int smallest(vector<int> &nums , int mid , int k){
        long long totalpage = 0 ;
        long long totalsubarray = 1;

        for(int i = 0 ; i<nums.size();i++){
            if(totalpage+nums[i] <= mid){
                totalpage += nums[i];
            }else{
                totalsubarray++;
                totalpage = nums[i];
            }
        }
        return totalsubarray;
    }



    int splitArray(vector<int>& nums, int k) {
        int n = nums.size();
        if(n<k)return -1;
        long long maxi = INT_MIN;
        long long totalsum = 0 ;
        for(int i = 0 ; i<n ; i++){
            maxi = max(maxi , (long long)nums[i]);
            totalsum += nums[i];
        }

        long long ans = 1;
        long long low = maxi;
        long long high = totalsum;
        while(low<= high){
            long long mid = low+(high -low)/2;
            if(smallest(nums , mid , k) > k){
                low = mid+1;
            }else{
                high = mid-1;
                ans = mid;
            }
        }
        return ans;
    }
};