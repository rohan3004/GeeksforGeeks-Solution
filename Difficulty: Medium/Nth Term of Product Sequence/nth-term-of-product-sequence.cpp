class Solution {
  private:
    static constexpr long long MOD = 1000000007;

    long long modPow(long long base, long long exp) {
        long long res = 1;
        base %= MOD;
        while (exp > 0) {
            if (exp & 1) res = (res * base) % MOD;
            base = (base * base) % MOD;
            exp >>= 1;
        }
        return res;
    }

  public:
    int findNthTerm(int n, vector<int>& arr) {
        int k = arr.size();
        if (n < k) return arr[n] % MOD;

        int sz = k + 1;
        vector<long long> F(sz), invF(sz), pref(k);

        // Initialize F[0..k-1] and prefix products
        long long prod = 1;
        for (int i = 0; i < k; ++i) {
            F[i] = arr[i] % MOD;
            prod = (prod * F[i]) % MOD;
            pref[i] = prod;
        }
        F[k] = prod;

        if (n == k) return static_cast<int>(F[k]);

        // Compute modular inverses for F[0..k] using a single modPow call
        long long invProd = modPow(prod, MOD - 2);
        invF[k] = invProd;
        for (int i = k - 1; i >= 1; --i) {
            invF[i] = (invProd * pref[i - 1]) % MOD;
            invProd = (invProd * F[i]) % MOD;
        }
        invF[0] = invProd;

        // Compute F[k+1..n] using a circular buffer of size k + 1
        for (int i = k + 1; i <= n; ++i) {
            int idx = i % sz;
            int prev = (i - 1) % sz;

            long long prevF = F[prev], prevInv = invF[prev];
            long long oldF = F[idx], oldInv = invF[idx];

            F[idx] = ((prevF * prevF) % MOD * oldInv) % MOD;
            invF[idx] = ((prevInv * prevInv) % MOD * oldF) % MOD;
        }

        return static_cast<int>(F[n % sz]);
    }
};