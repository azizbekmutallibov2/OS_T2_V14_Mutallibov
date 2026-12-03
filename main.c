/*
 * 2-topshiriq, 14-variant
 * Bajardi: Mutallibov Azizbek, 312-24 guruh
 *
 * "Zinapoyali" (jagged) massiv: i-qatorda i + 1 ta element bo'lgan
 * Paskal uchburchagini dinamik xotirada qurish.
 */
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <limits.h>

#define MAX_N 30   /* C(33,16) dan katta qiymatlar int ga sig'maydi */

/* Bitta butun sonni xavfsiz o'qiydi (harf kiritilsa 0 qaytaradi) */
static int butun_oqi(const char *taklif, int *natija)
{
    char buf[128];
    char *end;
    long v;

    printf("%s", taklif);
    fflush(stdout);
    if (fgets(buf, sizeof buf, stdin) == NULL)
        return 0;
    errno = 0;
    v = strtol(buf, &end, 10);
    if (end == buf || errno == ERANGE || v < INT_MIN || v > INT_MAX)
        return 0;
    while (*end == ' ' || *end == '\t' || *end == '\n' || *end == '\r')
        end++;
    if (*end != '\0')
        return 0;
    *natija = (int)v;
    return 1;
}

/* Uchburchakni bo'shatadi va pointerni NULL qiladi
 * (argument pointer orqali o'zgartiriladi). */
void tozala(int ***t, int n)
{
    int i;
    if (t == NULL || *t == NULL)
        return;
    for (i = 0; i < n; i++)
        free((*t)[i]);        /* har bir qator */
    free(*t);                 /* qatorlarga pointerlar massivi */
    *t = NULL;
}

/* n qatorli Paskal uchburchagini quradi.
 * Xatolik bo'lsa, ajratilgan hamma xotira bo'shatilib NULL qaytadi. */
int **paskal_qur(int n)
{
    int **t;
    int i, j;

    t = malloc(n * sizeof *t);
    if (t == NULL)
        return NULL;

    for (i = 0; i < n; i++) {
        t[i] = malloc((i + 1) * sizeof **t);   /* i-qatorda i+1 ta element */
        if (t[i] == NULL) {
            tozala(&t, i);                      /* faqat ajratilgan i ta qator */
            return NULL;
        }
        t[i][0] = t[i][i] = 1;
        for (j = 1; j < i; j++)
            t[i][j] = t[i - 1][j - 1] + t[i - 1][j];
    }
    return t;
}

/* Uchburchakni chiqaradi */
void chiqar(int **t, int n)
{
    int i, j;
    for (i = 0; i < n; i++) {
        for (j = 0; j <= i; j++)
            printf("%d ", *(*(t + i) + j));
        printf("\n");
    }
}

int main(void)
{
    int n;
    int **t;

    if (!butun_oqi("Qatorlar sonini kiriting (1..30): ", &n)) {
        printf("Xato: butun son kiritilmadi!\n");
        return 1;
    }
    if (n < 1 || n > MAX_N) {
        printf("Xato: qatorlar soni 1 dan %d gacha bo'lishi kerak!\n", MAX_N);
        return 1;
    }

    t = paskal_qur(n);
    if (t == NULL) {
        printf("Xato: xotira ajratib bo'lmadi!\n");
        return 1;
    }

    printf("Paskal uchburchagi (%d qator):\n", n);
    chiqar(t, n);

    tozala(&t, n);
    printf("Xotira bo'shatildi, t = %p\n", (void *)t);
    return 0;
}
