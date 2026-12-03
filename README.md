# OS_T2_V14_Mutallibov

2-topshiriq, 14-variant. Bajardi: Mutallibov Azizbek (312-24).

Zinapoyali (jagged) massivda Paskal uchburchagi: i-qatorda i + 1 ta element.

## Kompilyatsiya va ishga tushirish

```bash
gcc -Wall -Wextra -g main.c -o main
./main
```

## Valgrind tekshiruvi

```bash
echo 6 | valgrind --leak-check=full ./main > valgrind.txt 2>&1
```
