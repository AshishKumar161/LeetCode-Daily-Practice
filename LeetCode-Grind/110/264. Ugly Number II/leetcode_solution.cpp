#pragma GCC optimize("O3,unroll-loops")

class Solution {
    // Same as: while (i % 3 == 0) i /= 3; (divides & checks in 1 multiply)
    static inline unsigned int strip3(unsigned int i) {
        while (true) {
            unsigned int q = i * 0xAAAAAAABu;
            if (q > 0x55555555u) return i;
            i = q;
        }
    }

    // Same as: while (i % 5 == 0) i /= 5; (divides & checks in 1 multiply)
    static inline unsigned int strip5(unsigned int i) {
        while (true) {
            unsigned int q = i * 0xCCCCCCCDu;
            if (q > 0x33333333u) return i;
            i = q;
        }
    }

    // Same as: stripping all factors of 2 and checking if i == 1
    static inline bool isPow2(unsigned int i) {
        return (i & (i - 1)) == 0;
    }

public:
    int nthUglyNumber(int n) {
        static vector<int> ans;
        static unsigned int k = 1;

        if (ans.empty()) {
            ans.reserve(1700);
            for (unsigned int c = 1; c < 30; c++) {
                if (isPow2(strip5(strip3(c)))) {
                    ans.push_back(c);
                }
            }
        }

        while (ans.size() < static_cast<size_t>(n)) {
            unsigned int base = 30 * k;

            // Only check offsets mod 30 that can possibly be ugly,
            // and only divide by the factors (2, 3, 5) that can divide them
            if (isPow2(strip5(strip3(k))))      ans.push_back(base);      // +0  (2,3,5)
            if (isPow2(base + 2))               ans.push_back(base + 2);  // +2  (2)
            if (strip3(10 * k + 1) == 1)        ans.push_back(base + 3);  // +3  (3)
            if (isPow2(base + 4))               ans.push_back(base + 4);  // +4  (2)
            if (strip5(6 * k + 1) == 1)         ans.push_back(base + 5);  // +5  (5)
            if (isPow2(strip3(5 * k + 1)))      ans.push_back(base + 6);  // +6  (2,3)
            if (isPow2(base + 8))               ans.push_back(base + 8);  // +8  (2)
            if (strip3(10 * k + 3) == 1)        ans.push_back(base + 9);  // +9  (3)
            if (isPow2(strip5(3 * k + 1)))      ans.push_back(base + 10); // +10 (2,5)
            if (isPow2(strip3(5 * k + 2)))      ans.push_back(base + 12); // +12 (2,3)
            if (strip5(strip3(2 * k + 1)) == 1) ans.push_back(base + 15); // +15 (3,5)
            if (isPow2(base + 16))              ans.push_back(base + 16); // +16 (2)
            if (isPow2(strip3(5 * k + 3)))      ans.push_back(base + 18); // +18 (2,3)
            if (isPow2(strip5(3 * k + 2)))      ans.push_back(base + 20); // +20 (2,5)
            if (strip3(10 * k + 7) == 1)        ans.push_back(base + 21); // +21 (3)
            if (isPow2(strip3(5 * k + 4)))      ans.push_back(base + 24); // +24 (2,3)
            if (strip5(6 * k + 5) == 1)         ans.push_back(base + 25); // +25 (5)
            if (strip3(10 * k + 9) == 1)        ans.push_back(base + 27); // +27 (3)

            k++;
        }

        return ans[n - 1];
    }
};