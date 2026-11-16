#include <bits/stdc++.h>

using namespace std;

long long M = (1LL << 61);
string s[4];
vector<__int128> b_pows(100001);
vector<__int128> ph1(100001);
vector<__int128> ph2(100001);
vector<__int128> ph3(100001);
vector<__int128> ph[] = {{}, ph1, ph2, ph3};

__int128 subhash(int i, int L, int R) {
  return ((ph[i][R + 1] - ph[i][L] * b_pows[R - L + 1] % M) % M + M) % M;
}

int main() {
  ios::sync_with_stdio(0);
  cin.tie(0);

  int B = 31;
  b_pows[0] = 1;
  for (int i = 1; i < 100001; i++) {
    b_pows[i] = (b_pows[i - 1] * B) % M;
  }

  cin >> s[1] >> s[2] >> s[3];

  for (int i = 1; i <= 3; i++) {
    ph[i][0] = 0;
    for (int k = 0; k < s[i].size(); k++) {
      ph[i][k + 1] = (ph[i][k] * B + (s[i][k] - 'a' + 1)) % M;
    }
  }

  bool substr[4][4];
  for (int i = 1; i <= 3; i++) {
    for (int j = 1; j <= 3; j++) {
      if (i == j)
        continue;

      substr[i][j] = false;
      __int128 target = ph[i][s[i].size()];
      for (int k = 0; k + s[i].size() < s[j].size(); k++) {
        if (subhash(j, k, k + s[i].size() - 1) == target) {
          substr[i][j] = true;
        }
      }
    }
  }

  int overlap[4][4];
  for (int i = 1; i <= 3; i++) {
    for (int j = 1; j <= 3; j++) {
      if (i == j)
        continue;

      overlap[i][j] = 0;
      for (int k = 1; k <= min(s[i].size(), s[j].size()); k++) {
        if (subhash(i, s[i].size() - k, s[i].size() - 1) == ph[j][k]) {
          overlap[i][j] = k;
        }
      }
    }
  }

  int res = 300000;

  for (int i = 1; i <= 3; i++) {
    for (int j = 1; j <= 3; j++) {
      if (i == j)
        continue;

      if (substr[i][j]) {
        int k = 6 - i - j;
        res = min(res, (int)(s[j].size() + s[k].size() - overlap[j][k]));
        res = min(res, (int)(s[k].size() + s[j].size() - overlap[k][j]));

        if (substr[j][k]) {
          res = min(res, (int)s[k].size());
        }

        if (substr[k][j]) {
          res = min(res, (int)s[j].size());
        }
      }
    }
  }

  int total = (int)(s[1].size() + s[2].size() + s[3].size());

  res = min(res, total - overlap[1][2] - overlap[2][3]); // s1 s2 s3
  res = min(res, total - overlap[1][3] - overlap[3][2]); // s1 s3 s2
  res = min(res, total - overlap[2][1] - overlap[1][3]); // s2 s1 s3
  res = min(res, total - overlap[2][3] - overlap[3][1]); // s2 s3 s1
  res = min(res, total - overlap[3][1] - overlap[1][2]); // s3 s1 s2
  res = min(res, total - overlap[3][2] - overlap[2][1]); // s3 s2 s1

  cout << res << "\n";

  return 0;
}
