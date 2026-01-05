#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const ll MOD = 1e9 + 7;

ll mod_pow(ll a, ll e) {
    ll res = 1;
    while (e > 0) {
        if (e & 1) res = (res * a) % MOD;
        a = (a * a) % MOD;
        e >>= 1;
    }
    return res;
}

ll C(ll n, ll k, const vector<ll>& fact, const vector<ll>& inv_fact) {
    if (k < 0 || k > n) return 0;
    return fact[n] * inv_fact[k] % MOD * inv_fact[n - k] % MOD;
}

void solve(int m) {
    vector<ll> fact(m + 1), inv_fact(m + 1);
    fact[0] = 1;

    for (int i = 1; i <= m; i++)
        fact[i] = fact[i - 1] * i % MOD;

    inv_fact[m] = mod_pow(fact[m], MOD - 2);
    for (int i = m - 1; i >= 0; i--)
        inv_fact[i] = inv_fact[i + 1] * (i + 1) % MOD;

    cout << "\n";

    for (int curr = 1; curr <= m; curr++) {
        int r = curr / 2;
        vector<string> terms;

        for (int p = -r; p <= curr - r; p++) {
            int k = p + r;
            ll coeff = C(curr, k, fact, inv_fact);
            if ((curr - k) % 2) coeff = (MOD - coeff) % MOD;
            if (coeff == 0) continue;

            string term;
            if (coeff == MOD - 1) term += "-";
            else if (coeff != 1) term += to_string(coeff) + "*";

            term += "f(x";
            if (p > 0) term += "+";
            if (p != 0) term += to_string(p) + "y";
            term += ")";

            terms.push_back(term);
        }

        cout << "m = " << curr << ": ";
        for (size_t i = 0; i < terms.size(); i++) {
            if (i == 0) cout << terms[i];
            else if (terms[i][0] == '-') cout << " - " << terms[i].substr(1);
            else cout << " + " << terms[i];
        }
        cout << " = " << fact[curr] << " * f(y) (mod " << MOD << ")\n";
    }
}

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    cout << "============================================\n";
    cout << " Cauchy-Type Functional Equation Generator\n";
    cout << "============================================\n";
    cout << "This program generates identities for\n";
    cout << "functions of the form f(x) = c * x^m.\n\n";

    cout << "Enter a positive integer m: " << flush;

    int m;
    if (!(cin >> m) || m <= 0) {
        cerr << "Error: please enter a positive integer.\n";
        return 1;
    }

    solve(m);
    return 0;
}
