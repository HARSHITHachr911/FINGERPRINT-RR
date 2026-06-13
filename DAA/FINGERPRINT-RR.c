#include <stdio.h>
#include <string.h>

#define d 256
#define q 101

void rabinKarp(char text[], char pattern[])
{
    int M = strlen(pattern);
    int N = strlen(text);

    int i, j;
    int p = 0; // hash value of pattern
    int t = 0; // hash value of text window
    int h = 1;

    for (i = 0; i < M - 1; i++)
        h = (h * d) % q;

    for (i = 0; i < M; i++)
    {
        p = (d * p + pattern[i]) % q;
        t = (d * t + text[i]) % q;
    }

    for (i = 0; i <= N - M; i++)
    {
        if (p == t)
        {
            for (j = 0; j < M; j++)
            {
                if (text[i + j] != pattern[j])
                    break;
            }

            if (j == M)
            {
                printf("Pattern found in fingerprint: %s\n", text);
                return;
            }
        }

        if (i < N - M)
        {
            t = (d * (t - text[i] * h) + text[i + M]) % q;

            if (t < 0)
                t += q;
        }
    }
}

int main()
{
    char database[][20] =
        {
            "AB12CD34",
            "EF56GH78",
            "U90KL12"};

    char query[20];

    printf("Enter query fingerprint pattern: ");
    scanf("%s", query);

    int found = 0;

    for (int i = 0; i < 3; i++)
    {
        int M = strlen(query);
        int N = strlen(database[i]);

        int p = 0, t = 0, h = 1;

        for (int k = 0; k < M - 1; k++)
            h = (h * d) % q;

        for (int k = 0; k < M; k++)
        {
            p = (d * p + query[k]) % q;
            t = (d * t + database[i][k]) % q;
        }

        for (int k = 0; k <= N - M; k++)
        {
            if (p == t)
            {
                int j;
                for (j = 0; j < M; j++)
                {
                    if (database[i][k + j] != query[j])
                        break;
                }

                if (j == M)
                {
                    printf("\nMatch Found!\n");
                    printf("Fingerprint Record: %s\n", database[i]);
                    found = 1;
                    break;
                }
            }

            if (k < N - M)
            {
                t = (d * (t - database[i][k] * h) + database[i][k + M]) % q;

                if (t < 0)
                    t += q;
            }
        }

        if (found)
            break;
    }

    if (!found)
        printf("\nNo Match Found!\n");

    return 0;
}
