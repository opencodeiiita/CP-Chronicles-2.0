/*
Approach:
let the total length of the bracket sequence be n
since for the sequence to be valid it must contian the number of opening bracket as much as the 
closing brackets, so if n is odd, forming the sequence is not possible
when n is even, let m=n/2 be the number of '(' and m=n/2 be the number of ')'
so the number of ways of selecting m places out of n for m '(' is nCr and the remaining m ')' will 
automatically get placed at the remaining places

let us consider all the invalid sequences
the running sum in them while traversing from left to right must have been at a point -1, 
let us partition the whole sequence at that point , so the right half of the cutted 
sequence must be giving a total of -1, let us flip it
it now gives a total of -1, so now the whole new sequence will give a total of -2
this new sequence will consist of m-1 '(' and m+1 ')', 
so, we only need to subtract this type of sequence from the total count
such type of sequences will be nC(m-1) .

Time complexity: O(N)
Space complexity: O(1)

*/
#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
ll mod= 1e9+7;
ll power(ll b, ll x){
    ll ans=1;
    while(x>0){
        if(x%2==1){ans=(ans*b)%mod;}
        b=(b*b)%mod;
        x=(x>>1);
    }
    return ans;
}
ll factorial(ll f){
    ll result= 1;
    for(int i=2; i<=f; i++){
        result=(result*i)%mod;
    }
    return result;
}
ll ncr(ll n, ll r){
    if(r<0 || r>n){return 0;}
    ll d= factorial(r)*factorial(n-r)%mod;
    return factorial(n) * power(d, mod-2) % mod;
}
int main(){
    ll n; cin>>n;
    if((n&1)==1){cout<<0<<"\n";return 0;}
    ll m= n/2;
    ll ans= (ncr(n,m) - ncr(n, m-1)+ mod)%mod;
    cout<<ans<<"\n";

    return 0;
}