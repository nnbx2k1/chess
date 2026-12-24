#ifndef CHESS_UTILS_HISTORY_H
#define CHESS_UTILS_HISTORY_H

#include <cstddef>
#include <stdexcept>
#include <utility>
#include <vector>

namespace chess
{
    template <typename T>
    class History
    {
    private:
        std::vector<T> entries_;

    public:
        void push(const T& item)
        {
            entries_.push_back(item);
        }

        T pop()
        {
            if (entries_.empty())
            {
                throw std::out_of_range("History is empty");
            }
            T last = std::move(entries_.back());
            entries_.pop_back();
            return last;
        }

        const T& peek() const
        {
            if (entries_.empty())
            {
                throw std::out_of_range("History is empty");
            }
            return entries_.back();
        }

        bool empty() const
        {
            return entries_.empty();
        }

        std::size_t size() const
        {
            return entries_.size();
        }

        void clear()
        {
            entries_.clear();
        }

        auto begin() const
        {
            return entries_.begin();
        }

        auto end() const
        {
            return entries_.end();
        }
    };
}

#endif
