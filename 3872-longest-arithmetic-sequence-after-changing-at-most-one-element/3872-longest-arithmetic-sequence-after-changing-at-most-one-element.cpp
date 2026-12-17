class Solution {
public:
    int longestArithmetic(vector<int>& nums) {
        int n = nums.size();

        vector<int> diff(n, 0);

        for(int i = 1; i < n; i++) {
            diff[i] = nums[i] - nums[i-1];
        }

        vector<int> pre(n, 2);
        vector<int> suf(n, 2);

        pre[0] = 1;
        suf[n-1] = 1;

        // Longest arithmetic subarray ending at i
        for(int i = 2; i < n; i++) {
            if(diff[i] == diff[i-1]) {
                pre[i] = pre[i-1] + 1;
            }
        }

        // Longest arithmetic subarray starting at i
        for(int i = n-3; i >= 0; i--) {
            if(diff[i+1] == diff[i+2]) {
                suf[i] = suf[i+1] + 1;
            }
        }

        int ans = 3;

        for(int i = 0; i < n; i++) {

            ans = max(ans, max(pre[i], suf[i]));

            // Change current element to extend left
            if(i > 0) {
                ans = max(ans, pre[i-1] + 1);
            }

            // Change current element to extend right
            if(i+1 < n) {
                ans = max(ans, suf[i+1] + 1);
            }

            // Change current element to connect both sides
            if(i > 0 && i < n-1) {

                int d = nums[i+1] - nums[i-1];

                if(d % 2 == 0) {

                    d = d / 2;

                    int len = 3;

                    if(i > 1 && d == diff[i-1]) {
                        len += pre[i-1] - 1;
                    }

                    if(i < n-2 && d == diff[i+2]) {
                        len += suf[i+1] - 1;
                    }

                    ans = max(ans, len);
                }
            }
        }

        return ans;
    }
};