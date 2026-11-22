#include <cstdio>
#include <algorithm>
using namespace std;

typedef long long ll;

const int MAX=200001, M=18; // afou N + 1 <= 2*10^5, so log2(N+1) <= 18.
static ll lookup[M][MAX];   
static int floor_log[MAX+1];

int main(){
    int n, q; 
    scanf("%d %d", &n, &q); 
    lookup[0][0]=0; // init gia ton sparse table
    for(int i=1;i<n+1;++i){ 
        ll g; 
        scanf("%lld", &g); lookup[0][i]=lookup[0][i-1]+g; 
    } // read gi
    int np = n+1;
    floor_log[1]=0; 
    for(int i=2;i<np+1;++i) floor_log[i]=floor_log[i/2]+1; // pinakas gia logs 
    for(int j=1;(1<<j)<np+1;++j){ // 2^j <= np 
        for(int i=0;i+(1<<j)<np+1;++i){ // i+2^j-1 <= N
            lookup[j][i] = min(lookup[j-1][i], lookup[j-1][i+(1<<(j-1))]);
        }
    }
    while(q--){
        int t, a, b;
        scanf("%d %d %d", &t, &a, &b);
        int l = t-b; 
        if(l<0) {l=0;} // ReLU(t-b)
        int h = t-a;
        int k = floor_log[h-l+1]; // max k: 2^k valid in lo,hi diasthma
        ll npn = min(lookup[k][l], lookup[k][h-(1<<k)+1]);
        // P[t] fixed
        printf("%lld\n", lookup[0][t]-npn); // ans = P[t] - min{P[k] s.t max(0,t-b) <= k <= t-a}
    }
    return 0;
}



