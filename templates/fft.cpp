#include <bits/stdc++.h>
using namespace std;





using int64 = int64_t;
constexpr static int64_t FFTMOD = 998'244'353LL;
int64 fft_modexp(int64_t base, int64_t exp) {
  int64 result = 1;
  while (exp > 0) {
    if (exp & 1)  result = (result * base) % FFTMOD;
    base = (base * base) % FFTMOD;
    exp >>= 1;
  }
  return result;
}
int64 fft_modinv(int64 a) {
  return fft_modexp(a, FFTMOD - 2);
}
// p[0] x^0 + p[1] x^1 + ...
using Poly = vector<int64>;
// this code is ai generated
Poly fft(const Poly& a) {
  size_t n = a.size();
  if (n == 1)  return a;
  Poly even(n / 2), odd(n / 2);
  for (size_t i = 0; i < n / 2; ++i) {
    even[i] = a[2 * i];
    odd[i] = a[2 * i + 1];
  }
  Poly e = fft(even);
  Poly o = fft(odd);
  int64 omega = fft_modexp(3, (FFTMOD - 1) / n);
  int64 w = 1;
  Poly result(n);
  for (size_t k = 0; k < n / 2; ++k) {
    int64 t = w * o[k] % FFTMOD;
    result[k]         = (e[k] + t) % FFTMOD;
    result[k + n / 2] = (e[k] - t + FFTMOD) % FFTMOD;
    w = w * omega % FFTMOD;
  }
  return result;
}
Poly invfft(const Poly& a) {
  size_t n = a.size();
  if (n == 1)  return a;
  Poly even(n / 2), odd(n / 2);
  for (size_t i = 0; i < n / 2; ++i) {
    even[i] = a[2 * i];
    odd[i] = a[2 * i + 1];
  }
  Poly e = invfft(even);
  Poly o = invfft(odd);
  int64 omega = fft_modinv(
      fft_modexp(3, (FFTMOD - 1) / n));
  constexpr int64 INV2 = (FFTMOD + 1) / 2;
  int64 w = 1;
  Poly result(n);
  for (size_t k = 0; k < n / 2; ++k) {
    int64 t = w * o[k] % FFTMOD;
    result[k] =
        ((e[k] + t) % FFTMOD) * INV2 % FFTMOD;
    result[k + n / 2] =
        ((e[k] - t + FFTMOD) % FFTMOD) * INV2 % FFTMOD;
    w = w * omega % FFTMOD;
  }
  return result;
}
// performs resizing up and back down automatically
Poly multiply(const Poly& a, const Poly& b) {
  if (a.empty() || b.empty())  return {};
  const size_t result_size = a.size() + b.size() - 1;
  assert(result_size <= (size_t{1} << 23));
  size_t n = 1;
  while (n < result_size)  n <<= 1;
  Poly x(n, 0), y(n, 0);
  // Normalize coefficients, including negative inputs.
  for (size_t i = 0; i < a.size(); ++i)  x[i] = (a[i] % FFTMOD + FFTMOD) % FFTMOD;
  for (size_t i = 0; i < b.size(); ++i)  y[i] = (b[i] % FFTMOD + FFTMOD) % FFTMOD;
  x = fft(x);
  y = fft(y);
  for (size_t i = 0; i < n; ++i)
    x[i] = x[i] * y[i] % FFTMOD;
  x = invfft(x);
  x.resize(result_size);
  return x;
}
Poly tree_multiply(const vector<Poly>& polys) {
  if (polys.empty())  return Poly{1};
  if (polys.size() == 1)  return polys[0];
  size_t mid = polys.size() / 2;
  Poly left = tree_multiply(vector<Poly>(polys.begin(), polys.begin() + mid));
  Poly right = tree_multiply(vector<Poly>(polys.begin() + mid, polys.end()));
  return multiply(left, right);
}
Poly tree_multiply2(const vector<Poly>& polys, int begin, int end) {
  if (begin >= end)  return Poly{1};
  if (begin + 1 == end)  return polys[begin];
  int mid = (end - begin) / 2;
  Poly left = tree_multiply2(polys, begin, begin+mid);
  Poly right = tree_multiply2(polys, begin+mid, end);
  return multiply(left, right);
}







int main() {
  Poly a = {1, 1};  //x+1
  Poly b = {0, 0, 2};  //x^2
  Poly result1 = multiply(a, b);
  Poly expected1 = {0, 0, 2, 2};
  assert(result1 == expected1);
  Poly c = {1, 0, 2};
  Poly result2 = tree_multiply({a, b, c});
  Poly expected2 = {0, 0, 2, 2, 4, 4};
  assert(result2 == expected2);
  Poly d = {2};
  Poly e = {600000000};
  Poly result3 = multiply(d, e);
  Poly expected3 = {201755647};
  assert(result3 == expected3);
  printf("Tests passed!\n");
  return 0;
}
