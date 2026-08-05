#pragma once

#include <memory> 
#include <initializer_list> 
#include <type_traits> 
#include <utility> 
#include <iterator> 
#include <algorithm> 
#include <functional> 
#include <cassert> 
#include <cstddef>

namespace cppdsa {

    namespace fl_detail {

    struct base_node {
        mutable base_node* _next = nullptr;
    };
    
    template <typename T>
    struct node: base_node {
        T _value{};
        node() = default;
        explicit node(const T& v) : _value(v) {}
        explicit node(T&& v) : _value(std::move(v)) {}
    };

    } // namespace cppdsa::fl_detail

template <typename T, typename Allocator = std::allocator<T>>
class forward_list: private std::allocator_traits<Allocator>::template rebind_alloc<fl_detail::node<T>> {
   
    template <bool isConst> 
    class base_iterator {
        using base_node_t = std::conditional_t<isConst, const fl_detail::base_node, fl_detail::base_node>;
        using node_t = std::conditional_t<isConst, const fl_detail::node<T>, fl_detail::node<T>>;

        explicit base_iterator(base_node_t* ptr) noexcept : _ptr(ptr) {}
        base_node_t* _ptr = nullptr;
        
        friend class forward_list;
        template <bool>
        friend class base_iterator;
    public:
        using iterator_category = std::forward_iterator_tag;
        using value_type        = T;
        using difference_type   = std::ptrdiff_t;
        using reference         = std::conditional_t<isConst, const value_type&, value_type&>;
        using pointer           = std::conditional_t<isConst, const value_type*, value_type*>;
    
        base_iterator() noexcept = default;
    
        template <bool B = isConst, typename = std::enable_if_t<B>>
        base_iterator(const base_iterator<false>& other) noexcept : _ptr(other._ptr) {}
    
        reference operator*() const noexcept {
            assert(_ptr != nullptr);
            return static_cast<node_t*>(_ptr)->_value;
        }
        
        pointer operator->() const noexcept {
            assert(_ptr != nullptr);
            return std::addressof(static_cast<node_t*>(_ptr)->_value);
        }

        base_iterator& operator++() noexcept {
            assert(_ptr != nullptr);
            _ptr = _ptr->_next;
            return *this;
        }

        base_iterator operator++(int) noexcept {
            assert(_ptr != nullptr);
            auto tmp = *this;
            ++(*this);
            return tmp;
        }

        friend bool operator==(const base_iterator& lhs, const base_iterator& rhs) noexcept {
            return lhs._ptr == rhs._ptr;
        }
        friend bool operator!=(const base_iterator& lhs, const base_iterator& rhs) noexcept {
            return lhs._ptr != rhs._ptr;
        }
        
    };

public:
    using value_type      = T;
    using allocator_type  = Allocator;
    using size_type       = std::size_t;
    using difference_type = std::ptrdiff_t;
    using reference       = value_type&;
    using const_reference = const value_type &;
    using pointer         = typename std::allocator_traits<Allocator>::pointer;
    using const_pointer   = typename std::allocator_traits<Allocator>::const_pointer;
    using iterator        = base_iterator<false>;
    using const_iterator  = base_iterator<true>;
private:
    using allocator_traits      = std::allocator_traits<allocator_type>;
    using base_node_t           = fl_detail::base_node;
    using node_t                = fl_detail::node<T>;
    using node_allocator        = typename allocator_traits::template rebind_alloc<node_t>;
    using node_allocator_traits = std::allocator_traits<node_allocator>;

    node_allocator& get_node_alloc() noexcept {
        return static_cast<node_allocator&>(*this);
    }
    const node_allocator& get_node_alloc() const noexcept {
        return static_cast<const node_allocator&>(*this);
    }

public:

    forward_list() = default;
    
    explicit forward_list(const allocator_type &alloc)
    : node_allocator(alloc) {}

    explicit forward_list(size_type count, const allocator_type& alloc = allocator_type())
    : node_allocator(alloc)
    {
        if (count == 0) return;
        auto cur = before_begin();
        try {
            while (count--) cur = emplace_after(cur);
        } catch (...) {
            clear();
            throw;
        }
    }

    forward_list(size_type count, const_reference value, const allocator_type& alloc = allocator_type())
    : node_allocator(alloc)
    {
        insert_after(before_begin(), count, value);
    }
 
    template <typename InputIt, typename = std::enable_if_t<!std::is_integral_v<InputIt>>>
    forward_list(InputIt first, InputIt last, const allocator_type& alloc = allocator_type())
    : node_allocator(alloc)
    {
        insert_after(before_begin(), first, last);
    }

    forward_list(const forward_list& other)
    : node_allocator(node_allocator_traits::select_on_container_copy_construction(other.get_node_alloc())) 
    {
        insert_after(before_begin(), other.begin(), other.end());
    }

    forward_list(forward_list&& other) noexcept( std::is_nothrow_move_constructible_v<node_allocator> )
    : node_allocator(std::move(other.get_node_alloc()))
    {
        _head._next = other._head._next;
        other._head._next = nullptr;
    }

    forward_list(const forward_list& other, const allocator_type& alloc)
    : node_allocator(alloc)
    {
        insert_after(before_begin(), other.begin(), other.end());
    }

    forward_list(forward_list&& other, const allocator_type& alloc)
    : node_allocator(alloc)
    {
        if (get_node_alloc() == other.get_node_alloc()) {
            _head._next = other._head._next;
            other._head._next = nullptr;
        } else {
            forward_list tmp(get_node_alloc());
            auto cur = tmp.before_begin();
            for (auto it = other.begin(); it != other.end(); ++it) {
                cur = tmp.emplace_after(cur, std::move(*it));
            }
            _head._next = tmp._head._next;
            tmp._head._next = nullptr;
            other.clear();
        }
    }

    forward_list(std::initializer_list<value_type> init, const allocator_type& alloc = allocator_type())
    : node_allocator(alloc) 
    {
        insert_after(before_begin(), init.begin(), init.end());
    }

    forward_list& operator=(const forward_list& other) {
        if (this == std::addressof(other)) return *this;

        if constexpr (node_allocator_traits::propagate_on_container_copy_assignment::value) {
            forward_list tmp(other, other.get_node_alloc());
            clear();
            get_node_alloc() = other.get_node_alloc();
            _head._next = tmp._head._next;
            tmp._head._next = nullptr;
        } else {
            forward_list tmp(other, get_node_alloc());
            clear();
            _head._next = tmp._head._next;
            tmp._head._next = nullptr;
        }
        
        return *this;
    }

    forward_list& operator=(forward_list&& other) noexcept (node_allocator_traits::is_always_equal::value)
    {
        if (this == std::addressof(other)) return *this;

        if constexpr (node_allocator_traits::propagate_on_container_move_assignment::value) {
            clear();
            get_node_alloc() = std::move(other.get_node_alloc());
            _head._next = other._head._next;
            other._head._next = nullptr;
        } else {
            if (get_node_alloc() == other.get_node_alloc()) {
                clear();
                _head._next = other._head._next;
                other._head._next = nullptr;
            } else {
                forward_list tmp(get_node_alloc());

                auto cur = tmp.before_begin();
                for (auto it = other.begin(); it != other.end(); ++it) {
                    cur = tmp.emplace_after(cur, std::move(*it));
                }
                clear();
                _head._next = tmp._head._next;
                tmp._head._next = nullptr;
                other.clear();
            }
        }
        return *this;
    }

    forward_list& operator=(std::initializer_list<value_type> ilist) {
        forward_list tmp(ilist, get_node_alloc());
        clear();
        _head._next = tmp._head._next;
        tmp._head._next = nullptr;
        return *this;
    }

    void assign(size_type count, const_reference value) {
        forward_list tmp(count, value, get_node_alloc());
        clear();
        _head._next = tmp._head._next;
        tmp._head._next = nullptr;
    }

    template <typename InputIt, typename = std::enable_if_t<!std::is_integral_v<InputIt>>>
    void assign(InputIt first, InputIt last) {
        forward_list tmp(first, last, get_node_alloc());
        clear();
        _head._next = tmp._head._next;
        tmp._head._next = nullptr;
    }

    void assign(std::initializer_list<value_type> ilist) {
        forward_list tmp(ilist, get_node_alloc());
        clear();
        _head._next = tmp._head._next;
        tmp._head._next = nullptr;   
    }

    reference front() noexcept {
        return *begin();
    }

    const_reference front() const noexcept {
        return *cbegin();
    }

    iterator begin() noexcept {
        return iterator(_head._next);
    }

    const_iterator begin() const noexcept {
        return const_iterator(_head._next);
    }

    const_iterator cbegin() const noexcept {
        return const_iterator(_head._next);
    }

    iterator end() noexcept {
        return iterator(nullptr);
    }

    const_iterator end() const noexcept {
        return const_iterator(nullptr);
    }

    const_iterator cend() const noexcept {
        return const_iterator(nullptr);
    }

    iterator before_begin() noexcept {
        return iterator(&_head);
    }

    const_iterator before_begin() const noexcept {
        return const_iterator(&_head);
    }

    const_iterator cbefore_begin() const noexcept {
        return const_iterator(&_head);
    }

    bool empty() const noexcept {
        return (_head._next == nullptr);
    }

    size_type max_size() const noexcept {
        return node_allocator_traits::max_size(get_node_alloc());
    }

    void clear() noexcept {
        base_node_t* cur = _head._next;
        _head._next = nullptr;

        while (cur != nullptr) {
            base_node_t* next= cur->_next;

            destroy_node(static_cast<node_t*>(cur));

            cur = next;
        }
    }

    iterator insert_after(const_iterator pos, const_reference value) {
        assert(pos._ptr != nullptr);
        return emplace_after(pos, value);
    }

    iterator insert_after(const_iterator pos, T&& value) {
        assert(pos._ptr != nullptr);
        return emplace_after(pos, std::move(value));
    }

    iterator insert_after(const_iterator pos, size_type count, const_reference value) {
        assert(pos._ptr != nullptr);
        
        if (count == 0) return iterator(const_cast<base_node_t*>(pos._ptr));

        forward_list tmp(get_node_alloc());
        const_iterator cur = tmp.before_begin();
        
        while (count--) {
            cur = tmp.emplace_after(cur, value);
        }

        splice_after(pos, tmp);
        return iterator(const_cast<base_node_t*>(cur._ptr));                 
    }

    template <typename InputIt, typename = std::enable_if_t<!std::is_integral_v<InputIt>>>
    iterator insert_after(const_iterator pos, InputIt first, InputIt last) {
        assert(pos._ptr != nullptr);
        
        if (first == last) return iterator(const_cast<base_node_t*>(pos._ptr));

        forward_list tmp(get_node_alloc());
        const_iterator cur = tmp.before_begin();
        
        while (first != last) {
            cur = tmp.emplace_after(cur, *first);
            ++first;
        }

        splice_after(pos, tmp);
        return iterator(const_cast<base_node_t*>(cur._ptr));
    }

    iterator insert_after(const_iterator pos, std::initializer_list<value_type> ilist) {
        return insert_after(pos, ilist.begin(), ilist.end());
    }

    template <typename... Args>
    iterator emplace_after(const_iterator pos, Args&&... args) {
        assert(pos._ptr != nullptr);

        node_t* new_node = emplace_node(std::forward<Args>(args)...);

        new_node->_next = pos._ptr->_next;
        pos._ptr->_next = new_node;

        return iterator(new_node);
    }

    iterator erase_after(const_iterator pos) noexcept {
        assert(pos._ptr != nullptr);
        assert(pos._ptr->_next != nullptr);

        node_t* erase_node = static_cast<node_t*>(pos._ptr->_next);
        pos._ptr->_next = pos._ptr->_next->_next;
        destroy_node(erase_node);
        return iterator(pos._ptr->_next);
    }

    iterator erase_after(const_iterator first, const_iterator last) noexcept {
        assert(first._ptr != nullptr);

        if (first == last) return iterator(const_cast<base_node_t*>(last._ptr));

        base_node_t* cur = first._ptr->_next;
        while (cur != last._ptr) {
            base_node_t* next = cur->_next;
            destroy_node(static_cast<node_t*>(cur));
            cur = next;
        }

        first._ptr->_next = const_cast<base_node_t*>(last._ptr);
        return iterator(const_cast<base_node_t*>(last._ptr));
    }

    void push_front(const_reference value) {
        emplace_after(before_begin(), value);
    }

    void push_front(T&& value) {
        emplace_after(before_begin(), std::move(value));
    }

    template <typename... Args>
    reference emplace_front(Args&&... args) {
        return *emplace_after(before_begin(), std::forward<Args>(args)...);
    }

    void pop_front() noexcept {
        assert(!empty());

        base_node_t* front_node = _head._next;
        _head._next = front_node->_next;
        destroy_node(static_cast<node_t*>(front_node));
    }

    void resize(size_type count) {
        iterator cur = before_begin();
        while (cur._ptr->_next != nullptr && count != 0) { 
            ++cur;
            --count;                   
        }
        
        if (count == 0) {
            erase_after(cur, end());
        } else {
            forward_list tmp(count, get_allocator());
            splice_after(cur, tmp);
        }
    }

    void resize(size_type count, const_reference value) {
        iterator cur = before_begin();
        while (cur._ptr->_next != nullptr && count != 0) { 
            ++cur;
            --count;                   
        }
        
        if (count == 0) {
            erase_after(cur, end());
        } else {
            forward_list tmp(count, value, get_allocator());
            splice_after(cur, tmp);
        }
    }

    void swap(forward_list& other) noexcept(node_allocator_traits::is_always_equal::value) {
        if constexpr (node_allocator_traits::propagate_on_container_swap::value) {
            std::swap(get_node_alloc(), other.get_node_alloc());
        } else {
            assert(get_node_alloc() == other.get_node_alloc());
        }
        std::swap(_head, other._head);
    }

    void merge(forward_list& other) {
        merge(std::move(other), std::less<>());
    }

    void merge(forward_list&& other) {
        merge(std::move(other), std::less<>());
    }

    template <typename Compare>
    void merge(forward_list& other, Compare comp) {
        merge(std::move(other), comp);
    }

    template <typename Compare>
    void merge(forward_list&& other, Compare comp) {
        assert(get_node_alloc() == other.get_node_alloc());

        if (this == std::addressof(other)) return;

        iterator it = before_begin();

        while (it._ptr->_next != nullptr && !other.empty()) {
            if (comp(other.front(), static_cast<node_t*>(it._ptr->_next)->_value)) {
                base_node_t* next = it._ptr->_next;
                it._ptr->_next = other._head._next;
                other._head._next = other._head._next->_next;
                it._ptr->_next->_next = next;
            } else {
                ++it;
            }
        }

        splice_after(it, std::move(other));
    }

    void splice_after(const_iterator pos, forward_list& other) noexcept {
        assert(this->get_node_alloc() == other.get_node_alloc());
        assert(pos._ptr != nullptr);
        splice_after(pos, std::move(other));
    }
 
    void splice_after(const_iterator pos, forward_list&& other) noexcept {
        assert(this->get_node_alloc() == other.get_node_alloc());
        assert(pos._ptr != nullptr);
        if (other.empty()) return;

        base_node_t* next = pos._ptr->_next;

        pos._ptr->_next = other._head._next;

        base_node_t* last = pos._ptr->_next;
        while (last->_next != nullptr) last = last->_next;
        last->_next = next;

        other._head._next = nullptr;
    }

    void splice_after(const_iterator pos, forward_list& other, const_iterator it) noexcept {
        assert(this->get_node_alloc() == other.get_node_alloc());
        assert(pos._ptr != nullptr);
        assert(it._ptr != nullptr);
        splice_after(pos, std::move(other), it);
    }

    void splice_after(const_iterator pos, forward_list&&, const_iterator it) noexcept {
        assert(pos._ptr != nullptr);
        assert(it._ptr != nullptr);
        if (pos == it || pos._ptr == it._ptr->_next) return;

        base_node_t* moving = pos._ptr->_next;

        pos._ptr->_next = it._ptr->_next;
        it._ptr->_next = it._ptr->_next->_next;
        pos._ptr->_next->_next = moving;

    }

    void splice_after(const_iterator pos, forward_list& other, const_iterator first, const_iterator last) noexcept {
        assert(this->get_node_alloc() == other.get_node_alloc());
        assert(pos._ptr != nullptr);
        assert(first._ptr != nullptr);
        splice_after(pos, std::move(other), first, last);
    }

    void splice_after(const_iterator pos, forward_list&&, const_iterator first, const_iterator last) noexcept {
        assert(pos._ptr != nullptr);
        assert(first._ptr != nullptr);

        if (pos == first) return;
        if (first == last || first._ptr->_next == last._ptr) return;

        base_node_t* after_pos = pos._ptr->_next;

        base_node_t* cur = first._ptr->_next;
        pos._ptr->_next = cur;

        while (cur->_next != last._ptr) cur = cur->_next;

        first._ptr->_next = cur->_next;
        cur->_next = after_pos;
    }

    void remove(const_reference value) {
        remove_if([&value](const_reference x) {
            return x == value;
        });
    }

    template <typename UnaryPred>
    void remove_if(UnaryPred p) {
        forward_list to_destroy(get_allocator());
        auto previous = cbefore_begin();

        while (previous._ptr->_next != nullptr) {
            auto* current = static_cast<node_t*>(previous._ptr->_next);

            if (p(current->_value)) {
                to_destroy.splice_after(
                    to_destroy.cbefore_begin(),
                    *this,
                    previous
                );
            } else {
                ++previous;
            }
        }

    }

    void reverse() noexcept {
        if (empty()) return;

        base_node_t* one = _head._next;
        base_node_t* two = one->_next;
        
        if (two == nullptr) return;

        base_node_t* three = two->_next;
        one->_next = nullptr;

        while (three != nullptr) {
            two->_next = one;
            one = two;
            two = three;
            three = three->_next;
        }

        two->_next = one;
        one = two;

        _head._next = one;
    }

    void unique() {
        unique(std::equal_to<>());
    }

    template <typename BinaryPred>
    void unique(BinaryPred p) {
        if (empty()) return;

        base_node_t* cur = _head._next;

        while (cur->_next != nullptr) {
            node_t* cur_node = static_cast<node_t*>(cur);
            node_t* next_node = static_cast<node_t*>(cur->_next);

            if (p(cur_node->_value, next_node->_value)) {
                erase_after(iterator(cur));
            } else {
                cur = cur->_next;
            }

        }
    }

    void sort() {
        sort(std::less<>());
    }

    template <typename Compare>
    void sort(Compare comp) {
        sort_chain(_head._next, comp);
    }

    allocator_type get_allocator() const noexcept {
        return allocator_type(get_node_alloc());
    }

    ~forward_list() {
        clear();
    }

private:    
    base_node_t _head;

    template <typename... Args>
    node_t* emplace_node(Args&&... args) {
        node_t* new_node = node_allocator_traits::allocate(get_node_alloc(), 1);

        try {
            node_allocator_traits::construct(get_node_alloc(), new_node, std::forward<Args>(args)...);
        } catch (...) {
            node_allocator_traits::deallocate(get_node_alloc(), new_node, 1);
            throw;
        }

        return new_node;
    }

    void destroy_node(node_t* node) noexcept {
        node_allocator_traits::destroy(get_node_alloc(), node);
        node_allocator_traits::deallocate(get_node_alloc(), node, 1);
    }

    template <typename Compare>
    static void sort_chain(base_node_t*& head, Compare& comp) {
        if (head == nullptr || head->_next == nullptr) return;

        base_node_t* second = split_chain(head);

        try {
            sort_chain(head, comp);
            sort_chain(second, comp);
            merge_chains(head, second, comp);
        } catch (...) {
            append_chain(head, second);
            throw;
        }
    }

    static base_node_t* split_chain(base_node_t* head) {
        if (head == nullptr || head->_next == nullptr) return nullptr;

        base_node_t* slow = head;
        base_node_t* fast = head->_next;

        while (fast != nullptr && fast->_next != nullptr) {
            slow = slow->_next;
            fast = fast->_next->_next;
        }

        base_node_t* second = slow->_next;
        slow->_next = nullptr;
        return second;
    }

    template <typename Compare>
    static void merge_chains(base_node_t*& a, base_node_t*& b, Compare& comp) {
        base_node_t merged;
        base_node_t* tail = &merged;

        try {
            while (a != nullptr && b != nullptr) {
                node_t* node_a = static_cast<node_t*>(a);
                node_t* node_b = static_cast<node_t*>(b);

                if (comp(node_b->_value, node_a->_value)) {
                    base_node_t* next = b->_next;
                    tail->_next = b;
                    tail = b;
                    b = next;
                } else {
                    base_node_t* next = a->_next;
                    tail->_next = a;
                    tail = a;
                    a = next;
                }
            }
        } catch (...) {
            tail->_next = a;
            append_chain(merged._next, b);
            a = merged._next;
            b = nullptr;
            throw;
        }

        tail->_next = (a != nullptr ? a : b);
        a = merged._next;
        b = nullptr;
    }

    static void append_chain(base_node_t*& first, base_node_t*& second) noexcept {
        if (first == nullptr) {
            first = second;
            second = nullptr;
            return;
        }

        base_node_t* tail = first;
        while (tail->_next != nullptr) tail = tail->_next;
        tail->_next = second;
        second = nullptr;
    }
};

template <typename T, typename Alloc>
bool operator==(const forward_list<T, Alloc>& lhs, const forward_list<T, Alloc>& rhs) {
    return std::equal(lhs.begin(), lhs.end(), rhs.begin(), rhs.end());
}

template <typename T, typename Alloc>
bool operator!=(const forward_list<T, Alloc>& lhs, const forward_list<T, Alloc>& rhs) {
    return !(lhs == rhs);
}

template<typename T, typename Alloc>
bool operator<(const forward_list<T, Alloc>& lhs, const forward_list<T, Alloc>& rhs) {
    return std::lexicographical_compare(lhs.begin(), lhs.end(), rhs.begin(), rhs.end());
}

template <typename T, typename Alloc>
bool operator<=(const forward_list<T, Alloc>& lhs, const forward_list<T, Alloc>& rhs) {
    return !(rhs < lhs);
}

template <typename T, typename Alloc>
bool operator>(const forward_list<T, Alloc>& lhs, const forward_list<T, Alloc>& rhs) {
    return rhs < lhs;
}

template <typename T, typename Alloc>
bool operator>=(const forward_list<T, Alloc>& lhs, const forward_list<T, Alloc>& rhs) {
    return !(lhs < rhs);
}

template <typename T, class Alloc>
void swap(cppdsa::forward_list<T, Alloc>& lhs, cppdsa::forward_list<T, Alloc>& rhs) noexcept(noexcept(lhs.swap(rhs))) {
    lhs.swap(rhs);
}

template <typename InputIt, typename Alloc = std::allocator< typename std::iterator_traits<InputIt>::value_type> >
forward_list(InputIt, InputIt, Alloc = Alloc()) -> forward_list<typename std::iterator_traits<InputIt>::value_type, Alloc>;

} // namespace cppdsa
