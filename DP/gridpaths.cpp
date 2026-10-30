//grid paths 1
//A recorrência é dp[i][j] = dp[i-1][j] + dp[i][j-1]
//dp[0][0] = 0

#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll maxn = 1e3 + 5;
const ll mod = 1e9 + 7;

ll dp[maxn][maxn];
char grid[maxn][maxn];

void solve(ll n){
    dp[0][0] = 1;

    for(ll i=0;i<n;i++){
        for(ll j=0;j<n;j++){

            if(grid[i][j]=='*'){
                dp[i][j] = 0;
            }
            else{
                if(i>0){
                    dp[i][j]+=dp[i-1][j];
                    dp[i][j]%=mod;
                }
                if(j>0){
                    dp[i][j]+=dp[i][j-1];
                    dp[i][j]%=mod;
                }
            }
            
        }
    }
}

int main(){

    ios::sync_with_stdio(false);
    cin.tie(0);

    ll n;
    cin>>n;

    for(ll i=0;i<n;i++){
        for(ll j=0;j<n;j++){
            char c;
            cin>>c;
            grid[i][j] = c;
        }
    }

    if(grid[0][0] == '*' || grid[n-1][n-1]=='*'){
        cout<<0;
        return 0;
    }

    solve(n);

    cout<<dp[n-1][n-1];

    return 0;
}
