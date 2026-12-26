/*
Approach:
1. Build a directed graph `adj` (`a -> b`) and compute the in-degree `indeg[b]` for every level.
2. Push all nodes with `indeg[i] == 0` into queue `q` for Kahn's topological sort, and initialize `dp[1] = 1` (number of ways to reach level 1).
3. Pop each node `temp` from `q`, add `dp[temp]` modulo `1e9+7` to `dp[x]` for every outgoing edge `temp -> x`, decrement `indeg[x]`, and push `x` when `indeg[x]` reaches 0.
4. Print `dp[n]`, the total number of paths from level 1 to level `n`.

Time & Space Complexity:
- Time Complexity: O(n + m) to process every node and directed edge once in Kahn's BFS (plus O(MAXN log log MAXN) template precomputation).
- Space Complexity: O(n + m) for `adj`, `indeg`, `dp`, and the queue (plus O(MAXN) precomputed template arrays).
*/

#include <bits/stdc++.h>
using namespace std;

// -------------------- TYPEDEFS --------------------
#define int long long
#define double long double
#define vi vector<int>
#define vb vector<bool>
#define vvi vector<vi>
#define pll pair<int,int>
#define vp vector<pll>
#define vvp vector<vector<pll>>
#define mll map<int,int>
#define mci map<char,int>


// -------------------- MACROS --------------------
#define pb push_back
#define ppb pop_back
#define mp make_pair
#define ff first
#define ss second
#define endl '\n'

#define vin(a) for (int i = 0; i < (int)(a).size(); i++) cin >> a[i];
#define vout(a) for (int i = 0; i < (int)(a).size(); i++) cout << a[i] << ' '; cout << endl;
#define vpin(a) for (int i = 0; i < (int)(a).size(); i++) cin >> a[i].ff; for (int i = 0; i < (int)(a).size(); i++) cin >> a[i].ss;
#define vpin2(a) for (int i = 0; i < (int)(a).size(); i++) cin >> a[i].ff >> a[i].ss;

#define all(x) (x).begin(), (x).end()
#define rall(x) (x).rbegin(), (x).rend()
#define sz(x) ((int)(x).size())

#define f(a,b,i) for(int i=a;i<b;i++)
#define wf(a,b,i) for(int i=a;i<=b;i++)
#define rf(a,b,i) for(int i=a;i>=b;i--)

#define line cout<<endl;
#define r(x) { cout<<x<<endl; return; }

#define sumV(a) accumulate(all(a),0LL)
#define minV(a) *min_element(all(a))
#define maxV(a) *max_element(all(a))
#define uniq(v) v.erase(unique(all(v)), v.end())

#define sumlr(l,r) (((l)+(r))*((r)-(l)+1)/2)
#define nC2(x) ((x)*((x)-1)/2)

// -------------------- CONSTANTS --------------------
const int INF = 4e18;
const int MOD = 1e9+7;
const int MAXN = 200005;

// -------------------- RANDOM --------------------
mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());

// -------------------- BIT MANIPULATION --------------------
int msb_diff(int a, int b=0){ if(a==b) return 0; return 63-__builtin_clzll(a^b); }
int lsb_diff(int a, int b=0){ return __builtin_ffsll(a^b); }
bool getBit(int x,int k){ return (x>>k)&1; }
int setBit(int x,int k){ return x|(1LL<<k); }
int clearBit(int x,int k){ return x&~(1LL<<k); }
int toggleBit(int x,int k){ return x^(1LL<<k); }
bool isPowerOfTwo(int x){ return x && !(x&(x-1)); }
int noOfSetBit(int x){ return __builtin_popcountll(x); }
int nextPowerOf2(int n){ if(n<=0) return 1; return 1LL << (64 - __builtin_clzll(n)); }
vi getSetBits(int n){ vi v; int i=0; while(n){ if(n&1) v.pb(i); n>>=1; i++; } return v; }
string numToBinary(int n){ if(n==0) return "0"; string s=""; while(n){ s=char((n&1)+'0')+s; n>>=1;} return s; }

// -------------------- BINARY SEARCH --------------------
int lowerBound(const vi &arr, int target) { int l = 0, r = sz(arr); while (l < r) { int mid = l + (r - l) / 2; if (arr[mid] < target) l = mid + 1; else r = mid; } return l; }
int upperBound(const vi &arr, int target) { int l = 0, r = sz(arr); while (l < r) { int mid = l + (r - l) / 2; if (arr[mid] <= target) l = mid + 1; else r = mid; } return l; }

// -------------------- PREFIX / SUFFIX --------------------
vi prefix(const vi &arr){ vi b(sz(arr)+1,0); f(1,sz(arr)+1,i) b[i]=b[i-1]+arr[i-1]; return b; }
vi prefixXor(const vi &arr){ vi b(sz(arr)+1,0); f(1,sz(arr)+1,i) b[i]=b[i-1]^arr[i-1]; return b; }
vi suffix(const vi &arr){ vi b(sz(arr)+1,0); rf(sz(arr)-1,0,i) b[i]=b[i+1]+arr[i]; return b; }

// -------------------- MATH --------------------
int gcd(int a,int b){ return b?gcd(b,a%b):a; }
int lcm(int a,int b){ return a/gcd(a,b)*b; }
long long power(long long base, long long exp, long long mod) {
    long long res = 1;
    base = base % mod;
    while (exp > 0) {
        if (exp % 2 == 1) res = (res * base) % mod;
        base = (base * base) % mod;
        exp /= 2;
    }
    return res;
}
long long modInverse(long long a, long long m) {
    return power(a, m - 2, m); 
}

// -------------------- FACTORIAL + NCR --------------------
int fact[MAXN], invFact[MAXN];
int modexp(int a,int b){ int res=1; while(b){ if(b&1) res=res*a%MOD; a=a*a%MOD; b>>=1;} return res; }
void initFactorial(){ fact[0]=1; for(int i=1;i<MAXN;i++) fact[i]=fact[i-1]*i%MOD; invFact[MAXN-1]=modexp(fact[MAXN-1],MOD-2); for(int i=MAXN-2;i>=0;i--) invFact[i]=invFact[i+1]*(i+1)%MOD; }
int nCr(int n,int r){ if(r<0||r>n) return 0; return fact[n]*invFact[r]%MOD*invFact[n-r]%MOD; }

// -------------------- SIEVE & FACTORS --------------------
vi primes;
void precompute_primes() {
    vector<bool> is_prime(MAXN + 1, true);
    is_prime[0] = is_prime[1] = false;
    for (int i = 2; i * i <= MAXN; i++) {
        if (is_prime[i]) {
            for (int j = i * i; j <= MAXN; j += i) {
                is_prime[j] = false;
            }
        }
    }
    for (int i = 2; i <= MAXN; i++) {
        if (is_prime[i]) primes.pb(i);
    }
}

vector<int> get_prime_factors(int n) {
    vector<int> factors;
    for (int p : primes) {
        if (p * p > n) break;
        if (n % p == 0) {
            factors.pb(p);
            while (n % p == 0) n /= p;
        }
    }
    if (n > 1) factors.pb(n);
    return factors;
}

vector<int> factors(int n){ vector<int> f; for(int i=1;i*i<=n;i++){ if(n%i==0){ f.pb(i); if(i*i!=n) f.pb(n/i);} } return f; }
vector<pair<int,int>> primeFactors(int n){ vector<pair<int,int>> res; for(int i=2;i*i<=n;i++){ int cnt=0; while(n%i==0){ n/=i; cnt++; } if(cnt) res.pb({i,cnt}); } if(n>1) res.pb({n,1}); return res; }

// -------------------- MAPPING --------------------
map<int,int> freqMap(vi &a){ map<int,int> mp; for(int x:a) mp[x]++; return mp; }
vector<int> getDuplicates(vi &a){ map<int,int> mp=freqMap(a); vector<int> d; for(auto &p:mp) if(p.second>1) d.pb(p.first); return d; }

// -------------------- SOLVE --------------------
void solve(){
    int n,m;
    cin>>n>>m;
    const int mod=1e9+7;
    vvi adj(n+1);
    vi indeg(n+1,0);
    f(0,m,i){
        int a,b;
        cin>>a>>b;
        adj[a].pb(b);
        indeg[b]++;
    }
    queue<int> q;
    wf(1,n,i){
        if(indeg[i]==0){
            q.push(i);
        }
    }
    vi dp(n+1,0);
    dp[1]=1;
    while(!q.empty()){
        int temp=q.front();
        q.pop();
        for(auto x:adj[temp]){
            dp[x]=(dp[x]+dp[temp])%mod;
            indeg[x]--;
            if(indeg[x]==0){
                q.push(x);
            }
        }
    }
    cout<<dp[n]<<"\n";
}

// -------------------- MAIN --------------------
int32_t main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    initFactorial();
    precompute_primes();

    int t=1;
    // cin>>t;
    while(t--) solve();
}