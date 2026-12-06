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


vector<pair<char, ll>> in;

ll solve1() {
  ll p = 50, tot = 0;
  for (auto& [d, s] : in) {
    if (d == 'L') { p -= s; }
    else          { p += s; }

    p += 100;
    p %= 100;
    if (!p) tot++;
  }
  return tot;
}

ll solve2() {
  ll p = 50, tot = 0;
  for (auto& [d, s] : in) {
    int v = 0;
    if (d == 'L') {
      int temp = (100 - p) % 100 + s;
      v += temp / 100;
      p -= s % 100;
      p = (p + 100) % 100;
    } else {
      p += s;
      v += p / 100;
      p %= 100;
    }
    tot += v;
  }
  return tot;
}

signed main() {
  ios_base::sync_with_stdio(false);
  cin.tie(nullptr);

  char d; ll s;
  while (cin >> d >> s)
    in.emplace_back(d, s);

  cout << solve1() << nl;
  cout << solve2() << nl;
}
