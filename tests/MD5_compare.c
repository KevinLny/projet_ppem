#include <stdio.h>
#include <string.h>


int main()
{
    FILE *fp = fopen("./md5.txt", "r");
    if (fp == NULL)
    {
        fprintf(stderr, "Error opening file md5.txt\n");
        return 1;
    }

    FILE *fp_ref = fopen("../../tests/md5_initial.txt", "r");
    if (fp_ref == NULL)
    {
        fprintf(stderr, "Error opening file md5_initial.txt\n");
        return 1;
    }

    char line[256];
    char line_ref[256];
    int count = 0;

    while (fscanf(fp, " %[^\r\n]", line) == 1 && fscanf(fp_ref, " %[^\r\n]", line_ref) == 1)
    {
        if (strcmp(line, line_ref) != 0)
        {
            printf("MD5 hashes do not match.\n");
            fclose(fp);
            fclose(fp_ref);
            return 1;
        }
        count++;
    }
    fclose(fp);
    fclose(fp_ref);
    printf("MD5 hashes match.\n");
    return 0;
}