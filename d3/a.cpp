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

ll solve1(vector<string>& lines) {
  ll ans = 0;
  for (auto line : lines) {
    ll l = 0, il = 0, r = 0, n = line.size();
    for (ll i = 0; i < n-1; i++) {
      ll dig = line[i] - '0';
      if (dig > l) {
        l = dig;
        il = i;
      }
    }

    for (ll i = il+1; i < n; i++) {
      ll dig = line[i] - '0';
      if (dig > r)
        r = dig;
    }

    ans += l*10 + r;
  }
  return ans;
}

ll solve2(vector<string>& lines) {
  ll ans = 0;
  for (auto line : lines) {
    ll curr = 0, ini = 0, n = line.size();
    for (int j = 12; j > 0; j--) {
      ll l = 0, il = 0;
      for (int i = ini; i <= n-j; i++) {
        ll dig = line[i] - '0';
        if (dig > l) {
          l = dig;
          il = i;
        }
      }
      curr = 10*curr + l;
      ini = il + 1;
    }

    ans += curr;
  }
  return ans;
}

signed main() {
  ios_base::sync_with_stdio(false);
  cin.tie(nullptr);

  string line;
  vector<string> in;

  while (cin >> line)
    in.push_back(line);

  cout << solve1(in) << nl;
  cout << solve2(in) << nl;
}
