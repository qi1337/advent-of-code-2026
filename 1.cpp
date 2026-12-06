#include <bits/stdc++.h>
using namespace std;

int main() {
  map<int, int> m;
  int x;
  while (cin >> x)
    m[x]++;
  vector<array<int, 2>> v;
  for (auto [x, y] : m)
    v.push_back({y, x});
  sort(v.begin(), v.end());
  int n = v.size();
  cout << v[n - 1][1] * v[n - 2][1] * v[n - 3][1] << endl;
  cout << v[0][1] * v[1][1] * v[2][1] << endl;
}
