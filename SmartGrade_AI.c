#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEYS 50
#define KEY_LEN 30
#define ANSWER_LEN 500

void toLowerCase(char text[]) {
    int i;
    for (i = 0; text[i] != '\0'; i++)
        text[i] = (char)tolower((unsigned char)text[i]);
}

int main() {
    char keywords[MAX_KEYS][KEY_LEN];
    char answer[ANSWER_LEN];
    int keywordCount = 0, maxMarks = 0;
    int matched, choice, i, scoreTimes10;
    float score;

    while (1) {
        printf("\n--- SMARTGRADE AI ---\n");
        printf("1. Enter Reference Keywords\n");
        printf("2. Evaluate Student Answer\n");
        printf("3. Exit\n");
        printf("Enter choice: ");

        if (scanf("%d", &choice) != 1)
            return 0;
        getchar();

        switch (choice) {
            case 1:
                printf("Enter maximum marks: ");
                scanf("%d", &maxMarks);
                getchar();

                printf("Enter number of keywords (1-50): ");
                scanf("%d", &keywordCount);
                getchar();

                if (keywordCount < 1 || keywordCount > MAX_KEYS) {
                    printf("Invalid keyword count!\n");
                    keywordCount = 0;
                    break;
                }

                for (i = 0; i < keywordCount; i++) {
                    printf("Enter keyword %d: ", i + 1);
                    scanf("%29s", keywords[i]);
                    toLowerCase(keywords[i]);
                }
                getchar();

                printf("Reference keywords saved.\n");
                break;

            case 2:
                if (keywordCount == 0 || maxMarks <= 0) {
                    printf("Enter valid reference keywords first!\n");
                    break;
                }

                printf("Enter student answer: ");
                fgets(answer, ANSWER_LEN, stdin);
                toLowerCase(answer);
                matched = 0;

                for (i = 0; i < keywordCount; i++) {
                    if (strstr(answer, keywords[i]) != NULL)
                        matched++;
                }

                score = ((float)matched / keywordCount) * maxMarks;
                printf("Matched keywords: %d of %d\n", matched, keywordCount);
                printf("Preliminary Score: %.2f / %d\n", score, maxMarks);

                if (matched == keywordCount)
                    printf("Feedback: All reference keywords found.\n");
                else if (matched > 0)
                    printf("Feedback: Some important keywords are missing.\n");
                else
                    printf("Feedback: No reference keywords were found.\n");

                printf("Note: This is keyword-based preliminary feedback.\n");
                break;

            case 3:
                printf("Exiting SmartGrade AI...\n");
                return 0;

            default:
                printf("Invalid choice!\n");
        }
    }
}