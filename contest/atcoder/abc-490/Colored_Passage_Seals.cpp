#include <bits/stdc++.h>

using namespace std;

// Data type
#define int long long
#define ll long long
#define pii pair<int, int>
#define piii pair<int, pii>
#define vi vector<int>
#define vll vector<long long>
#define vpi vector<pii>
#define mii map<int, int>
#define msi map<string, int>
#define si set<int>
#define spi set<pii>

// Method or var shorthands
#define fi first
#define se second
#define pb push_back
#define lb lower_bound
#define ub upper_bound
#define all(v) v.begin(), v.end()
#define sort_all(v) sort(all(v));
#define rev_all(v) reverse(all(v));
#define mem(ara, x) memset(ara, x, sizeof ara)

// Input Output
#define sild(x) scanf("%lld", &x)
#define sid(x) scanf("%d", &x)
#define rin() freopen("in.txt", "r", stdin)
#define wrout() freopen("out.txt", "w", stdout)
#define fst                       \
    ios_base::sync_with_stdio(0); \
    cin.tie(0);                   \
    cout.tie(0);

// Loops
#define fr(i, s, e) for (int i = s; i < e; i++)
#define ifr(i, s, e) for (int i = s; i <= e; i++)
#define rfr(i, e, s) for (int i = e - 1; i >= s; i--)

// Functions
ll gcd(ll a, ll b) { return b ? gcd(b, a % b) : a; }
ll lcm(ll a, ll b) { return a / gcd(a, b) * b; }
int Set(int N, int pos) { return N = N | (1LL << pos); }
int reset(int N, int pos) { return N = N & ~(1LL << pos); }
bool check(int N, int pos) { return (bool)(N & (1LL << pos)); }
void yes() { cout << "YES\n"; }
void no() { cout << "NO\n"; }

// Const
const int mod = 1000000007;
// 28722900390631
const int inf = 1e18 + 19;
const int MX = 200015;
const int pi = acos(-1.0);
const int seed = 997;
// 769 919 647 839

int p[10];
vpi g[5005];

int bfs(int n, int msk)
{
    queue<int> q;
    int dis[n + 2];
    mem(dis, -1);

    q.push(1);
    dis[1] = 0;

    while (!q.empty())
    {
        auto u = q.front();
        q.pop();

        for (auto x : g[u])
        {
            int v = x.first;
            int c = x.second;

            if (!check(msk, c))
            {
                continue;
            }

            if (dis[v] == -1)
            {
                dis[v] = dis[u] + 1;
                q.push(v);
            }
        }
    }

    return dis[n];
}

bool can(int msk, int y)
{
    int tot = 0;
    fr(i, 0, 8)
    {
        if (check(msk, i))
            tot += p[i];
    }

    return tot <= y;
}

int32_t main()
{
    // rin();
    // wrout();
    fst;

    int n, m, y;
    cin >> n >> m >> y;

    fr(i, 0, 8) cin >> p[i];

    fr(j, 0, m)
    {
        int u, v, c;
        cin >> u >> v >> c;
        c--;

        g[u].pb({v, c});
        g[v].pb({u, c});
    }

    int ans = inf;
    fr(i, 0, (1LL << 8))
    {
        if (can(i, y))
        {
            int cur = bfs(n, i);

            if (cur != -1)
                ans = min(ans, cur);
        }
    }

    if (ans == inf)
        ans = -1;

    cout << ans << endl;
    return 0;
}
