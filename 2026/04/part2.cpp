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
    string pattern;
    {
        string line;
        while (getline(cin, line))
        {
            pattern.insert(pattern.length(), line);
        }
    }
    auto[_, prefix_size] = match(pattern);
    cout << prefix_size << endl;
}
