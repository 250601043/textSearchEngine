#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>


void toLowerCase(char *word) {
    for (int i = 0; i < strlen(word); i++) {
        word[i] = tolower(word[i]);
    }
}

void search(char *searchWord, char *fileName) {

    int max_line_length = 1024;
    char line[max_line_length];
    char lineLower[max_line_length];

    FILE *file = fopen(fileName, "r");

    if (file == NULL) {
        printf("Aradığınız dosya bulunamadı.\n");
        return;
    }

    int lineNumber = 0;
    int totalCount = 0;

    while (fgets(line, max_line_length, file) != NULL) {
            
        lineNumber++;
            
        strcpy(lineLower, line);
        toLowerCase(lineLower);

        int lineLen = strlen(lineLower);
        int wordLen = strlen(searchWord);
        int i = 0;

        while (i <= lineLen - wordLen) {
            if (lineLower[i] == searchWord[0]) {
                int j = 0;
                
                while (j < wordLen && lineLower[i + j] == searchWord[j]) {
                    j++; 
                }

                if (j == wordLen) {
                    totalCount++;
                    printf("  - Found on line: %d\n", lineNumber);
                    
                    i += wordLen; 
                    continue; 
                }
            }
            i++; 
        }
    }

    fclose(file);
        
    if (totalCount == 0) {
        printf("  (Word not found in this file)\n");
    } 
    else {
        printf("  Total in '%s': %d\n", fileName, totalCount);
    }
}

int main() {

    char searchWord[256];
    char searchWordLower[256];
    char fileName[256];

    printf("Aramak istediğiniz kelimeyi giriniz: ");
    scanf("%s", searchWord);

    printf("Aramak istediğiniz dosyanın adını giriniz: ");
    scanf("%s", fileName);

    strcpy(searchWordLower, searchWord);
    toLowerCase(searchWordLower);

    search(searchWordLower, fileName);
}