#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LEN 50
#define MAX_WORDS 1000

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordFreq;

void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

int main() {
    char paragraph[1000];
    WordFreq wordFreq[MAX_WORDS];
    int wordCount = 0;

    printf("Enter a paragraph:\n");
    fgets(paragraph, sizeof(paragraph), stdin);

    for (int i = 0; paragraph[i]; i++) {
        if (ispunct(paragraph[i])) {
            paragraph[i] = ' ';
        }
    }

    char *token = strtok(paragraph, " \n\t");
    while (token != NULL) {
        toLowerCase(token);


        int found = 0;
        for (int i = 0; i < wordCount; i++) {
            if (strcmp(wordFreq[i].word, token) == 0) {
                wordFreq[i].count++;
                found = 1;
                break;
            }
        }
        if (!found) {
            strcpy(wordFreq[wordCount].word, token);
            wordFreq[wordCount].count = 1;
            wordCount++;
            if (wordCount >= MAX_WORDS) {
                printf("Reached maximum word count limit.\n");
                break;
            }
        }
        token = strtok(NULL, " \n\t");
    }

    printf("\nWord frequencies:\n");
    for (int i = 0; i < wordCount; i++) {
        printf("%s: %d\n", wordFreq[i].word, wordFreq[i].count);
    }

    return 0;
}
