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

signed main() {
  ios_base::sync_with_stdio(false);
  cin.tie(nullptr);
  ll start, end, num;
  char dash; string line;

  vector<ii> ranges;
  while (getline(cin, line)) {
    if (line == "") break;
    stringstream ss (line);
    ss >> start >> dash >> end;
    ranges.emplace_back(start, end);
  }
  // debug(ranges);

  sort(ranges.begin(), ranges.end());

  ll p1 = 0;
  while (cin >> num) {
    for (auto a : ranges) {
      if (a.xx <= num && num <= a.yy) {
        p1++; break;
      }
    }
  }

  ll p2 = 0, curr = -1;
  for (auto& [s, e] : ranges) {
    if (curr >= s) s = curr+1;
    if (s <= e) p2 += e-s+1;
    curr = max(curr,e);
  }

  cout << p1 << nl;
  cout << p2 << nl;
}
