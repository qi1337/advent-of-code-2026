#include <bits/stdc++.h>
using namespace std;

#define f(x) (x % 12 * 39 ^ 216) % 39 / 6
#define g(x, y) (f(x) - f(y) + 5) % 6 + 1

int main() {
  int ans = 0, ans2 = -7;
  char c, d = 'r', e = 7;
  while (cin >> c)
    ans += g(c, d), d = c, ans2 += 6, c != 'r' && f(c) < e ? e = f(c) : 0;
  cout << ans << endl;
  cout << ans2 + e << endl;
}
