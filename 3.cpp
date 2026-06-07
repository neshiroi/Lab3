#include <bits/stdc++.h>
using namespace std;

// Структура для работы с большими целыми числами (длинная арифметика)
struct BigInt {
    static const int BASE = 1000;  // Основание системы счисления (10^3)
    vector<int> d;                 // Цифры числа в системе с основанием BASE

    // Конструктор из обычного целого
    BigInt(int v = 0) { *this = v; }

    // Присваивание из обычного целого
    BigInt& operator=(int v) {
        d.clear();
        if (v == 0) d.push_back(0);
        while (v) {
            d.push_back(v % BASE);
            v /= BASE;
        }
        return *this;
    }

    // Удаление ведущих нулей
    void trim() {
        while (d.size() > 1 && d.back() == 0)
            d.pop_back();
    }

    // Преобразование в строку для вывода
    string str() const {
        string s = to_string(d.back());  // Старшая цифра без ведущих нулей
        for (int i = (int)d.size() - 2; i >= 0; --i) {
            string t = to_string(d[i]);
            s += string(3 - t.length(), '0') + t;  // Добиваем нулями до 3 цифр
        }
        return s;
    }

    // Сложение с другим BigInt
    void add(const BigInt& b) {
        int n = max(d.size(), b.d.size());
        d.resize(n, 0);
        int carry = 0;
        for (int i = 0; i < n; ++i) {
            int cur = d[i] + carry + (i < b.d.size() ? b.d[i] : 0);
            d[i] = cur % BASE;
            carry = cur / BASE;
        }
        if (carry) d.push_back(carry);
    }

    // Умножение на обычное целое (малое число)
    void mul(int m) {
        int carry = 0;
        for (int &x : d) {
            int cur = x * m + carry;
            x = cur % BASE;
            carry = cur / BASE;
        }
        while (carry) {
            d.push_back(carry % BASE);
            carry /= BASE;
        }
    }

    // Остаток от деления на малое целое
    int mod(int m) const {
        int r = 0;
        for (int i = d.size() - 1; i >= 0; --i)
            r = (r * BASE + d[i]) % m;
        return r;
    }

    // Деление на малое целое
    void div(int m) {
        int r = 0;
        for (int i = d.size() - 1; i >= 0; --i) {
            int cur = r * BASE + d[i];
            d[i] = cur / m;
            r = cur % m;
        }
        trim();
    }
};

int main() {
    int a, b;
    cin >> a >> b;

    // Если b = 1, знаменатель равен 0, сумма расходится к бесконечности
    if (b == 1) {
        cout << "infinity";
        return 0;
    }

    // Вычисление чисел Эйлера второго рода A(n,k) для n = a
    // A(n,k) — количество перестановок мультимножества {1,1,2,2,...,n,n}
    // с k подъёмами (возрастающими соседними элементами)
    vector<int> A(1, 1);  // A(1,0) = 1
    for (int n = 2; n <= a; ++n) {
        vector<int> B(n);  // B(k) = A(n,k)
        for (int k = 0; k < n; ++k) {
            // Рекуррентное соотношение Эйлера II рода:
            // A(n,k) = (n-k)*A(n-1,k-1) + (k+1)*A(n-1,k)
            if (k) B[k] += (n - k) * A[k - 1];
            if (k < n - 1) B[k] += (k + 1) * A[k];
        }
        A = B;  // Переход к следующему n
    }

    // Вычисление числителя суммы: Σ_{k=0}^{a-1} A(a,k) * b^{a-k}
    BigInt num(0), pw(1);
    for (int i = 0; i < a; ++i) pw.mul(b);  // pw = b^a

    for (int k = 0; k < a; ++k) {
        BigInt t = pw;       // t = b^{a-k}
        t.mul(A[k]);         // t = A(a,k) * b^{a-k}
        num.add(t);          // накапливаем сумму
        if (k + 1 < a) pw.div(b);  // уменьшаем степень b
    }

    // Знаменатель формулы: (b-1)^{a+1}
    // Раскладываем (b-1) на простые множители: 2, 3, 5, 7
    // (других простых у b-1 нет, так как b <= 10)
    int base = b - 1;
    int p[4] = {2, 3, 5, 7}, e[4] = {0};

    // Подсчёт показателей степени в (b-1)^{a+1}
    for (int i = 0; i < 4; ++i)
        while (base % p[i] == 0) {
            e[i] += a + 1;  // умножаем показатель на a+1
            base /= p[i];
        }

    // Сокращение дроби: делим числитель на общие простые множители
    for (int i = 0; i < 4; ++i)
        while (e[i] && num.mod(p[i]) == 0) {
            num.div(p[i]);   // делим числитель на p[i]
            --e[i];          // уменьшаем показатель в знаменателе
        }

    // Вычисляем оставшийся знаменатель (после сокращения)
    int den = 1;
    for (int i = 0; i < 4; ++i)
        while (e[i]--) den *= p[i];

    // Вывод результата в виде несократимой дроби
    cout << num.str() << '/' << den;
}