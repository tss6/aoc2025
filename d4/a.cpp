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

ll dx[] = { 0,  0, 1,  1, 1, -1, -1, -1 };
ll dy[] = { 1, -1, 1, -1, 0,  0, -1,  1 };

  vector<vector<ll>> m;

ll solve1() {
  ll tot = 0;
  ll n = m.size();
  for (ll i = 1; i < n-1; i++) {
    for (ll j = 1; j < n-1; j++) {
      if (m[i][j] != 1) continue;

      ll sum = 0;
      for (ll k = 0; k < 8; k++) {
        ll ni = i + dx[k], nj = j + dy[k];
        sum += m[ni][nj];
      }

      tot += (sum < 4);
    }
  }
  return tot;
}

ll solve2() {
  ll tot = 0;
  ll n = m.size();
  bool changed;

  do {
    changed = false;
    for (ll i = 1; i < n-1; i++) {
      for (ll j = 1; j < n-1; j++) {
        if (m[i][j] != 1) continue;

        ll sum = 0;
        for (ll k = 0; k < 8; k++) {
          ll ni = i + dx[k], nj = j + dy[k];
          sum += m[ni][nj];
        }

        if (sum < 4) {
          tot++;
          m[i][j] = 0;
          changed = true;
        }
      }
    }
  } while (changed);

  return tot;
}

signed main() {
  ios_base::sync_with_stdio(false);
  cin.tie(nullptr);

  string line;
  vector<ll> l1, l2;

  m.push_back(l1);

  while (cin >> line) {
    vector<ll> l;
    l.push_back(0);
    for (auto c : line) {
      switch (c) {
        case '.': l.push_back(0); break;
        case '@': l.push_back(1); break;
      }
    }
    l.push_back(0);
    m.push_back(l);
  }
  m.push_back(l2);

  for (ull i = 0; i < m[1].size(); i++) {
    m.front().push_back(0);
    m.back().push_back(0);
  }

  cout << solve1() << nl;
  cout << solve2() << nl;
}
