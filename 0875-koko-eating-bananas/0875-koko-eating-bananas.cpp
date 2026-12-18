class Solution {
public:

    long long fun(vector<int>&piles , int mid){
        int n = piles.size();
        long long thour = 0;
        for(int i = 0 ; i<n ; i++){
            thour += ceil((double)piles[i] / (double) mid);
        }
        return thour;
    }


    int minEatingSpeed(vector<int>& piles, int h) {
        int maxi = *max_element(piles.begin() , piles.end());
        int low = 1;
        int high = maxi;
        int ans = INT_MAX;
        while(low<=high){
            int mid = low+(high-low)/2;
            long long totalhour = fun(piles , mid);

            if(totalhour<=h){
                ans = mid;
                high = mid-1;
            }else{
                low = mid+1;
            }
        }
        return ans;
    }
};