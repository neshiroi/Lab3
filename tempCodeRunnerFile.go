package main

import (
    "fmt"
    "math"
    "math/big"
)

// sumSeries вычисляет ∑ n^a / b^n как big.Float с заданной точностью.
func sumSeries(a, b int) *big.Float {
    prec := uint(256)
    sum := new(big.Float).SetPrec(prec).SetFloat64(0)
    term := new(big.Float).SetPrec(prec)
    bn := new(big.Float).SetPrec(prec).SetFloat64(1) // b^n
    bFloat := new(big.Float).SetPrec(prec).SetInt64(int64(b))
    limit := new(big.Float).SetPrec(prec).SetFloat64(1e-60) // порог остановки

    for n := int64(1); ; n++ {
        bn.Mul(bn, bFloat) // b^n = b^(n-1) * b
        // num = n^a как float
        num := new(big.Float).SetPrec(prec).SetInt64(n)
        if a > 1 {
            pow := new(big.Float).SetPrec(prec).SetInt64(n)
            for i := 1; i < a; i++ {
                num.Mul(num, pow)
            }
        }
        term.Quo(num, bn) // n^a / b^n

        if term.Cmp(limit) < 0 {
            break
        }
        sum.Add(sum, term)
    }
    return sum
}

// floatToRational преобразует *big.Float в несократимую дробь через цепные дроби.
func floatToRational(f *big.Float) (num, den *big.Int) {
    maxDenom := big.NewInt(1)
    maxDenom.Exp(big.NewInt(10), big.NewInt(12), nil) // 10^12, достаточно для a,b ≤ 10

    a := big.NewInt(0)
    b := big.NewInt(1) // левая граница: 0/1
    c := big.NewInt(1)
    d := big.NewInt(0) // правая граница: 1/0

    // Представляем f как float64 для приблизительного сравнения
    f64, _ := f.Float64()

    for {
        medNum := new(big.Int).Add(a, c)
        medDen := new(big.Int).Add(b, d)

        // Если знаменатель превысил ограничение, останавливаемся
        if medDen.Cmp(maxDenom) > 0 {
            break
        }

        // Сравниваем медианту с f
        medFloat := float64(medNum.Int64()) / float64(medDen.Int64())
        // Если медианта больше f, сдвигаем правую границу
        if medFloat > f64 {
            c.Set(medNum)
            d.Set(medDen)
        } else {
            a.Set(medNum)
            b.Set(medDen)
        }

        // Проверяем, не достигли ли мы нужной точности
        if math.Abs(medFloat-f64) < 1e-15 {
            break
        }
    }

    // Берём в качестве ответа левую границу (она всегда ≤ f)
    num = new(big.Int).Set(a)
    den = new(big.Int).Set(b)

    // Сокращаем дробь
    g := new(big.Int).GCD(nil, nil, num, den)
    num.Div(num, g)
    den.Div(den, g)
    return
}

func main() {
    var a, b int
    fmt.Print("Enter a and b (1..10): ")
    fmt.Scan(&a, &b)

    if b == 1 {
        fmt.Println("infinity")
        return
    }

    sum := sumSeries(a, b)
    num, den := floatToRational(sum)
    fmt.Printf("%s/%s\n", num.String(), den.String())
}