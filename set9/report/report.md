# Отчёт по эмпирическому анализу строковых сортировок

Источник данных: `results/results.csv` (всего замеров: 480, алгоритмов: 4, датасетов: 4, диапазон n: 100..3000).

Каждый замер времени — среднее по 5 прогонам, единицы — микросекунды (мкс).

Счётчик сравнений считает каждое посимвольное обращение через `charAt` (включая вызовы из radix-алгоритмов).

## Алгоритмы

| Имя | Описание |
|---|---|
| stringMS    | MergeSort с посимвольным сравнением через `charAt` |
| ternaryQS   | 3-way string QS (Bentley–Sedgewick), опорный — `a[mid]` |
| msdRadix    | MSD radix sort, R = 256 + sentinel |
| msdRadix+QS | MSD radix с переключением на ternaryQS при `n < |Σ|=74` |

## Датасет: random (случайные строки)

![Время — random](figures/random_time.png)

![Сравнения — random](figures/random_comparisons.png)

**На n = 3000:**

Самые быстрые по времени:

- `msdRadix+QS` — 362.7 мкс
- `ternaryQS` — 424.9 мкс
- `msdRadix` — 437.1 мкс

Меньше всего посимвольных сравнений:

- `msdRadix` — 14 568 сравнений
- `msdRadix+QS` — 22 411 сравнений
- `ternaryQS` — 38 681 сравнений

## Датасет: reverseSorted (обратно отсортированные)

![Время — reverseSorted](figures/reverseSorted_time.png)

![Сравнения — reverseSorted](figures/reverseSorted_comparisons.png)

**На n = 3000:**

Самые быстрые по времени:

- `ternaryQS` — 239.0 мкс
- `msdRadix+QS` — 248.1 мкс
- `stringMS` — 377.5 мкс

Меньше всего посимвольных сравнений:

- `msdRadix` — 14 568 сравнений
- `msdRadix+QS` — 19 277 сравнений
- `stringMS` — 25 809 сравнений

## Датасет: almostSorted (почти отсортированные (20 случайных свопов))

![Время — almostSorted](figures/almostSorted_time.png)

![Сравнения — almostSorted](figures/almostSorted_comparisons.png)

**На n = 3000:**

Самые быстрые по времени:

- `msdRadix+QS` — 275.2 мкс
- `ternaryQS` — 303.8 мкс
- `stringMS` — 452.1 мкс

Меньше всего посимвольных сравнений:

- `msdRadix` — 14 568 сравнений
- `msdRadix+QS` — 19 717 сравнений
- `ternaryQS` — 31 540 сравнений

## Датасет: commonPrefix (общий префикс длины 5)

![Время — commonPrefix](figures/commonPrefix_time.png)

![Сравнения — commonPrefix](figures/commonPrefix_comparisons.png)

**На n = 3000:**

Самые быстрые по времени:

- `ternaryQS` — 405.4 мкс
- `msdRadix+QS` — 472.5 мкс
- `msdRadix` — 576.0 мкс

Меньше всего посимвольных сравнений:

- `msdRadix` — 44 590 сравнений
- `ternaryQS` — 50 429 сравнений
- `msdRadix+QS` — 52 518 сравнений

## Общие наблюдения

- **MSD radix sort + QS-switch** лидирует по времени на `random` и `almostSorted` — переключение на тернарный QS на подмассивах < 74 устраняет накладные расходы на инициализацию `count[R+2]` для коротких диапазонов.
- **Тернарный string QS** показывает лучшее время на `reverseSorted` и `commonPrefix` — выбор опорного `a[mid]` хорошо разбивает уже упорядоченные данные, а равная ветвь «срезает» общий префикс.
- **Чистый MSD radix** даёт минимум сравнений на всех датасетах (≈14.5 тыс при n=3000 и одинаковом random/reverseSorted/almostSorted), но платит за это аллокацией `count[R+2]` на каждом уровне рекурсии — отсюда более слабое время.
- **StringMergeSort** уверенно проигрывает по сравнениям, особенно на `commonPrefix`: 199 тыс сравнений против ~50 тыс у ternaryQS — каждое сравнение на merge-шаге проходит общий префикс заново, без LCP-кэширования.

## Соответствие теории

- **StringMergeSort**: `O(n log n)` обращений к строкам × средняя длина LCP. На `commonPrefix` число сравнений в ~4 раза больше, чем у ternaryQS — это и есть подтверждение влияния LCP на количество посимвольных сравнений.
- **Ternary QS**: `O(n log n + |s|)` посимвольных сравнений. На `commonPrefix` видна экономия по сравнению с MergeSort за счёт «срезания» общего префикса в равной ветви.
- **MSD radix**: `O(n × W)`, где W — средняя глубина различения. Число сравнений не зависит от исходного порядка (идентичные 14568 на random/reverseSorted/almostSorted), и растёт на `commonPrefix` пропорционально длине общего префикса.
- **MSD radix + QS-switch**: даёт небольшое увеличение числа сравнений по сравнению с чистым MSD radix (за счёт работы тернарного QS на хвостах), но выигрывает по времени.
