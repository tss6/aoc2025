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
 *                 :  ?$L,  ,d$ ` `¯j$$7'
 *   best one     ,d._J$$$$S$$$L,-*'$$
 *       yet      ?$$$$$$k:?$$ª°,  °'
 *          `°--  \:`°ºª°^`:jIS7
 *                j$k,i;/_,oSSI'
 *                ?SSS$$$$$?ª`
 *                 `ººªº"`
 */

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    string line; ll p1 = 0, p2 = 0;
    vector<pair<string, vector<ll>>> in;

    ll i = -1, pos = 0;
    getline(cin, line);
    vector<ll> l (line.size(), 0);
    in.push_back({line, l}); i++;

    if ((pos = line.find('S')) != string::npos) {
        getline(cin, line);
        in.push_back({line, l}); i++;
        in[i].xx[pos] = '|';
        in[i].yy[pos] = 1;
    }

    while (getline(cin, line)) {
        in.push_back({line, l}); i++;
        for (ull pos = 0; pos < in[i].xx.size(); pos++) {

            if (in[i].xx[pos] == '.' &&
                in[i-1].xx[pos] == '|') {

                in[i].xx[pos] = '|';
                in[i].yy[pos] = in[i-1].yy[pos];
            }

            if (in[i].xx[pos] == '^' && in[i-1].xx[pos] == '|') {
                p1++;

                in[i].xx[pos+1] = '|';
                in[i].yy[pos+1] += in[i-1].yy[pos];
                in[i].yy[pos+1] += in[i-1].yy[pos+1];

                in[i].xx[pos-1] = '|';
                in[i].yy[pos-1] += in[i-1].yy[pos];
                // in[i].yy[pos-1] += in[i-1].yy[pos-1];
                // dont overcount lol
            }
        }
        getline(cin, line);
    }

    // print the tree :)
    for (auto l : in)
      cout << l.xx << nl;

    for (auto d : in.back().yy)
      p2 += d;

    cout << "Splits: " << p1 << nl;
    cout << "Timelines: "<< p2 << nl;
}
