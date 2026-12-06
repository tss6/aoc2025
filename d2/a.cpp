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

vector<pair<ll, ll>> in;

ll solve(bool o) {
  ll tot = 0;
  for (auto& [s, e] : in) {
    for (ll i = s; i <= e; i++) {
      auto str = to_string(i);
      ll n = str.size();
      if (n < 2) continue;
      for (ll k = o ? 1 : n/2; k <= n/2; k++) {
        if (n % k == 0) {
          for (ll j = 0; j < k; j++) {
            for (ll l = j+k; l < n; l+=k) {
              if (str[j] != str[l])
                goto cont;
            }
          }

          tot += i;
          break;
        }
cont:;
      }
    }
  }
  return tot;
}

signed main() {
  ios_base::sync_with_stdio(false);
  cin.tie(nullptr);

  ll s, e; char dash;
  while (cin >> s >> dash >> e) {
    in.emplace_back(s, e);
    if (cin.peek() == ',') cin.ignore();
  }
  cout << solve(0) << nl;
  cout << solve(1) << nl;
}
