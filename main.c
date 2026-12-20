
#include <stdio.h>

int main(void)
{
    char filename[256];
    char name[256];
    char best_name[256] = "";
    int id, english, math;
    long long highest = 0;
    int found = 0;

    if (scanf("%255s", filename) != 1)
        return 0;

    FILE *file = fopen(filename, "r");

    if (file == NULL)
    {
        printf("NG\n");
        return 0;
    }

    // ファイルから学生データを1件ずつ読み込む
    while (fscanf(file, "%d %255s %d %d",
                  &id, name, &english, &math) == 4)
    {
        long long total = (long long)english + math;

        // 最高得点を更新し、同点なら先に読んだ学生を残す
        if (!found || total > highest)
        {
            highest = total;
            snprintf(best_name, sizeof(best_name), "%s", name);
            found = 1;
        }
    }

    fclose(file);

    if (!found)
        printf("EMPTY\n");
    else
        printf("%s %lld\n", best_name, highest);

    return 0;
}
