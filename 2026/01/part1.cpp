#include <bits/stdc++.h>
using namespace std;

int main()
{
    std::unordered_map<long long, long long> freqs;
    long long x;
    while (cin >> x)
    {
        freqs[x]++;
    }
    std::vector<pair<long long,long long>> inv_freqs;
    inv_freqs.reserve(freqs.size());
    for (auto[x,f] : freqs)
    {
        inv_freqs.emplace_back(f, x);
    }
    sort(inv_freqs.begin(), inv_freqs.end(), greater<pair<long long, long long>>());
    long long ans = inv_freqs[0].second *
              inv_freqs[1].second *
              inv_freqs[2].second;
    cout << ans << endl;
}
