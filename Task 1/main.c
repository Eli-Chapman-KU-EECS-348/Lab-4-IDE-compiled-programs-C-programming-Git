#include <stdio.h>

int main(void)
{
    int score;
    int td_2pt;
    int td_1pt;
    int td_6pt;
    int fg_3pt;
    int safety;
    int total;

    printf("Enter 0 or 1 to STOP\n");

    while (1)
    {
        printf("Enter the NFL score: ");
        scanf("%d", &score);

        if (score <= 1)
        {
            break;
        }

        printf("\nPossible combinations of scoring plays if a team's score is %d:\n", score);

        // TD + 2pt conversions (8 points)
        for (td_2pt = 0; td_2pt * 8 <= score; td_2pt++)
        {
            // TD + 1pt field goals (7 points)
            for (td_1pt = 0; td_2pt * 8 + td_1pt * 7 <= score; td_1pt++)
            {
                // regular TDs (6 points)
                for (td_6pt = 0; td_2pt * 8 + td_1pt * 7 + td_6pt * 6 <= score; td_6pt++)
                {
                    // 3pt field goals (3 points)
                    for (fg_3pt = 0; td_2pt * 8 + td_1pt * 7 + td_6pt * 6 + fg_3pt * 3 <= score; fg_3pt++)
                    {
                        // Calculate the total points so far
                        total = td_2pt * 8 + td_1pt * 7 + td_6pt * 6 + fg_3pt * 3;

                        // If remaining points can be made up by safeties (2 points each)
                        if ((score - total) % 2 == 0)
                        {
                            // Calculate number of safeties needed
                            safety = (score - total) / 2;

                            // Only print if safety is non-negative
                            if (safety >= 0)
                            {
                                printf("%d TD + 2pt, %d TD + FG, %d TD, %d 3pt FG, %d Safety\n",
                                       td_2pt, td_1pt, td_6pt, fg_3pt, safety);
                            }
                        }
                    }
                }
            }
        }

        printf("\n");
    }

    return 0;
}
