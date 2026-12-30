#include <bits/stdc++.h>
using namespace std;
int main(){
    int n;
    cin >> n;
    vector<int> a(n), b(n), c(n);
    for (int i = 0; i < n; i++) cin >> a[i];
    for (int i = 0; i < n; i++) cin >> b[i];
    if(n == 2){
        cout << "IMPOSSIBLE\n";
        return 0;
    }
    for(int i = 0; i < n; i++) 
        c[i] = i + 1;
    mt19937 rng(random_device{}());
    while(true){
        shuffle(c.begin(), c.end(), rng);
        bool ok = true;
        for(int i = 0; i < n; i++){
            if(c[i] == a[i] || c[i] == b[i]){
                ok = false;
                break;
            }
        }
        if(ok){
            for (int i = 0; i < n; i++) cout << c[i] << " ";
            break;
        }
    }
}
