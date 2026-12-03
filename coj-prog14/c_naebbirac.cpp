#include <bits/stdc++.h> 

using namespace std;

int main() {
	ios::sync_with_stdio(0); cin.tie(0);
  int t, diff; cin >> t;
  string s1, s2;
  while (t--) {
    cin >> s1 >> s2;

    diff = 0;
    for (int i = 0; i < s1.size(); i++) {
      if (s1[i] != s2[i]) diff++;
    }
    cout << diff << "\n";
  }

  return 0;
}
 
