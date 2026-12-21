class Solution {
public:

    bool capacity(vector<int>&arr , int capaciity , int days){
        int n = arr.size();
        int cnt = 0 ;
        int totalday = 0;
        for(int i = 0 ; i<n ; i++){
            if(cnt +arr[i] <= capaciity){
                cnt += arr[i];
            }else{
                totalday++;
                cnt = arr[i] ;
            }
        }
        if(cnt != 0 ) totalday++;

        return totalday <= days;
    }

    int shipWithinDays(vector<int>& weights, int days) {
        int n = weights.size();
        int maxi = 0  ;
        long long ans = 0 ;
        long long totalwei= 0;
        for(int i = 0 ; i<n ; i++){
            maxi = max(maxi , weights[i]);
            totalwei += weights[i];
        }

        int low = maxi;
        int high = totalwei;
        while(low<= high){
            int mid = low+(high - low)/2;
            if(capacity(weights , mid ,days)){
                ans = mid;
                high = mid-1;
            }else{
                low = mid+1;
            }
        }
        return ans;
    }
};