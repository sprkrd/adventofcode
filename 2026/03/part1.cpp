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

    private:
        std::string _data;
        size_t _width, _height;
};

int main()
{
    Map map(std::cin);
    size_t count = 0;
    for (size_t r = 0; r < map.height(); ++r)
    {
        for (size_t c = 0; c < map.width(); ++c)
        {
            if (map(r,c) != '#')
            {
                continue;
            }
            for (size_t d = 1; r+d < map.height() && c+d < map.width(); ++d)
            {
                count += map(r+d,c+d) == '#' &&
                    map(r+d, c) == '#' &&
                    map(r, c+d) == '#';
            }
        }
    }
    std::cout << count << std::endl;
}
