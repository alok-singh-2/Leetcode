
class Solution {
public:
    long long maxProduct(vector<int>& nums) {
        long long maxi = 0;
        long long second = 0;

        for (int x : nums) {
            long long val = abs((long long)x);

            if (val > maxi) {
                second = maxi;
                maxi = val;
            }
            else if (val > second) {
                second = val;
            }
        }

        return maxi * second * 100000;
    }
};
