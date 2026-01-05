```md
# Cauchy-Type Functional Equation Generator

This program generates functional equations that characterize monomials  
\[
f(x) = c\,x^m
\]
for a given positive integer \( m \).

Note that these functional equations assume continuity. 

---

## Mathematical Idea

For a monomial \( f(x) = x^m \), the \( m \)-th finite difference is constant:
\[
\sum_{k=0}^m (-1)^{m-k} \binom{m}{k} f(x + k h) = m! \, h^m
\]

Since \( h^m = f(h) \), this can be rewritten as
\[
\sum_{k=0}^m (-1)^{m-k} \binom{m}{k} f(x + k h) = m! \, f(h).
\]

The program outputs a **symmetrized version** of this identity by shifting the
sum so that the arguments are centered around \( x \):
\[
\sum_{p=-\lfloor m/2 \rfloor}^{m-\lfloor m/2 \rfloor}
(-1)^{m-(p+r)} \binom{m}{p+r} f(x + p y)
= m! \, f(y).
\]


---

## Implementation Notes

- Binomial coefficients are computed modulo \(10^9+7\), this number being arbitrary
- Factorials and inverse factorials are precomputed
- Coefficients are exact modulo arithmetic, avoiding overflow

---

## Usage

Run the program and enter a positive integer `m`.  
The program prints the functional equations for all degrees from `1` to `m`.

Example input:
```

3

```

Example output:
```

m = 1: -f(x) + f(x+y) = 1 * f(y)
m = 2: f(x-y) - 2*f(x) + f(x+y) = 2 * f(y)
m = 3: -f(x-y) + 3*f(x) - 3*f(x+y) + f(x+2y) = 6 * f(y)

```
Note \(m = 1)\ is Cauchy's functional equation.
---


