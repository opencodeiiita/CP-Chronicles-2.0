/*
Time complexity per test case: O(n^2)

knowing properties of bitwise xor: if we have a non negative integer a, 
then a^a=0 and 0^a=a
so lets suppose we have the array a1,a2,a3
picking up a3 , the array will become a1^a3 a2^a3
again picking up a2^a3 , the first element will become a1^a3^a2^a3 = a1^a3^a3^a2
since a3^a3=0, so the first element will become a1^a2

so no matter the sequence in which we are picking up the elements , 
the second previous operation didn't affect the result of current operation

so we need to pick only 2 elements from the array whose xor is maximised.
since n is small, we simple brute force over the entire array and find maximised xor of a pair

*/
#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){
    int t; cin >> t;
    while(t--){
        int n; cin >> n;
        vector<ll> a(n);for(int i=0; i<n; i++){cin>>a[i];}
        ll max_xor2=a[0]^a[1];
        for(int i=0; i<n; i++){
            for(int j=i+1; j<n; j++){
                max_xor2=max(max_xor2, a[i]^a[j]);
            }
        }
        cout<<max_xor2<<"\n";
    }
    return 0;
}