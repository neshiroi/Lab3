#include <iostream>
#include <iomanip>
#include <cmath>
#include <cstdlib>
#include <ctime>

using namespace std;

typedef unsigned long long ull;

// ------------------------------------------------------------
// 1. Решето Эратосфена для поиска простых до 500
// ------------------------------------------------------------
void sieve(int primes[], int& cnt) {
    bool is_prime[501];
    for (int i = 0; i <= 500; i++) is_prime[i] = true;
    is_prime[0] = is_prime[1] = false;
    for (int i = 2; i * i <= 500; i++) {
        if (is_prime[i]) {
            for (int j = i * i; j <= 500; j += i)
                is_prime[j] = false;
        }
    }
    cnt = 0;
    for (int i = 2; i <= 500; i++) {
        if (is_prime[i]) {
            primes[cnt++] = i;
        }
    }
}

// ------------------------------------------------------------
// 2. Быстрое возведение в степень по модулю (a^d mod n)
// ------------------------------------------------------------
ull pow_mod(ull a, ull d, ull n) {
    ull res = 1;
    a %= n;
    while (d > 0) {
        if (d & 1) res = (res * a) % n;
        a = (a * a) % n;
        d >>= 1;
    }
    return res;
}

// ------------------------------------------------------------
// 3. Разложение числа n-1 на простые множители
// ------------------------------------------------------------
void factorize(ull n_1, int primes[], int primes_cnt,
               ull qi[], int alpha[], int& cnt) {
    cnt = 0;
    ull temp = n_1;
    for (int i = 0; i < primes_cnt && (ull)primes[i] * primes[i] <= temp; i++) {
        if (temp % primes[i] == 0) {
            qi[cnt] = primes[i];
            alpha[cnt] = 0;
            while (temp % primes[i] == 0) {
                temp /= primes[i];
                alpha[cnt]++;
            }
            cnt++;
        }
    }
    if (temp > 1) {
        qi[cnt] = temp;
        alpha[cnt] = 1;
        cnt++;
    }
}

// ------------------------------------------------------------
// 4. Тест Миллера (теорема Сэлфриджа) 
// ------------------------------------------------------------
bool miller_test(ull n, ull qi[], int factor_cnt, int t) {
    if (n < 2) return false;
    if (n == 2) return true;
    if (n % 2 == 0) return false;

    ull n_1 = n - 1;

    // Генерируем t случайных a, сохраняем в статический массив
    const int MAX_T = 100;   // t не превышает 100
    ull a_list[MAX_T];
    if (t > MAX_T) t = MAX_T; // защита
    for (int j = 0; j < t; ++j) {
        a_list[j] = 2 + rand() % (n - 3);   // [2, n-2]
    }

    // Шаг 2: a^(n-1) ≡ 1 (mod n) для всех a
    for (int j = 0; j < t; ++j) {
        if (pow_mod(a_list[j], n_1, n) != 1)
            return false;
    }

    // Шаг 3: для каждого qi проверяем, что не все a дают 1
    for (int i = 0; i < factor_cnt; ++i) {
        ull exp = n_1 / qi[i];
        bool all_one = true;
        for (int j = 0; j < t; ++j) {
            if (pow_mod(a_list[j], exp, n) != 1) {
                all_one = false;
                break;
            }
        }
        if (all_one) {
            return false;
        }
    }

    return true;   // простое
}

// ------------------------------------------------------------
// 5. Генерация кандидата n = 2*m + 1
// ------------------------------------------------------------
ull generate_candidate(int bits, int primes[], int primes_cnt) {
    ull m = 1;
    int target_bits = bits - 1;
    int max_iter = 10000;   // защита от бесконечного цикла
    int iter = 0;
    while ((int)log2(m) + 1 < target_bits && iter < max_iter) {
        int idx = rand() % primes_cnt;
        int alpha = rand() % 3 + 1;
        for (int i = 0; i < alpha; i++) {
            if (log2(m) + log2(primes[idx]) >= target_bits) break;
            m *= primes[idx];
        }
        iter++;
    }
    return 2 * m + 1;
}

int main() {
    srand(time(0));
    int bits;
    cout << "Enter bit length (bits): ";
    cin >> bits;

    int primes[100];
    int primes_cnt;
    sieve(primes, primes_cnt);

    cout << left;
    cout << setw(5) << "No" << setw(20) << "Prime" << setw(15) << "Test result"
         << setw(20) << "Rejected count" << endl;
    cout << string(60, '-') << endl;

    const int T = 5;
    int count_found = 0;

    while (count_found < 10) {
        int rejected_count = 0;
        ull n;
        ull qi[20];
        int alpha[20];
        int factor_cnt;
        bool is_prime = false;

        do {
            n = generate_candidate(bits, primes, primes_cnt);
            if (n % 2 == 0) continue;

            factorize(n - 1, primes, primes_cnt, qi, alpha, factor_cnt);
            is_prime = miller_test(n, qi, factor_cnt, T);

            if (!is_prime) {
                rejected_count++;
            }
        } while (!is_prime);

        bool extra = miller_test(n, qi, factor_cnt, 2);
        count_found++;

        cout << setw(5) << count_found << setw(20) << n
             << setw(15) << (extra ? "true" : "false")
             << setw(20) << rejected_count << endl;
    }

    return 0;
}