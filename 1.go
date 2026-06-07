package main

import (
    "fmt"
    "math"
)

// Функция, заданная графически (Вариант 1)
func f(x float64) float64 {
    if x < -3.0 {
        // Участок 1: Прямая y = x + 3
        return x + 3.0
    } else if x <= 1.0 {
        // Участок 2: Экспонента y = 3^x
        return math.Pow(3.0, x)
    } else if x <= 5.0 {
        // Участок 3: Нижняя полуокружность
        R := 2.0
        x0 := 3.0
        y0 := 3.0
        return y0 - math.Sqrt(R*R - (x-x0)*(x-x0))
    } else {
        // Участок 4: Убывающая прямая y = -1.5x + 10.5
        return -1.5*x + 10.5
    }
}

func main() {
    var xStart, xEnd, dx float64
    fmt.Print("Enter X_start, X_end, dx: ")
    fmt.Scan(&xStart, &xEnd, &dx)

    fmt.Printf("%10s | %10s\n", "x", "f(x)")
    fmt.Println("---------------------")

    for x := xStart; x <= xEnd; x += dx {
        fmt.Printf("%10.4f | %10.4f\n", x, f(x))
    }
}