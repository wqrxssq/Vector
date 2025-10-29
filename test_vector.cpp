#include "vector.hpp"
#include <cassert>
#include <stdexcept>
#include <string>

using std::string;

template<typename T>
static void assert_eq(const T& a, const T& b) {
    assert(a == b);
}

int main() {
    { // just works
        Vector<int> v;
        assert(v.Empty());
        assert_eq(v.Size(), static_cast<size_t>(0));
        v.PushBack(1);
        v.PushBack(2);
        v.PushBack(3);
        assert_eq(v.Size(), static_cast<size_t>(3));
        assert_eq(v[0], 1);
        assert_eq(v[1], 2);
        assert_eq(v[2], 3);
        assert_eq(v.Front(), 1);
        assert_eq(v.Back(), 3);
        v.PopBack();
        assert_eq(v.Size(), static_cast<size_t>(2));
        assert_eq(v.Back(), 2);
    }

    { // check ctor
        Vector<int> v(5);
        assert_eq(v.Size(), static_cast<size_t>(5));
        for (size_t i = 0; i < v.Size(); ++i) {
            v[i] = static_cast<int>(i);
        }
        for (size_t i = 0; i < v.Size(); ++i) {
            assert_eq(v[i], static_cast<int>(i));
        }
    }

    { // check another ctor
        Vector<int> v(3, 7);
        assert_eq(v.Size(), static_cast<size_t>(3));
        for (size_t i = 0; i < v.Size(); ++i) {
            assert_eq(v[i], 7);
        }
    }

    { // check ctor by it
        int a[] = {1, 2, 3, 4};
        Vector<int> v(a, a + 4);
        assert_eq(v.Size(), static_cast<size_t>(4));
        int expected = 1;
        for (auto it = v.Begin(); it != v.End(); ++it) {
            assert_eq(*it, expected);
            ++expected;
        }
        expected = 4;
        for (auto it = v.RBegin(); it != v.REnd(); ++it) {
            assert_eq(*it, expected);
            --expected;
        }
    }

    { // check insert and erase 
        Vector<int> v{1, 2, 3};
        v.Insert(v.Begin() + 1, 10);
        assert_eq(v.Size(), static_cast<size_t>(4));
        assert_eq(v[0], 1);
        assert_eq(v[1], 10);
        assert_eq(v[2], 2);
        assert_eq(v[3], 3);
        v.Insert(v.Begin() + 2, 2, 5);
        assert_eq(v[2], 5);
        assert_eq(v[3], 5);
        Vector<int> u;
        u.Insert(u.Begin(), v.Begin(), v.End());
        assert_eq(u.Size(), v.Size());
        for (size_t i = 0; i < v.Size(); ++i) {
            assert_eq(u[i], v[i]);
        }
        u.Erase(u.Begin() + 1, u.Begin() + 3);
        assert_eq(u.Size(), v.Size() - 2);
    }

    { // check emplace
        struct Obj {
            std::string s;
            int x;
            Obj(const std::string& ss, int xx) : s(ss), x(xx) {}
            bool operator==(const Obj& o) const { return s == o.s && x == o.x; }
        };
        Vector<Obj> v;
        v.EmplaceBack("a", 1);
        v.EmplaceBack("b", 2);
        v.Emplace(v.Begin() + 1, "c", 3);
        assert_eq(v.Size(), static_cast<size_t>(3));
        assert(v[0] == Obj("a", 1));
        assert(v[1] == Obj("c", 3));
        assert(v[2] == Obj("b", 2));
    }

    { // ctor with init_list, move-semantics
        Vector<int> v{1, 2, 3};
        Vector<int> c = v;
        assert_eq(c.Size(), v.Size());
        for (size_t i = 0; i < v.Size(); ++i) {
            assert_eq(c[i], v[i]);
        }
        Vector<int> m = std::move(v);
        assert_eq(m.Size(), static_cast<size_t>(3));
        assert(v.Empty());
    }

    { // check <=>
        Vector<int> a{1, 2, 3};
        Vector<int> b{1, 2, 3};
        Vector<int> d{1, 2, 4};
        assert(a == b);
        assert(a != d);
        assert(a < d);
        assert(a >= a);
        assert(a <= b);
    }

    { // check reserve, resize, shrink to fit
        Vector<int> v;
        v.Reserve(100);
        assert(v.Capacity() >= 100);
        v.Resize(10);
        assert_eq(v.Size(), static_cast<size_t>(10));
        v.Resize(5);
        assert_eq(v.Size(), static_cast<size_t>(5));
        v.ShrinkToFit();
        assert(v.Capacity() == v.Size());
        v.Resize(10, 2);
        assert(v.Size() == 10);
        for (int i = 5; i < 10; i++) {
            assert_eq(v[i], static_cast<int>(2));
        }
    }

    { // check assign
        Vector<int> v{1, 2, 3};
        v.Assign(4, 9);
        assert_eq(v.Size(), static_cast<size_t>(4));
        for (size_t i = 0; i < v.Size(); ++i) {
            assert_eq(v[i], 9);
        }
        int a[] = {7, 8};
        v.Assign(a, a + 2);
        assert_eq(v.Size(), static_cast<size_t>(2));
        assert_eq(v[0], 7);
        assert_eq(v[1], 8);
        v.Assign({5, 6, 7});
        assert_eq(v.Size(), static_cast<size_t>(3));
        assert_eq(v[0], 5);
        assert_eq(v[1], 6);
        assert_eq(v[2], 7);
    }

    { // at works
        Vector<int> v(3, 1);
        bool thrown = false;
        try {
            (void)v.At(3);
        } catch (const std::out_of_range&) {
            thrown = true;
        }
        assert(thrown);
    }

    { // correct work with args..
        Vector<string> v;
        v.EmplaceBack("x");
        v.EmplaceBack(2, 'y');
        assert_eq(v.Size(), static_cast<size_t>(2));
        assert_eq(v[0], string("x"));
        assert_eq(v[1], string("yy"));
        auto p = v.Data();
        assert(p != nullptr);
    }

    return 0;
}


