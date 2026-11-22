/* 
 * ans(t,a,b) = P[t] - min{ P[k] : max(0,t-b) <= k <= t-a }, 
 * sparse-table RMQ on prefix sums; P is a static array, so we prefer RMQ 
 * implemented by sparse table. 
 */

#include <cstdio>
#include <algorithm>
using namespace std;

typedef long long ll; // 64-bit integer, as the problem statement allows 10^9 integers and 10^5 queries, so the sum can be up to 10^14.

const int MAXN=200001, LOG=18; // Ν + 1 <= 2*10^5, so log2(N+1) <= 18.
static ll sp[LOG][MAXN];   // sp[k][i] = min P[i .. i+2^k-1]; sp[0] = P = prefix sums table.
static int lg[MAXN+1];     // table of logarithms; lg[L] = floor(log2 L)

int main(){
    int n, q; // N,Q of the problem statement.
    scanf("%d %d", &n, &q); 
    sp[0][0]=0;

    // for each station, read gi gain & P[i] = P[i−1] + gi.
    for(int i=1;i<n+1;++i){ ll g; scanf("%lld", &g); sp[0][i]=sp[0][i-1]+g; }

    // logarithms table
    int np = n+1;
    lg[1]=0; 
    for(int i=2;i<np+1;++i) lg[i]=lg[i/2]+1; // floor(log2 i) = floor(log2 (i/2)) + 1

    // sparse table for RMQ in Prefix Sums P table - preprocess
    for(int j=1;(1<<j)<np+1;++j) // while 2^j ≤ np (block in P[0..N])
        for(int i=0;i+(1<<j)<np+1;++i) // while the block [i, i+2^j-1] ends at ≤ N
            sp[j][i] = min(sp[j-1][i], sp[j-1][i+(1<<(j-1))]);

    // answer to queries ((t,a,b), # = Q) at O(1) per query, after O(N log N) preprocessing.
    // we just need 2 lookups in sp table and 1 min() op.
    while(q--){
        int t, a, b;
        scanf("%d %d %d", &t, &a, &b);

        int lo = t-b; 
        if(lo<0) {lo=0;} // ReLU(t-b)
        int hi = t-a;
        int k = lg[hi-lo+1]; // find the maximum jump size 2^k that is in the range [lo, hi]

        ll npn = min(sp[k][lo], sp[k][hi-(1<<k)+1]); // 2 lookups in sp & 1 min op; the blocks can overlap, but min op is ok with that.

        // t is fixed destination for all Q so P[t] is a const.
        printf("%lld\n", sp[0][t]-npn); // ans(t,a,b) = P[t] - min{ P[k] : max(0,t-b) <= k <= t-a }
    }
}
