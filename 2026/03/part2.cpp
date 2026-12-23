#include <bits/stdc++.h>

using Point2i = std::array<int64_t, 2>;

class Map
{
    public:
        Map(std::istream& in) : _width(0), _height(0)
        {
            std::string line;
            while (std::getline(in, line))
            {
                if (_width == 0)
                {
                    _width = line.length();
                }
                else
                {
                    assert(_width == line.length());
                }
                ++_height;
                _data.insert(_data.end(), line.begin(), line.end());
            }
        }

        size_t width() const
        {
            return _width;
        }

        size_t height() const
        {
            return _height;
        }

        char operator()(size_t r, size_t c) const
        {
            return _data[r*_width + c];
        }

        std::set<Point2i> find(char ch) const
        {
            std::set<Point2i> locations;
            for (size_t r = 0; r < _height; ++r)
            {
                for (size_t c = 0; c < _width; ++c)
                {
                    if ((*this)(r, c) == ch)
                    {
                        locations.insert({static_cast<int64_t>(r), 
                                          static_cast<int64_t>(c)});
                    }
                }
            }
            return locations;
        }

    private:
        std::string _data;
        size_t _width, _height;
};

int main()
{
    Map map(std::cin);
    size_t count = 0;
    auto trees = map.find('#');
    for (auto it1 = trees.begin(); it1 != trees.end(); ++it1)
    {
        auto[r1,c1] = *it1;
        for (auto it2 = std::next(it1); it2 != trees.end(); ++it2)
        {
            auto[r2,c2] = *it2;

            auto dr = r2 - r1;
            auto dc = c2 - c1;

            count += c2 > c1 && trees.count({r2+dc,c2-dr}) &&
                trees.count({r2+dc-dr, c2-dr-dc});
        }
    }
    std::cout << count << std::endl;
}
