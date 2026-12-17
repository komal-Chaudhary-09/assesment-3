
#include <stdio.h>
#include <stdlib.h>

struct Product
{
    int id;
    int count;
};

int hash(int id, int size)
{
    return id % size;
}

void initialize(struct Product table[], int size)
{
    for (int i = 0; i < size; i++)
    {
        table[i].id = -1;
        table[i].count = 0;
    }
}

void addProduct(struct Product table[], int id, int size)
{
    int index = hash(id, size);

    for (int i = 0; i < size; i++)
    {
        int pos = (index + i) % size;

        if (table[pos].id == id)
        {
            table[pos].count++;
            return;
        }

        if (table[pos].id == -1)
        {
            table[pos].id = id;
            table[pos].count = 1;
            return;
        }
    }

    printf("Hash table is full\n");
}

int findProduct(struct Product table[], int id, int size)
{
    int index = hash(id, size);

    for (int i = 0; i < size; i++)
    {
        int pos = (index + i) % size;

        if (table[pos].id == -1)
            return -1;

        if (table[pos].id == id)
            return pos;
    }

    return -1;
}

void showMostFrequent(struct Product table[], int size)
{
    int max = 0;
    int product = -1;

    for (int i = 0; i < size; i++)
    {
        if (table[i].id != -1)
        {
            if (table[i].count > max ||
               (table[i].count == max &&
                (product == -1 || table[i].id < product)))
            {
                max = table[i].count;
                product = table[i].id;
            }
        }
    }

    if (product == -1)
        printf("No products available\n");
    else
        printf("Most frequent product: %d, Count: %d\n", product, max);
}

void display(struct Product table[], int size)
{
    struct Product *arr = malloc(size * sizeof(struct Product));

    if (arr == NULL)
        return;

    int n = 0;

    for (int i = 0; i < size; i++)
    {
        if (table[i].id != -1)
            arr[n++] = table[i];
    }

    for (int i = 0; i < n - 1; i++)
    {
        for (int j = 0; j < n - i - 1; j++)
        {
            if (arr[j].id > arr[j + 1].id)
            {
                struct Product temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }

    printf("\nProduct ID  Frequency\n");

    for (int i = 0; i < n; i++)
        printf("%d          %d\n", arr[i].id, arr[i].count);

    free(arr);
}

int main()
{
    int n, size, q;

    scanf("%d %d", &n, &size);

    if (n < 0 || size <= 0)
        return 1;

    struct Product *table = malloc(size * sizeof(struct Product));

    if (table == NULL)
        return 1;

    initialize(table, size);

    for (int i = 0; i < n; i++)
    {
        int id;
        scanf("%d", &id);
        addProduct(table, id, size);
    }

    scanf("%d", &q);

    for (int i = 0; i < q; i++)
    {
        int id;
        scanf("%d", &id);

        int pos = findProduct(table, id, size);

        if (pos != -1)
            printf("%d found with frequency %d\n",
                   id, table[pos].count);
        else
            printf("Product Not Found\n");
    }

    showMostFrequent(table, size);
    display(table, size);

    free(table);

    return 0;
}
