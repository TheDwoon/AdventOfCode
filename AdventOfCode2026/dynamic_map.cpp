#ifndef DYNAMIC_MAP
#define DYNAMIC_MAP

#include <map>
#include <array>
#include "vec2.cpp"

namespace aoc
{
    template<typename T, int pageSize = 16>
    class dynamic_map {
    private:
        typedef std::array<T, pageSize * pageSize> page;

        const int width {0};
        const int height {0};
        std::map<vec2i, page> pages;

        [[nodiscard]]
        static vec2i getBlock(const vec2i& pos) {
            return pos / pageSize;
        }

        static int getIndex(const vec2i& block, const vec2i& pos) {
            const vec2i local = pos - block * pageSize;
            return local.y * pageSize + local.x;
        }
    public:
        [[nodiscard]]
        bool contains(const vec2i& pos) const {
            const vec2i block = getBlock(pos);
            return pages.contains(block);
        }

        [[nodiscard]]
        bool contains(const int x, const int y) const {
            return contains({x, y});
        }

        [[nodiscard]]
        T& at(const vec2i& pos) {
            const vec2i block = getBlock(pos);
            const page &p = pages[block];
            const int index = getIndex(block, pos);

            return p.at(index);
        }

        [[nodiscard]]
        T& at(const int x, const int y) {
            return at({x, y});
        }

        T operator()(const vec2i& pos) const {
            const vec2i block = getBlock(pos);
            const auto it = pages.find(block);
            if (it != pages.end()) {
                const int index = getIndex(block, pos);
                return it->second[index];
            }

            return T {};
        }

        T operator()(const int x, const int y) const {
            return {x, y};
        }
    };
}

#endif