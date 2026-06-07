#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>

using namespace std;

int main() {
    int n, m;
    cout << "Enter n and m: ";
    cin >> n >> m;

    if (n < 5 || n > 50000 || m < 2 || m > 100) {
        cerr << "Invalid input constraints.\n";
        return 1;
    }

    vector<long long> a(n);
    cout << "Enter " << n << " integers: ";
    for (int i = 0; i < n; ++i) cin >> a[i];

    vector<long long> pref(n + 1, 0);
    for (int i = 0; i < n; ++i) pref[i + 1] = pref[i] + a[i];

    // dp[i][prev] – максимальная разность (свой счёт - счёт соперника)
    // i – количество оставшихся чисел от начала
    // prev – сколько чисел текущий игрок стёр в свой предыдущий ход (0 для первого хода)
    // Плоский массив размером (n+1)*(m+1)
    vector<long long> dp((n + 1) * (m + 1), LLONG_MIN);
    
    // Конец игры: разность 0
    for (int p = 0; p <= m; ++p) dp[n * (m + 1) + p] = 0;

    for (int i = n - 1; i >= 0; --i) {
        for (int prev = 0; prev <= m; ++prev) {
            long long best = LLONG_MIN;
            for (int take = 1; take <= m; ++take) {
                if (take == prev) continue;       // ограничение варианта 1
                if (i + take > n) break;
                long long sum_take = pref[i + take] - pref[i];
                long long opp = dp[(i + take) * (m + 1) + take];
                if (opp == LLONG_MIN) continue;   // недостижимое состояние
                long long diff = sum_take - opp;
                if (diff > best) best = diff;
                // при равных разностях автоматически выбирается минимальное take
            }
            dp[i * (m + 1) + prev] = best;
        }
    }

    long long result = dp[0]; // начальное состояние: i=0, prev=0
    cout << (result > 0 ? "1" : "0") << endl;

    return 0;
}