#pragma once

#include <memory_resource>
#include <memory>
#include <utility>
#include <iterator>

template <typename T>
class SList
{
public:
    struct Node
    {
        T value;
        Node *next;
    };

    using allocator_type = std::pmr::polymorphic_allocator<Node>;

    explicit SList(std::pmr::memory_resource *mr = std::pmr::get_default_resource())
        : alloc_(mr), head_(nullptr) {}

    ~SList() { clear(); }

    SList(const SList &) = delete;
    SList &operator=(const SList &) = delete;

    void push_front(const T &v)
    {
        Node *n = alloc_.allocate(1);
        ::new (static_cast<void *>(std::addressof(n->value))) T{v};
        n->next = head_;
        head_ = n;
    }

    void push_front(T &&v)
    {
        Node *n = alloc_.allocate(1);
        ::new (static_cast<void *>(std::addressof(n->value))) T{std::move(v)};
        n->next = head_;
        head_ = n;
    }

    template <typename... Args>
    void emplace_front(Args &&...args)
    {
        Node *n = alloc_.allocate(1);
        ::new (static_cast<void *>(std::addressof(n->value))) T{std::forward<Args>(args)...};
        n->next = head_;
        head_ = n;
    }

    void pop_front()
    {
        if (!head_)
            return;
        Node *n = head_;
        head_ = head_->next;
        n->value.~T();
        alloc_.deallocate(n, 1);
    }

    bool empty() const noexcept { return head_ == nullptr; }

    void clear()
    {
        while (head_)
            pop_front();
    }

    class iterator
    {
    public:
        using iterator_category = std::forward_iterator_tag;
        using value_type = T;
        using difference_type = std::ptrdiff_t;
        using pointer = T *;
        using reference = T &;

        iterator() noexcept : node_(nullptr) {}
        explicit iterator(Node *n) noexcept : node_(n) {}

        reference operator*() const { return node_->value; }
        pointer operator->() const { return std::addressof(node_->value); }

        iterator &operator++()
        {
            node_ = node_->next;
            return *this;
        }
        iterator operator++(int)
        {
            iterator tmp = *this;
            node_ = node_->next;
            return tmp;
        }

        friend bool operator==(const iterator &a, const iterator &b) { return a.node_ == b.node_; }
        friend bool operator!=(const iterator &a, const iterator &b) { return !(a == b); }

    private:
        Node *node_;
    };

    iterator begin() noexcept { return iterator(head_); }
    iterator end() noexcept { return iterator(nullptr); }

private:
    allocator_type alloc_;
    Node *head_;
};
