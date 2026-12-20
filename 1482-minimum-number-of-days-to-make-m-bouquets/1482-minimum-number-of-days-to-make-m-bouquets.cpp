class Solution {
public:
    bool possible(vector<int> &arr , int mid , int m , int k){
        int cnt = 0 ;
        int nobuk = 0 ;
        for(int i = 0 ; i<arr.size() ; i++){
            if(arr[i]<= mid){
                cnt++;
            }else{
                nobuk += cnt/k;
                cnt = 0;
            }
        }
        nobuk += cnt/k;
        return nobuk >=m;
    }


    int minDays(vector<int>& bloomDay, int m, int k) {
        int n = bloomDay.size();
        int ans = -1;
        long long val = m * 1LL * k *1LL;
        if(val>n) return -1;

        int MAX = INT_MIN;
        int MIN = INT_MAX;
        for(int i = 0 ; i<n ; i++){
            MIN = min(MIN , bloomDay[i]);
            MAX = max(MAX , bloomDay[i]);
           

        }
        int low = MIN ;
        int high = MAX;
            while(low <= high){
                int mid = low+(high-low)/2;
                if(possible(bloomDay , mid , m , k)){
                    ans = mid;
                    high = mid-1;
                }else{
                    low = mid+1;
                }
            }
        
        return ans;
    }
};