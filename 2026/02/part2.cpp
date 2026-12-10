#include <bits/stdc++.h>
using namespace std;

vector<int64_t> BuildColorMap()
{
    vector<int64_t> colormap(128);
    colormap['r'] = 0;
    colormap['o'] = 1;
    colormap['y'] = 2;
    colormap['g'] = 3;
    colormap['b'] = 4;
    colormap['v'] = 5;
    return colormap;
}

int64_t ColorToIndex(char c)
{
    static auto colormap = BuildColorMap();
    return colormap[static_cast<size_t>(c)];
}

int64_t DistanceToNextColor(char c, char n)
{
    static constexpr int64_t MAX_DIST = 6;
    int64_t ic = ColorToIndex(c);
    int64_t in = ColorToIndex(n);
    int64_t d = (in - ic + MAX_DIST) % MAX_DIST;
    if (d == 0)
    {
        d = MAX_DIST;
    }
    return d;
}


int main()
{
    std::vector<int64_t> colorCount(128);
    string program;
    cin >> program;

    for (char c : program)
    {
        colorCount[c]++;
    }

    string colors = "rvbgyo";
    char c = 'r';
    int64_t ans = 0;
    for (char n : colors)
    {
        if (colorCount[n] > 0)
        {
            ans += DistanceToNextColor(c, n) + (colorCount[n]-1)*DistanceToNextColor(n, n);
            c = n;
        }
    }
    cout << ans << endl;
}
