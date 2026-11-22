#include <cstdio>
#include <algorithm>
#include <vector>

using namespace std;

typedef long long ll;

int main(){
    int n,ans = 0;
    ll k;
    if (scanf("%d %lld", &n, &k) != 2) return 0;
    vector<ll> nums(n);
    for (auto &x : nums) {
        if (scanf("%lld", &x) != 1) return 0;
    }
    // R[j] megalyterh afksousa ypakolouthia arxizontas apo j
    vector<int> R(n); 
    vector<ll> t;
    t.reserve(n);
    for (int j = n - 1; j >= 0; --j) { 
        ll v = -nums[j];
        auto it = lower_bound(t.begin(), t.end(), v);
        R[j] = int(it - t.begin()) + 1; 
        if (it == t.end()) t.push_back(v); 
        else *it = v; 
    }
    t.clear();
    // LIS gia p[0..j-1] me p[j-1] < p[j] + K
    for (int j = 0; j < n; ++j) {
        int pos = int(lower_bound(t.begin(), t.end(), nums[j] + k) - t.begin()); 
        ans = max(ans, pos + R[j]);
        auto it = lower_bound(t.begin(), t.end(), nums[j]); 
        if (it == t.end()) t.push_back(nums[j]);
        else *it = nums[j];
    }
    printf("%d\n", ans);
    return 0;
}
