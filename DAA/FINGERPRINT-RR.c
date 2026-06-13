#include <stdio.h>
#include <string.h>

int search(char text[], char pattern[])
{
    int n = strlen(text);
    int m = strlen(pattern);

    for (int i = 0; i <= n - m; i++)
    {
        int j;

        for (j = 0; j < m; j++)
        {
            if (text[i + j] != pattern[j])
                break;
        }

        if (j == m)
            return 1;
    }

    return 0;
}

int main()
{
    char database[3][20] = {
        "AB12CD34",
        "EF56GH78",
        "IJ90KL12"};

    char query[20];

    printf("Enter fingerprint pattern: ");
    scanf("%s", query);

    int found = 0;

    for (int i = 0; i < 3; i++)
    {
        if (search(database[i], query))
        {
            printf("Match Found in %s\n", database[i]);
            found = 1;
        }
    }

    if (!found)
        printf("No Match Found\n");

    return 0;
}
