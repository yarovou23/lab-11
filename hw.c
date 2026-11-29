#include <locale.h>
#include <stdio.h>

int main()
{
    setlocale(LC_ALL, "RUS");

    int a[100];
    int n;
    int min;
    int minIndex;
    int sum;
    int i;

    puts("Введите количество элементов массива:");
    scanf_s("%d", &n);

    if (n >= 1 && n <= 100)
    {
        puts("Введите элементы массива:");

        for (i = 0; i < n; i++)
        {
            scanf_s("%d", &a[i]);
        }

        min = a[0];
        minIndex = 0;

        for (i = 1; i < n; i++)
        {
            if (a[i] < min)
            {
                min = a[i];
                minIndex = i;
            }
        }

        if (minIndex + 3 < n)
        {
            sum = a[minIndex + 1] + a[minIndex + 2] + a[minIndex + 3];

            printf("Минимальный элемент: %d\n", min);
            printf("Сумма трёх элементов после него: %d\n", sum);
        }
        else
        {
            puts("После минимального элемента нет трёх элементов!");
        }
    }
    else
    {
        puts("Неверное количество элементов!");
    }

    return 0;
}
