#include <iostream>
using namespace std;
int trailingZeros(int n) {
    int count = 0;
    while (n > 0) {
        n /= 5;
        count += n;
    }
    return count;
}

int smallestNumber(int k) {
    int lo = 0;
    int hi = 5 * (k + 1);
    int ans = hi;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        if (trailingZeros(mid) >= k) {
            ans = mid;
            hi = mid - 1;
        } else {
            lo = mid + 1;
        }
    }
    return ans;
}
int main() {
    int k;
    cout << "Enter the desired number of trailing zeros: ";
    if (!(cin >> k))
        return 0;
    cout << smallestNumber(k) << "\n";
    return 0;
}
