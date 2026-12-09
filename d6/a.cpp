#include <bits/stdc++.h>
using namespace std;
#ifdef LOCAL
#include "debug.h"
#else
#define debug(...) 42
#endif
#define nl '\n'
#define xx first
#define yy second
#define intg long long
using ll = intg;
using ii = pair<ll, ll>;
using ull = unsigned intg;
constexpr ll M  = 1e9+7;
constexpr ll oo = numeric_limits<ll>::max();

/*                         _.,,,.._
 *                      ,d$$$$$$$SIIi:.
 *                    ,S$$$$$$$$$$SSIiIi:.
 *                   jI$$$$$$$$$$$SSIISSi:.
 *                  ,S$$$$$$$$$$$$SSIIS$Ii:
 *                 jª?$$$$$$$$$$$SSIISS$$Ii
 *                 :  ?$$$$$$$$$SS7IISS$$I:
 *                j_ /$$7`°4$$$S7:iIS$$$$I'
 *                º?"?$$:   `$k :iIIS$$S7'
 *  it works       :  ?$L,  ,d$ ` `¯j$$7'
 *   on my        ,d._J$$$$S$$$L,-*'$$
 *   machine      ?$$$$$$k:?$$ª°,  °'
 *          `°--  \:`°ºª°^`:jIS7
 *                j$k,i;/_,oSSI'
 *                ?SSS$$$$$?ª`
 *                 `ººªº"`
 */

vector<string> in;

ll solve1() {
  ll ans = 0;
  vector<ii> col;

  for (auto line : in) {
    stringstream ss(line);
    ll num, i = 0;

    if (!(ss >> num)) break;
    do {
      if (i >= ll(col.size())) col.push_back({0, 1});
      col[i].xx += num;
      col[i].yy *= num; i++;
    } while (ss >> num);
  }

  ll i = 0;
  for (char a : in.back()) {
    switch (a) {
      case ' ': continue;
      case '*': ans += col[i].yy; break;
      case '+': ans += col[i].xx; break;
    }
    i++;
  }

  return ans;
}


ll solve2() {

  auto build_num = [&](ull col) {
    ll num = 0;
    for (ull i = 0; i < in.size() - 1; i++) {
      if (in[i].size() <= col || in[i][col] == ' ') continue;
      num *= 10; num += in[i][col] - '0';
    }
    return num;
  };

  ll ans = 0;

  for (ull i = 0; i < in.back().size(); i++) {
    char a = in.back()[i];

    if (a == ' ') continue;

    bool op = a == '*'; ll agr = op;
    while (ll num = build_num(i)) {
      if (op) agr *= num;
      else    agr += num;
      i++;
    }
    ans += agr;
  }
  return ans;
}

signed main() {
  ios_base::sync_with_stdio(false);
  cin.tie(nullptr);

  string line;

  while (getline(cin, line))
    in.emplace_back(line);

  cout << solve1() << nl;
  cout << solve2() << nl;
}
