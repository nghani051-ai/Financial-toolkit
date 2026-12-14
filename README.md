# Generic Financial Data Analysis Toolkit (C++)

Console-based OOP project that analyses numeric series of any type using **templates**.

## Concepts used
- Function templates: `maxOf`, `minOf`, `averageOf`, `movingAverage`
- Class template `Series<T>` backed by a dynamic array (grows automatically)
- Dynamic memory: constructor, copy constructor, assignment operator, destructor
- Exception handling: `EmptySeriesException`, `InvalidWindowException`
- I/O formatting with `<iomanip>`

## Data sets
| Type | Data |
|---|---|
| `int` | Daily units sold |
| `float` | Closing prices |
| `double` | Daily turnover |

## Build & run
```
g++ -std=c++11 main.cpp -o finance
./finance        # finance.exe on Windows
```

## Sample output
See [`sample_output.txt`](sample_output.txt) (includes the comparison table and exception demos).
