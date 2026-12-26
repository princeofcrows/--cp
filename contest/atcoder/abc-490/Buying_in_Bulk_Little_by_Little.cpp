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
int Set(int N, int pos) { return N = N | (1 << pos); }
int reset(int N, int pos) { return N = N & ~(1 << pos); }
bool check(int N, int pos) { return (bool)(N & (1 << pos)); }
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

vi v;
si s;
map<int, int> mp;
vi idx[MX];
int a[MX];

int solve(int cur, int l, int r, int k)
{
    if (cur >= v.size())
    {
        return 0;
    }

    if (l > r)
    {
        return 0;
    }

    int val = v[cur], idf = mp[val], tot = r - l + 1;
    int pre = cur == 0 ? 0 : v[cur - 1];
    int ans = (val - pre) * (tot + k - 1) / k;

    cout << cur << " " << l << " " << r << " " << ans << endl;

    int s = lower_bound(idx[idf].begin(), idx[idf].end(), l) - idx[idf].begin();
    int e = upper_bound(idx[idf].begin(), idx[idf].end(), r) - idx[idf].begin();

    int last = l;
    fr(i, s, e)
    {
        int curt = idx[idf][i];
        ans += solve(cur + 1, last, curt - 1, k);
        last = curt + 1;
    }

    return ans + solve(cur + 1, last, r, k);
}

int32_t main()
{
    // rin();
    // wrout();
    fst;

    int n, k;
    cin >> n >> k;

    fr(i, 0, n)
    {
        cin >> a[i];
        s.insert(a[i]);
    }

    for (auto u : s)
    {
        mp[u] = v.size();
        v.pb(u);
    }

    fr(i, 0, n)
    {
        idx[mp[a[i]]].pb(i);
    }

    cout << solve(0, 0, n - 1, k);
    return 0;
}
