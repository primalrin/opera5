#pragma once

#include <map>
#include <vector>
#include <mutex>
#include <cstddef>
#include <memory_resource>
#include <utility>

class HeapMapMemoryResource : public std::pmr::memory_resource
{
public:
    HeapMapMemoryResource() = default;
    ~HeapMapMemoryResource() override
    {
        std::lock_guard<std::mutex> lk(mutex_);
        for (auto &p : allocated_)
        {
            free_os(p.first, p.second.size, p.second.alignment);
        }
        for (auto &entry : free_blocks_)
        {
            for (void *ptr : entry.second)
            {
                free_os(ptr, entry.first.first, entry.first.second);
            }
        }
    }

    std::size_t total_allocated_blocks() const
    {
        std::lock_guard<std::mutex> lk(mutex_);
        return allocated_.size();
    }

    std::size_t total_free_blocks() const
    {
        std::lock_guard<std::mutex> lk(mutex_);
        std::size_t s = 0;
        for (auto &e : free_blocks_)
            s += e.second.size();
        return s;
    }

protected:
    void *do_allocate(std::size_t bytes, std::size_t alignment) override
    {
        std::lock_guard<std::mutex> lk(mutex_);
        auto key = std::make_pair(bytes, alignment);
        auto it = free_blocks_.find(key);
        if (it != free_blocks_.end() && !it->second.empty())
        {
            void *ptr = it->second.back();
            it->second.pop_back();
            allocated_.emplace(ptr, BlockInfo{bytes, alignment});
            return ptr;
        }
        void *p = alloc_os(bytes, alignment);
        allocated_.emplace(p, BlockInfo{bytes, alignment});
        return p;
    }

    void do_deallocate(void *p, std::size_t bytes, std::size_t alignment) override
    {
        std::lock_guard<std::mutex> lk(mutex_);
        auto ait = allocated_.find(p);
        if (ait != allocated_.end())
        {
            auto key = std::make_pair(bytes, alignment);
            free_blocks_[key].push_back(p);
            allocated_.erase(ait);
        }
    }

    bool do_is_equal(const std::pmr::memory_resource &other) const noexcept override
    {
        return this == &other;
    }

private:
    struct BlockInfo
    {
        std::size_t size;
        std::size_t alignment;
    };
    std::map<void *, BlockInfo> allocated_;
    std::map<std::pair<std::size_t, std::size_t>, std::vector<void *>> free_blocks_;
    mutable std::mutex mutex_;

    static void *alloc_os(std::size_t size, std::size_t alignment)
    {
        void *p = _aligned_malloc(size, alignment);
        if (!p)
            throw std::bad_alloc();
        return p;
    }

    static void free_os(void *p, std::size_t /*size*/, std::size_t /*alignment*/)
    {
        _aligned_free(p);
    }
};
