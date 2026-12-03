#include <bits/stdc++.h> 

using namespace std;

int main() {
  long long n;
  while (true) {
    cin >> n;
    if (n == 0) break;

    cout  << n*(n*n+1)/2 << "\n";
  }
  return 0;
}
 
