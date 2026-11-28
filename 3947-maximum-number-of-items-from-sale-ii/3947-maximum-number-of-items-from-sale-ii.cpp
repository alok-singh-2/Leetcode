
class Solution {
public:
    int maximumSaleItems(vector<vector<int>>& items, int budget) {

        int n = items.size();

        int maxFactor = 0;
        int minPrice = INT_MAX;

        for(int i = 0; i < n; i++) {
            maxFactor = max(maxFactor, items[i][0]);
            minPrice = min(minPrice, items[i][1]);
        }

        vector<int> freq(maxFactor + 1, 0);

        for(int i = 0; i < n; i++) {
            freq[items[i][0]]++;
        }

       
        vector<int> total = freq;

        for(int i = 1; i <= maxFactor; i++) {
            for(int j = i * 2; j <= maxFactor; j += i) {
                total[i] += freq[j];
            }
        }

        sort(items.begin(), items.end(),
             [](vector<int>& a, vector<int>& b) {
                 return a[1] < b[1];
             });

        long long ans = 0;
        long long remaining = budget;

        for(int i = 0; i < n; i++) {

            int factor = items[i][0];
            int price = items[i][1];

            if(price >= 2LL * minPrice) {
                break;
            }

            int gain = total[factor] - 1;

            long long take = min(
                (long long)gain,
                remaining / price
            );

            ans += take * 2;
            remaining -= take * price;
        }

        ans += remaining / minPrice;

        return (int)ans;
    }
};
