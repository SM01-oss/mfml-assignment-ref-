#include <stdio.h>

void gaussEli(int m, int n, int a[m][n + 1])
{
    int i, j, k, piv, fac;

    for (i = 0; i < m && i < n; i++)
    {
        // Partial pivoting: swap with a row below that has non-zero pivot
        if (a[i][i] == 0)
        {
            for (k = i + 1; k < m; k++)
            {
                if (a[k][i] != 0)
                {
                    for (j = 0; j <= n; j++)
                    {
                        int temp = a[i][j];
                        a[i][j] = a[k][j];
                        a[k][j] = temp;
                    }
                    break;
                }
            }
        }

        if (a[i][i] == 0)
            continue;

        piv = a[i][i];

        for (k = i + 1; k < m; k++)
        {
            fac = a[k][i];
            if (fac != 0)
            {
                for (j = i; j <= n; j++)
                {
                    a[k][j] = piv * a[k][j] - fac * a[i][j];
                }
            }
        }
    }
}

void main()
{
    int m, n, i, j;
    int x, y, z;

    printf("Enter number of rows: ");
    scanf("%d", &m);
    printf("Enter number of columns (variables): ");
    scanf("%d", &n);

    int a[m][n + 1];

    printf("Enter augmented matrix (%d x %d, last column = constants):\n", m, n + 1);
    for (i = 0; i < m; i++)
        for (j = 0; j <= n; j++)
            scanf("%d", &a[i][j]);

    printf("\nOriginal Augmented Matrix:\n");
    for (i = 0; i < m; i++)
    {
        for (j = 0; j < n; j++)
            printf("%4d ", a[i][j]);
        printf("| %d\n", a[i][n]);
    }

    gaussEli(m, n, a);

    printf("\nRow Echelon Form (REF):\n");
    for (i = 0; i < m; i++)
    {
        for (j = 0; j < n; j++)
            printf("%4d ", a[i][j]);
        printf("| %d\n", a[i][n]);
    }

    // NOTE: back-substitution below is hardcoded for a 3x3 system
    if (m == 3 && n == 3)
    {
        z = a[2][3] / a[2][2];
        y = (a[1][3] - a[1][2] * z) / a[1][1];
        x = (a[0][3] - a[0][2] * z - a[0][1] * y) / a[0][0];

        printf("\nSolution:\n");
        printf("x = %d\n", x);
        printf("y = %d\n", y);
        printf("z = %d\n", z);
    }
}