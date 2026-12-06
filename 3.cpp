#include <bits/stdc++.h>
using namespace std;

#define ok(x1, y1, x2, y2, x3, y3, x4, y4)                                     \
  (v[x1][y1] == '#' && v[x2][y2] == '#' && v[x3][y3] == '#' && v[x4][y4] == '#')

int main() {
  vector<string> v;
  string s;
  while (cin >> s)
    v.push_back(s);
  int n = v.size(), m = v[0].size(), ans = 0, ans2 = 0;
  for (int i = 0; i < n; i++)
    for (int j = 0; j < m; j++)
      for (int k = 1; k < min(n - i, m - j); k++) {
        ans += ok(i, j, i, j + k, i + k, j + k, i + k, j);
        for (int l = 0; l < k; l++)
          ans2 += ok(i, j + l, i + l, j + k, i + k, j + k - l, i + k - l, j);
      }
  cout << ans << endl;
  cout << ans2 << endl;
}
