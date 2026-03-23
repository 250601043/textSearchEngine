#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024

void toLowerCase(char *word) {
    size_t len = strlen(word);
    for (size_t i = 0; i < len; i++) {
        word[i] = tolower(word[i]);
    }
}

void search(char *searchWord, char *fileName, char *outputFileName) {

    char line[MAX_LINE_LENGTH];
    char lineLower[MAX_LINE_LENGTH];

    FILE *file = fopen(fileName, "r");

    if (file == NULL) {
        printf("Aradiginiz dosya bulunamadi.\n");
        return;
    }

    FILE *out = fopen(outputFileName, "w");

    if (out == NULL) {
        printf("Output dosyasi oluşturulamadi.\n");
        fclose(file);
        return;
    }

    int lineNumber = 0;
    int totalCount = 0;

    while (fgets(line, MAX_LINE_LENGTH, file) != NULL) {

        lineNumber++;

        strcpy(lineLower, line);
        toLowerCase(lineLower);

        int lineLen = strlen(lineLower);
        int wordLen = strlen(searchWord);

        for (int i = 0; i <= lineLen - wordLen; i++) {

            int j = 0;

            while (j < wordLen && lineLower[i + j] == searchWord[j]) {
                j++;
            }

            if (j == wordLen) {
                totalCount++;

                printf("  - Found on line: %d\n", lineNumber);
                fprintf(out, "  - Found on line: %d\n", lineNumber);

                i += wordLen - 1;
            }
        }
    }

    if (totalCount == 0) {
        printf("Kelime bulunamadi.\n");
        fprintf(out, "Kelime bulunamadi.\n");
    } else {
        printf("Toplam '%s': %d\n", fileName, totalCount);
        fprintf(out, "Toplam '%s': %d\n", fileName, totalCount);
    }

    fclose(file);
    fclose(out);
}

int main() {

    char searchWord[256];
    char searchWordLower[256];
    char fileName[256];
    char outputFileName[256];

    printf("Aramak istediginiz kelimeyi giriniz: ");
    scanf("%255s", searchWord);

    printf("Aramak istediginiz dosyanin adini giriniz: ");
    scanf("%255s", fileName);

    printf("Sonuclarin kaydedilecegi dosya adini giriniz: ");
    scanf("%255s", outputFileName);

    strcpy(searchWordLower, searchWord);
    toLowerCase(searchWordLower);

    search(searchWordLower, fileName, outputFileName);

    printf("\nSonuclar '%s' dosyasina kaydedildi.\n", outputFileName);

    return 0;
}