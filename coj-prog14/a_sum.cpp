#include <bits/stdc++.h> 

using namespace std;

int main() {
  int t, n, u; cin >> t;
  bool soluble;
  int dp[1000];
  while(t--) {
    cin >> n;
    dp[0] = 0;
    for (int i = 0; i < n; i++) {
      cin >> u;
      dp[i+1] = dp[i] + u; 
    }

    soluble = false;
    for (int i = 0; i < n; i++) {
      for (int j = 0; j <= i; j++) {
        if (dp[j] - dp[i+1] == 0) {
          soluble = true;
          break;
        }
      }
    }

    if (soluble) {
      cout << "YES\n";
    } else {
      cout << "NO\n";
    }
  }

  return 0;
}
