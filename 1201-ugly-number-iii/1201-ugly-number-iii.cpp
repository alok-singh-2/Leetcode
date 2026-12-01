
class Solution {
public:

    long long lcmVal(long long a, long long b) {
        return (a / gcd(a, b)) * b;
    }

    int nthUglyNumber(int n, int a, int b, int c) {

        long long ab = lcmVal(a, b);
        long long ac = lcmVal(a, c);
        long long bc = lcmVal(b, c);

        long long abc = lcmVal(ab, c);

        long long low = 1;
        long long high = 2000000000;

        while(low < high) {

            long long mid = low + (high - low) / 2;

            long long count = mid / a + mid / b + mid / c
                            - mid / ab - mid / ac - mid / bc
                            + mid / abc;

            if(count >= n) {
                high = mid;
            }
            else {
                low = mid + 1;
            }
        }

        return (int)low;
    }
};
