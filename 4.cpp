#include <bits/stdc++.h>
using namespace std;

bool ok(string &s, int x, int y) {
  char c = s[x];
  for (x += y; x < s.size(); x += y) {
    if (s[x] == '?')
      continue;
    if (c == '?') {
      c = s[x];
      continue;
    }
    if (c != s[x])
      return false;
  }
  return true;
}

int main() {
  int ans = 0, ans2 = 1;
  string s, t;
  while (cin >> s) {
    t += s;
    int i = 1;
    for (; i <= s.size(); i++) {
      if ([&]() {
            for (int j = 0; j < i; j++)
              if (!ok(s, j, i))
                return false;
            return true;
          }()) {
        ans += i;
        break;
      }
    }
  }
  cout << ans << endl;
  cout << t.size() << endl;
  for (; ans2 <= t.size(); ans2++)
    if ([&]() {
          for (int j = 0; j < ans2; j++)
            if (!ok(t, j, ans2))
              return false;
          return true;
        }())
      break;
  cout << ans2 << endl;
}
