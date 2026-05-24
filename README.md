## Структура

- [`src/StringGenerator.h`](src/StringGenerator.h:1) / [`src/StringGenerator.cpp`](src/StringGenerator.cpp:1) — генератор тестовых массивов (алфавит из 74 символов).
- [`src/StringSortTester.h`](src/StringSortTester.h:1) / [`src/StringSortTester.cpp`](src/StringSortTester.cpp:1) — реализации всех 6 алгоритмов и драйвер замеров (время + число посимвольных сравнений).
- [`src/main.cpp`](src/main.cpp:1) — экспериментальный гонщик, пишет CSV.
- [`plot.py`](plot.py:1) — построение графиков из `results.csv`.
- [`codeforces/`](codeforces/A1m_string_mergesort.cpp:1) — файлы посылок для CodeForces (`A1m`, `A1q`, `A1r`, `A1rq`).

## Сборка и запуск

```bash
make
./bench --step 100 --max 3000 --repeats 5 --out results.csv
python3 plot.py results.csv
```

Параметры:
- `--step`     — шаг сетки размеров массива (по умолчанию 100)
- `--max`      — максимальный размер массива (по умолчанию 3000)
- `--repeats`  — число повторов для усреднения времени
- `--out`      — путь к выходному CSV

## Алгоритмы

Все версии сортируют в прямом лексикографическом порядке и считают только
посимвольные сравнения (`g_charCmp`).

| Алгоритм                          | Метод                                  | Сложность                  |
|-----------------------------------|----------------------------------------|----------------------------|
| `std_quicksort`                   | Quicksort, median-of-three, `strcmp`   | O(n·log n) сравнений строк |
| `std_mergesort`                   | Top-down mergesort, `strcmp`           | Θ(n·log n) сравнений строк |
| `string_quicksort3`               | Тернарный (3-way) string quicksort     | O(n·d + n·log n)           |
| `string_mergesort`                | Mergesort с LCP                        | O(D + n·log n)             |
| `msd_radix`                       | MSD radix sort (R=256)                 | O(n·d)                     |
| `msd_radix_quick`                 | MSD radix sort с переключением (n < 74)| O(n·d) на больших, лучше на хвостах |

Где `d` — длина строки, `D` — суммарная длина общих префиксов.

## Тестовые данные

- `random` — случайные строки;
- `reverse_sorted` — строки отсортированы в обратном порядке;
- `almost_sorted` — отсортированный массив с небольшим числом случайных перестановок (~2%);
- `common_prefixes` — группы строк с общими префиксами длины 8 (по 25 строк в группе).

Для каждой категории сначала генерируется массив максимальной длины 3000,
а из него берутся префиксные подмассивы размеров 100, 200, …, 3000.

## CSV формат

```
dataset,n,algorithm,time_us,char_cmp
```

- `time_us`   — среднее время в микросекундах по `--repeats` запускам;
- `char_cmp`  — число посимвольных сравнений (за один запуск).

## ID посылок на codeforces:
A1m - 375942760
A1q - 375943425
A1r - 375944094
A1rq - 375944342
