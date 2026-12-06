#include <bits/stdc++.h>
#include <cassert>
using namespace std;

struct Button {
  virtual string apply(const string &s) = 0;
  virtual string str() = 0;
};

struct Scarbo : Button {
  string apply(const string &s) override { return s; }
  string str() override { return "[scarbo]"; }
};

struct Append : Button {
  int a;
  Append(int a) : a{a} {}
  string apply(const string &s) override {
    if (s[0] == '0')
      return to_string(a);
    return s + to_string(a);
  }
  string str() override { return "[" + to_string(a) + "]"; }
};

struct Multiply : Button {
  int a;
  Multiply(int a) : a{a} {}
  string apply(const string &s) override { return to_string(stoi(s) * a); }
  string str() override { return "[*" + to_string(a) + "]"; }
};

struct Divide : Button {
  int a;
  Divide(int a) : a{a} {}
  string apply(const string &s) override { return to_string(stoi(s) / a); }
  string str() override { return "[/" + to_string(a) + "]"; }
};

struct Replace : Button {
  int a, b;
  Replace(int a, int b) : a{a}, b{b} {}
  string apply(const string &s) override {
    assert(a < 10 && b < 10);
    string t{s};
    replace(t.begin(), t.end(), a + '0', b + '0');
    return t;
  }
  string str() override {
    return "[" + to_string(a) + "->" + to_string(b) + "]";
  }
};

struct Oct : Button {
  string apply(const string &s) override {
    ostringstream oss;
    oss << oct << stoi(s);
    return oss.str();
  }
  string str() override { return "[oct]"; }
};

struct Bksp : Button {
  string apply(const string &s) override {
    if (s.size() == 1)
      return s;
    return s.substr(0, s.size() - 1);
  }
  string str() override { return "[bksp]"; }
};

Button *read_item(istream &in) {
  string s;
  if (!(in >> s))
    return nullptr;
  istringstream ss{s};
  int a, b;
  char c;
  ss >> c;
  if (ss.peek() >= '0' && ss.peek() <= '9') {
    ss >> a;
    if (ss >> c; c == '-') {
      ss >> c;
      ss >> b;
      return new Replace{a, b};
    }
    return new Append{a};
  } else if (ss.peek() == '*') {
    ss >> c;
    ss >> a;
    return new Multiply{a};
  } else if (ss.peek() == '/') {
    ss >> c;
    ss >> a;
    return new Divide{a};
  } else if (ss.peek() == 'o') {
    return new Oct{};
  } else {
    return new Bksp{};
  }
}

vector<Button *> v;
int n;
char reachable[10005];

void dfs(int x) {
  if (x > 10000 || reachable[x])
    return;
  reachable[x] = true;
  for (auto b : v)
    dfs(stoi(b->apply(to_string(x))));
}

int main() {
  v = {new Scarbo{}};
  while (Button *b = read_item(cin))
    v.push_back(b);
  n = v.size();
  cout << n << endl;
  set<int> s;
  map<int, array<int, 3>> m;
  for (int i = 0; i < n; i++) {
    string t = v[i]->apply("0");
    for (int j = 0; j < n; j++) {
      string u = v[j]->apply(t);
      for (int k = 0; k < n; k++) {
        string w = v[k]->apply(u);
        s.insert(stoi(w));
        m[stoi(w)] = {i, j, k};
      }
    }
  }
  cout << s.size() << endl;
  long long ans = 0;
  for (int x : s) {
    ans += x;
    auto [i, j, k] = m[x];
    cout << x << ": " << v[i]->str() << v[j]->str() << v[k]->str() << endl;
  }
  cout << ans << endl;
  dfs(0);
  long long ans2 = 0;
  for (int i = 0; i < 10000; i++)
    ans2 += reachable[i] * i;
  cout << ans2 << endl;
}
