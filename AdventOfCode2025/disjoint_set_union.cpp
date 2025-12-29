#ifndef HEADER_DSU
#define HEADER_DSU
#include <unordered_map>
#include <vector>

namespace aoc
{
    template<class T, class Hash = std::hash<T>>
    class disjoint_set_union
    {
    private:
        std::unordered_map<T, T, Hash> parents;
        std::unordered_map<T, int, Hash> ranks;
        std::unordered_map<T, int, Hash> sizes;

        int get_root_rank(const T& root) const
        {
            auto it = ranks.find(root);
            return it != ranks.end() ? it->second : 0;
        }

        int get_root_size(const T& root) const
        {
            auto it = sizes.find(root);
            return it != sizes.end() ? it->second : 0;
        }
    public:
        disjoint_set_union() = default;

        void make_set(const T& value)
        {
            parents[value] = value;
            ranks[value] = 0;
            sizes[value] = 1;
        }

        T union_sets(const T& a, const T& b)
        {
            T a_root = find_set(a);
            T b_root = find_set(b);

            if (a_root != b_root)
            {
                const int a_rank = get_root_rank(a_root);
                const int b_rank = get_root_rank(b_root);

                if (a_rank < b_rank)
                {
                    // Append "a" under new root "b"
                    parents[a_root] = b_root;
                    sizes[b_root] += sizes[a_root];
                    ranks[b_root] += ranks[a_root];

                    // erase old root reference
                    sizes.erase(a_root);
                    ranks.erase(a_root);

                    return b_root;
                }
                else
                {
                    // Append "b" under new root "a"
                    parents[b_root] = a_root;
                    sizes[a_root] += sizes[b_root];
                    ranks[a_root] += ranks[b_root];

                    // erase old root reference

                    sizes.erase(b_root);
                    ranks.erase(b_root);

                    return a_root;
                }
            }

            // roots are equal
            return a_root;
        }

        T find_set(const T& value) const
        {
            T parent = value;
            auto it = parents.find(value);

            while (it != parents.end() && it->second != parent)
            {
                parent = it->second;
                it = parents.find(parent);
            }

            return parent;
        }

        bool is_same_set(const T& a, const T& b) const
        {
            return find_set(a) == find_set(b);
        }

        std::vector<T> get_set_roots() const
        {
            std::vector<T> sets;

            for (const auto& [key, value] : parents)
            {
                if (key == value)
                    sets.push_back(value);
            }

            return sets;
        }

        int get_rank(const T& value) const
        {
            const T root = find_set(value);
            return get_root_rank(root);
        }

        int get_size(const T& value) const
        {
            const T root = find_set(value);
            return get_root_size(root);
        }
    };
}
#endif