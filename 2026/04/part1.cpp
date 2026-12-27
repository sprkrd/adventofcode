#include <bits/stdc++.h>
using namespace std;

optional<string> _match(string pattern, size_t prefix_size)
{
    for (size_t i = prefix_size; i < pattern.size(); i += prefix_size)
    {
        size_t l = min(prefix_size, pattern.size() - i);
        for (size_t j = 0; j < l; ++j)
        {
            if (pattern[j] == '?')
            {
                pattern[j] = pattern[i+j];
            }
            else if (pattern[i+j] == '?')
            {
                pattern[i+j] = pattern[j];
            }
            if (pattern[i+j] != pattern[j])
            {
                //cout << "mismatch found: " << j << " vs " << (i+j) << ", " << prefix_size << ' ' << pattern[j] << ' ' << pattern[i+j] << endl;
                return {};
            }
        }
    }
    return pattern;
}

pair<string, size_t> match(const string& pattern)
{
    for (size_t prefix_size = 1; prefix_size <= pattern.size(); ++prefix_size)
    {
        if (auto filled_pattern = _match(pattern, prefix_size))
        {
            return make_pair(std::move(filled_pattern.value()), prefix_size);
        }
    }
    cout << pattern << endl;
    assert(false);
}

int main()
{
    size_t n_instr = 0;
    string pattern;
    while (cin >> pattern)
    {
        auto[filled_pattern, prefix_size] = match(pattern);
        n_instr += prefix_size;
        //cout << pattern << " " << filled_pattern << " " << prefix_size << endl;
    }
    cout << n_instr << endl;
}
