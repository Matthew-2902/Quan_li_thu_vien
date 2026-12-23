#ifndef VE_H
#define VE_H

#include <cstddef>
#include <initializer_list>
#include <ostream>
#include <stdexcept>
#include <utility>

struct ve_int {
private:
    int* arr;
    std::size_t sz;
    std::size_t cap;

public:
    // ================= 1. Constructors =================
    ve_int() noexcept : arr(nullptr), sz(0), cap(0) {}

    explicit ve_int(std::size_t n, int value = 0)
        : arr(n > 0 ? new int[n] : nullptr), sz(n), cap(n) {
        for (std::size_t i = 0; i < sz; ++i) {
            arr[i] = value;
        }
    }

    ve_int(std::initializer_list<int> init)
        : arr(init.size() > 0 ? new int[init.size()] : nullptr),
          sz(init.size()),
          cap(init.size()) {
        std::size_t i = 0;
        for (int x : init) {
            arr[i++] = x;
        }
    }

    // ================= 2. LUẬT 3 (Vòng đời + Copy) =================
    // (1) Destructor: giải phóng vùng nhớ khi ra khỏi scope
    ~ve_int() {
        delete[] arr;
    }

    // (2) Copy Constructor (Deep Copy)
    ve_int(const ve_int& other)
        : arr(other.sz > 0 ? new int[other.sz] : nullptr),
          sz(other.sz),
          cap(other.sz) {
        for (std::size_t i = 0; i < sz; ++i) {
            arr[i] = other.arr[i];
        }
    }

    // (3) Copy Assignment (Copy-and-Swap)
    ve_int& operator=(const ve_int& other) {
        if (this != &other) {
            ve_int temp(other);
            swap(temp);
        }
        return *this;
    }

    // ================= 3. LUẬT 5 (Move Semantics) =================
    // (4) Move Constructor
    ve_int(ve_int&& other) noexcept
        : arr(other.arr), sz(other.sz), cap(other.cap) {
        other.arr = nullptr;
        other.sz = 0;
        other.cap = 0;
    }

    // (5) Move Assignment
    ve_int& operator=(ve_int&& other) noexcept {
        if (this != &other) {
            delete[] arr;
            arr = other.arr;
            sz = other.sz;
            cap = other.cap;
            other.arr = nullptr;
            other.sz = 0;
            other.cap = 0;
        }
        return *this;
    }

    // Gán từ danh sách: mangstt = {1, 2, 3};
    ve_int& operator=(std::initializer_list<int> init) {
        ve_int temp(init);
        swap(temp);
        return *this;
    }

    // ================= 4. Truy xuất phần tử =================
    int& operator[](std::size_t index) noexcept { return arr[index]; }
    const int& operator[](std::size_t index) const noexcept { return arr[index]; }

    int& at(std::size_t index) {
        if (index >= sz) throw std::out_of_range("ve_int::at: vuot gioi han");
        return arr[index];
    }

    const int& at(std::size_t index) const {
        if (index >= sz) throw std::out_of_range("ve_int::at: vuot gioi han");
        return arr[index];
    }

    int& front() {
        if (sz == 0) throw std::out_of_range("ve_int::front: vector rong");
        return arr[0];
    }

    const int& front() const {
        if (sz == 0) throw std::out_of_range("ve_int::front: vector rong");
        return arr[0];
    }

    int& back() {
        if (sz == 0) throw std::out_of_range("ve_int::back: vector rong");
        return arr[sz - 1];
    }

    const int& back() const {
        if (sz == 0) throw std::out_of_range("ve_int::back: vector rong");
        return arr[sz - 1];
    }

    int* data() noexcept { return arr; }
    const int* data() const noexcept { return arr; }

    // ================= 5. Iterators (range-for, std::sort...) =================
    int* begin() noexcept { return arr; }
    int* end() noexcept { return arr + sz; }
    const int* begin() const noexcept { return arr; }
    const int* end() const noexcept { return arr + sz; }

    // ================= 6. Dung lượng =================
    std::size_t size() const noexcept { return sz; }
    std::size_t capacity() const noexcept { return cap; }
    bool empty() const noexcept { return sz == 0; }

    void reserve(std::size_t new_cap) {
        if (new_cap <= cap) return;
        int* new_arr = new int[new_cap];
        for (std::size_t i = 0; i < sz; ++i) {
            new_arr[i] = arr[i];
        }
        delete[] arr;
        arr = new_arr;
        cap = new_cap;
    }

    void resize(std::size_t new_size, int value = 0) {
        if (new_size > cap) {
            reserve(new_size);
        }
        for (std::size_t i = sz; i < new_size; ++i) {
            arr[i] = value;
        }
        sz = new_size;
    }

    void shrink_to_fit() {
        if (sz == cap) return;
        if (sz == 0) {
            delete[] arr;
            arr = nullptr;
            cap = 0;
            return;
        }
        int* new_arr = new int[sz];
        for (std::size_t i = 0; i < sz; ++i) {
            new_arr[i] = arr[i];
        }
        delete[] arr;
        arr = new_arr;
        cap = sz;
    }

    // ================= 7. Chỉnh sửa phần tử =================
    void clear() noexcept { sz = 0; }

    void push_back(int value) {
        if (sz == cap) {
            reserve(cap == 0 ? 1 : cap * 2);
        }
        arr[sz++] = value;
    }

    void pop_back() {
        if (sz == 0) throw std::out_of_range("ve_int::pop_back: vector rong");
        --sz;
    }

    void insert(std::size_t pos, int value) {
        if (pos > sz) throw std::out_of_range("ve_int::insert: vi tri khong hop le");
        if (sz == cap) {
            reserve(cap == 0 ? 1 : cap * 2);
        }
        for (std::size_t i = sz; i > pos; --i) {
            arr[i] = arr[i - 1];
        }
        arr[pos] = value;
        ++sz;
    }

    void erase(std::size_t pos) {
        if (pos >= sz) throw std::out_of_range("ve_int::erase: vi tri khong hop le");
        for (std::size_t i = pos; i + 1 < sz; ++i) {
            arr[i] = arr[i + 1];
        }
        --sz;
    }

    void swap(ve_int& other) noexcept {
        std::swap(arr, other.arr);
        std::swap(sz, other.sz);
        std::swap(cap, other.cap);
    }

    friend void swap(ve_int& a, ve_int& b) noexcept {
        a.swap(b);
    }

    // ================= 8. So sánh & In =================
    bool operator==(const ve_int& other) const noexcept {
        if (sz != other.sz) return false;
        for (std::size_t i = 0; i < sz; ++i) {
            if (arr[i] != other.arr[i]) return false;
        }
        return true;
    }

    bool operator!=(const ve_int& other) const noexcept {
        return !(*this == other);
    }

    friend std::ostream& operator<<(std::ostream& os, const ve_int& v) {
        os << "[";
        for (std::size_t i = 0; i < v.sz; ++i) {
            if (i > 0) os << ", ";
            os << v.arr[i];
        }
        os << "]";
        return os;
    }
};

// Để viết được cú pháp ve(int) mangstt; không cần template
#define ve(T) ve_##T

#endif // VE_H