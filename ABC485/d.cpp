#include <bits/stdc++.h>
using namespace std;
using ll = long long int;
using pint = pair<int,int>;
using pll = pair<long long, long long>;

#define rep(i, n) for (int i = 0; i < (int)(n); i++)
#define rep2(i,n) for (int i = 1; i <= (int)(n); i++)
#define YesNo(bool) if(bool) cout << "Yes" << endl; else cout << "No" << endl
#define YESNO(bool) if(bool) cout << "YES" << endl; else cout << "NO" << endl

const int inf = 2147483647;
const long long l_inf = 9223372036854775807;

int main()
{
    int n;
    string s;
    cin >> n >> s;
    //ABCが1回目出るまで
    bool fa = false;
    bool fb = false;
    bool fc = false;
    bool la = false;
    bool lb = false;
    bool lc = false;
    ll firstABC = -1; //左部分の右端の左めいっぱい
    ll lastABC = -1; //右部分の左端の右めいっぱい
    ll midABC = -1; //真ん中部分の右端
    ll mid_cnt[3] = {};
    rep(i, n)
    {
        if (s[i] == 'A') fa = true;
        if (s[i] == 'B') fb = true;
        if (s[i] == 'C') fc = true;
        if (fa && fb && fc)
        {
            firstABC = i;
            break;
        }
    }
    for (int i = n - 1; i >= 0; i--)
    {
        if (s[i] == 'A') la = true;
        if (s[i] == 'B') lb = true;
        if (s[i] == 'C') lc = true;
        if (la && lb && lc)
        {
            lastABC = i;
            break;
        }
    }
    if (firstABC == -1 || lastABC == -1)
    {
        cout << 0 << endl;
        return 0;
    }
    bool ma = false;
    bool mb = false;
    bool mc = false;
    for (int i = firstABC + 1; i < lastABC; i++)
    {
        if (s[i] == 'A') { ma = true; mid_cnt[0]++;}
        if (s[i] == 'B') { mb = true; mid_cnt[1]++;}
        if (s[i] == 'C') { mc = true; mid_cnt[2]++;}
        if (ma && mb && mc)
        {
            midABC = i;
            break;
        }
    }
    if (midABC == -1)
    {
        cout << 0 << endl;
        return 0;
    }
    ll ans = 0;
    for (int i = firstABC; i < lastABC; i++) //左部分の右端を全探索
    {
        if (i != firstABC)
        {
            mid_cnt[s[i] - 'A']--;
        }
        if (mid_cnt[0] > 0 && mid_cnt[1] > 0 && mid_cnt[2] > 0)
        {
            ans += lastABC - midABC;
        }
        else
        {
            while (!(mid_cnt[0] > 0 && mid_cnt[1] > 0 && mid_cnt[2] > 0))
            {
                midABC++;
                if (midABC == lastABC)
                {
                    break;
                }
                mid_cnt[s[midABC] - 'A']++;
            }
            if (midABC == lastABC) break;
            ans += lastABC - midABC;
        }
    }
    cout << ans << endl;
    return 0;
}
