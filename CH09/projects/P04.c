#include <stdio.h>
#include <ctype.h>

// prototypes
void read_words(int counts[26]);

// main
int main(void){
    int counts[26] = {0};
    char ch;

    read_words(counts);

    for (int i = 0; i < 26; i++){
        if (alpha[i] != 0){
            printf("The words are not anagrams.\n");
            return 0;
        }
    }

    printf("The words are anagrams.\n");
    return 0;
}

// definitions
void read_word(int counts[26]){
    printf("Enter the first word: ");
    while((ch = tolower(getchar())) != '\n'){
        if (isalpha(ch)){
            counts[ch - 'a']++;
        }
    }

    printf("Enter the second word: ");
    while((ch = tolower(getchar())) != '\n'){
        if (isalpha(ch)){
            counts[ch - 'a']--;
        }
    }

}

