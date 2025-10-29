#include <memory>
#include <stdexcept>
#include <initializer_list>
#include <iterator>
#include <type_traits>

template<typename T>
class Vector {
public:
    using value_type = T;
    using reference = T&;
    using const_reference = const T&;
    using pointer = T*;
    using const_pointer = const T*;
    using size_type = size_t;
    using difference_type = ptrdiff_t;
    using iterator = T*;
    using const_iterator = const T*;
    using reverse_iterator = std::reverse_iterator<iterator>;
    using const_reverse_iterator = std::reverse_iterator<const_iterator>;

    Vector() noexcept : data_(nullptr), size_(0), capacity_(0) {}

    explicit Vector(size_type count) : data_(nullptr), size_(0), capacity_(0) {
        if (count > 0) {
            Reserve(count);
            size_ = count;
            for (size_type i = 0; i < size_; ++i) {
                new (data_ + i) T();
            }
        }
    }

    Vector(size_type count, const T& value) : data_(nullptr), size_(0), capacity_(0) {
        if (count > 0) {
            Reserve(count);
            size_ = count;
            for (size_type i = 0; i < size_; ++i) {
                new (data_ + i) T(value);
            }
        }
    }

    template<typename InputIt, typename = std::enable_if_t<!std::is_integral<InputIt>::value>>
    Vector(InputIt first, InputIt last) : data_(nullptr), size_(0), capacity_(0) {
        for (InputIt it = first; it != last; ++it) {
            PushBack(*it);
        }
    }

    Vector(const Vector& other) : data_(nullptr), size_(0), capacity_(0) {
        Reserve(other.size_);
        size_ = other.size_;
        for (size_type i = 0; i < size_; ++i) {
            new (data_ + i) T(other.data_[i]);
        }
    }

    Vector(Vector&& other) noexcept : data_(other.data_), size_(other.size_), capacity_(other.capacity_) {
        other.data_ = nullptr;
        other.size_ = 0;
        other.capacity_ = 0;
    }

    Vector(std::initializer_list<T> init) : data_(nullptr), size_(0), capacity_(0) {
        Reserve(init.size());
        for (const T& value : init) {
            PushBack(value);
        }
    }

    ~Vector() {
        Clear();
        if (data_) {
            std::allocator<T>().deallocate(data_, capacity_);
        }
    }

    Vector& operator=(const Vector& other) {
        if (this != &other) {
            Clear();
            Reserve(other.size_);
            size_ = other.size_;
            for (size_type i = 0; i < size_; ++i) {
                new (data_ + i) T(other.data_[i]);
            }
        }
        return *this;
    }

    Vector& operator=(Vector&& other) noexcept {
        if (this != &other) {
            Clear();
            if (data_) {
                std::allocator<T>().deallocate(data_, capacity_);
            }
            data_ = other.data_;
            size_ = other.size_;
            capacity_ = other.capacity_;
            other.data_ = nullptr;
            other.size_ = 0;
            other.capacity_ = 0;
        }
        return *this;
    }

    Vector& operator=(std::initializer_list<T> init) {
        Clear();
        Reserve(init.size());
        for (const T& value : init) {
            PushBack(value);
        }
        return *this;
    }

    void Assign(size_type count, const T& value) {
        Clear();
        Reserve(count);
        size_ = count;
        for (size_type i = 0; i < size_; ++i) {
            new (data_ + i) T(value);
        }
    }

    template<typename InputIt, typename = std::enable_if_t<!std::is_integral<InputIt>::value>>
    void Assign(InputIt first, InputIt last) {
        Clear();
        for (InputIt it = first; it != last; ++it) {
            PushBack(*it);
        }
    }

    void Assign(std::initializer_list<T> init) {
        Clear();
        Reserve(init.size());
        for (const T& value : init) {
            PushBack(value);
        }
    }

    reference At(size_type pos) {
        if (pos >= size_) {
            throw std::out_of_range("Vector::At");
        }
        return data_[pos];
    }

    const_reference At(size_type pos) const {
        if (pos >= size_) {
            throw std::out_of_range("Vector::At");
        }
        return data_[pos];
    }

    reference operator[](size_type pos) { return data_[pos]; }
    const_reference operator[](size_type pos) const { return data_[pos]; }

    reference Front() { return data_[0]; }
    const_reference Front() const { return data_[0]; }

    reference Back() { return data_[size_ - 1]; }
    const_reference Back() const { return data_[size_ - 1]; }

    pointer Data() noexcept { return data_; }
    const_pointer Data() const noexcept { return data_; }

    iterator Begin() noexcept { return data_; }
    const_iterator Begin() const noexcept { return data_; }
    const_iterator CBegin() const noexcept { return data_; }

    iterator End() noexcept { return data_ + size_; }
    const_iterator End() const noexcept { return data_ + size_; }
    const_iterator CEnd() const noexcept { return data_ + size_; }

    reverse_iterator RBegin() noexcept { return reverse_iterator(End()); }
    const_reverse_iterator RBegin() const noexcept { return const_reverse_iterator(End()); }
    const_reverse_iterator CRBegin() const noexcept { return const_reverse_iterator(CEnd()); }

    reverse_iterator REnd() noexcept { return reverse_iterator(Begin()); }
    const_reverse_iterator REnd() const noexcept { return const_reverse_iterator(Begin()); }
    const_reverse_iterator CREnd() const noexcept { return const_reverse_iterator(CBegin()); }

    bool Empty() const noexcept { return size_ == 0; }
    size_type Size() const noexcept { return size_; }
    size_type MaxSize() const noexcept { return std::allocator<T>().max_size(); }

    void Reserve(size_type new_cap) {
        if (new_cap > capacity_) {
            pointer new_data = std::allocator<T>().allocate(new_cap);
            size_type old_size = size_;
            for (size_type i = 0; i < old_size; ++i) {
                new (new_data + i) T(std::move(data_[i]));
                data_[i].~T();
            }
            if (data_) {
                std::allocator<T>().deallocate(data_, capacity_);
            }
            data_ = new_data;
            capacity_ = new_cap;
        }
    }

    size_type Capacity() const noexcept { return capacity_; }

    void ShrinkToFit() {
        if (size_ < capacity_) {
            pointer new_data = nullptr;
            if (size_ > 0) {
                new_data = std::allocator<T>().allocate(size_);
                for (size_type i = 0; i < size_; ++i) {
                    new (new_data + i) T(std::move(data_[i]));
                    data_[i].~T();
                }
            }
            if (data_) {
                std::allocator<T>().deallocate(data_, capacity_);
            }
            data_ = new_data;
            capacity_ = size_;
        }
    }

    void Clear() noexcept {
        for (size_type i = 0; i < size_; ++i) {
            data_[i].~T();
        }
        size_ = 0;
    }

    iterator Insert(const_iterator pos, const T& value) { return Emplace(pos, value); }
    iterator Insert(const_iterator pos, T&& value) { return Emplace(pos, std::move(value)); }

    iterator Insert(const_iterator pos, size_type count, const T& value) {
        size_type offset = pos - Begin();
        if (size_ + count > capacity_) {
            size_type new_capacity = capacity_ == 0 ? 1 : capacity_;
            while (new_capacity < size_ + count) {
                new_capacity *= 2;
            }
            Reserve(new_capacity);
        }
        pos = Begin() + offset;
        for (size_type i = size_; i > offset; --i) {
            new (data_ + i + count - 1) T(std::move(data_[i - 1]));
            data_[i - 1].~T();
        }
        for (size_type i = 0; i < count; ++i) {
            new (data_ + offset + i) T(value);
        }
        size_ += count;
        return Begin() + offset;
    }

    template<typename InputIt, typename = std::enable_if_t<!std::is_integral<InputIt>::value>>
    iterator Insert(const_iterator pos, InputIt first, InputIt last) {
        size_type offset = pos - Begin();
        size_type count = 0;
        for (InputIt it = first; it != last; ++it) {
            ++count;
        }
        if (count == 0) {
            return Begin() + offset;
        }
        if (size_ + count > capacity_) {
            size_type new_capacity = capacity_ == 0 ? 1 : capacity_;
            while (new_capacity < size_ + count) {
                new_capacity *= 2;
            }
            Reserve(new_capacity);
        }
        pos = Begin() + offset;
        for (size_type i = size_; i > offset; --i) {
            new (data_ + i + count - 1) T(std::move(data_[i - 1]));
            data_[i - 1].~T();
        }
        size_type insert_pos = offset;
        for (InputIt it = first; it != last; ++it, ++insert_pos) {
            new (data_ + insert_pos) T(*it);
        }
        size_ += count;
        return Begin() + offset;
    }

    iterator Insert(const_iterator pos, std::initializer_list<T> init) { return Insert(pos, init.begin(), init.end()); }

    template<typename... Args>
    iterator Emplace(const_iterator pos, Args&&... args) {
        size_type offset = pos - Begin();
        if (size_ >= capacity_) {
            size_type new_capacity = capacity_ == 0 ? 1 : capacity_ * 2;
            Reserve(new_capacity);
        }
        pos = Begin() + offset;
        if (offset < size_) {
            new (data_ + size_) T(std::move(data_[size_ - 1]));
            for (size_type i = size_ - 1; i > offset; --i) {
                data_[i] = std::move(data_[i - 1]);
            }
            data_[offset].~T();
        }
        new (data_ + offset) T(std::forward<Args>(args)...);
        ++size_;
        return Begin() + offset;
    }

    iterator Erase(const_iterator pos) { return Erase(pos, pos + 1); }

    iterator Erase(const_iterator first, const_iterator last) {
        if (first >= last) {
            return const_cast<iterator>(last);
        }
        size_type first_offset = first - Begin();
        size_type last_offset = last - Begin();
        size_type count = last_offset - first_offset;
        for (size_type i = first_offset; i < last_offset; ++i) {
            data_[i].~T();
        }
        for (size_type i = last_offset; i < size_; ++i) {
            new (data_ + i - count) T(std::move(data_[i]));
            data_[i].~T();
        }
        size_ -= count;
        return Begin() + first_offset;
    }

    void PushBack(const T& value) {
        if (size_ >= capacity_) {
            size_type new_capacity = capacity_ == 0 ? 1 : capacity_ * 2;
            Reserve(new_capacity);
        }
        new (data_ + size_) T(value);
        ++size_;
    }

    void PushBack(T&& value) {
        if (size_ >= capacity_) {
            size_type new_capacity = capacity_ == 0 ? 1 : capacity_ * 2;
            Reserve(new_capacity);
        }
        new (data_ + size_) T(std::move(value));
        ++size_;
    }

    template<typename... Args>
    reference EmplaceBack(Args&&... args) {
        if (size_ >= capacity_) {
            size_type new_capacity = capacity_ == 0 ? 1 : capacity_ * 2;
            Reserve(new_capacity);
        }
        new (data_ + size_) T(std::forward<Args>(args)...);
        ++size_;
        return data_[size_ - 1];
    }

    void PopBack() {
        if (size_ > 0) {
            data_[size_ - 1].~T();
            --size_;
        }
    }

    void Resize(size_type count) {
        if (count > size_) {
            Reserve(count);
            for (size_type i = size_; i < count; ++i) {
                new (data_ + i) T();
            }
        } else if (count < size_) {
            for (size_type i = count; i < size_; ++i) {
                data_[i].~T();
            }
        }
        size_ = count;
    }

    void Resize(size_type count, const value_type& value) {
        if (count > size_) {
            Reserve(count);
            for (size_type i = size_; i < count; ++i) {
                new (data_ + i) T(value);
            }
        } else if (count < size_) {
            for (size_type i = count; i < size_; ++i) {
                data_[i].~T();
            }
        }
        size_ = count;
    }

    void Swap(Vector& other) noexcept {
        std::swap(data_, other.data_);
        std::swap(size_, other.size_);
        std::swap(capacity_, other.capacity_);
    }

private:
    pointer data_;
    size_type size_;
    size_type capacity_;
};

template<typename T>
inline bool operator==(const Vector<T>& lhs, const Vector<T>& rhs) {
    if (lhs.Size() != rhs.Size()) {
        return false;
    }
    for (size_t i = 0; i < lhs.Size(); ++i) {
        if (lhs[i] != rhs[i]) {
            return false;
        }
    }
    return true;
}

template<typename T>
inline bool operator!=(const Vector<T>& lhs, const Vector<T>& rhs) { return !(lhs == rhs); }

template<typename T>
inline bool operator<(const Vector<T>& lhs, const Vector<T>& rhs) {
    size_t min_size = lhs.Size() < rhs.Size() ? lhs.Size() : rhs.Size();
    for (size_t i = 0; i < min_size; ++i) {
        if (lhs[i] < rhs[i]) {
            return true;
        }
        if (rhs[i] < lhs[i]) {
            return false;
        }
    }
    return lhs.Size() < rhs.Size();
}

template<typename T>
inline bool operator<=(const Vector<T>& lhs, const Vector<T>& rhs) { return !(rhs < lhs); }

template<typename T>
inline bool operator>(const Vector<T>& lhs, const Vector<T>& rhs) { return rhs < lhs; }

template<typename T>
inline bool operator>=(const Vector<T>& lhs, const Vector<T>& rhs) { return !(lhs < rhs); }

template<typename T>
inline void Swap(Vector<T>& lhs, Vector<T>& rhs) noexcept { lhs.Swap(rhs); }
