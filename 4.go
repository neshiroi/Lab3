package main

import (
    "fmt"
)

func main() {
    var n, m int
    fmt.Print("Enter n and m: ")
    fmt.Scan(&n, &m)

    if n < 5 || n > 50000 || m < 2 || m > 100 {
        fmt.Println("Invalid input constraints.")
        return
    }

    a := make([]int64, n)
    fmt.Printf("Enter %d integers: ", n)
    for i := 0; i < n; i++ {
        fmt.Scan(&a[i])
    }

    pref := make([]int64, n+1)
    for i := 0; i < n; i++ {
        pref[i+1] = pref[i] + a[i]
    }

    const INF_NEG int64 = -1 << 62
    dp := make([]int64, (n+1)*(m+1))
    for i := range dp {
        dp[i] = INF_NEG
    }
    for p := 0; p <= m; p++ {
        dp[n*(m+1)+p] = 0
    }

    for i := n - 1; i >= 0; i-- {
        for prev := 0; prev <= m; prev++ {
            best := INF_NEG
            for take := 1; take <= m; take++ {
                if take == prev {
                    continue // вариант 1
                }
                if i+take > n {
                    break
                }
                sumTake := pref[i+take] - pref[i]
                opp := dp[(i+take)*(m+1)+take]
                if opp == INF_NEG {
                    continue
                }
                diff := sumTake - opp
                if diff > best {
                    best = diff
                }
            }
            dp[i*(m+1)+prev] = best
        }
    }

    if dp[0] > 0 {
        fmt.Println("1")
    } else {
        fmt.Println("0")
    }
}