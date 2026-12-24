#include <stdio.h>
#include <ctype.h>

// prototypes
void read_words(int counts[26]);
bool is_anagram(int counts[26]);

// main
int main(void){
    int counts[26] = {0};

    read_words(counts);

    if (is_anagram(counts)) printf("The words are anagrams.\n");
    else printf("The words are not anagrams.\n");

    return 0;
}

// definitions
void read_words(int counts[26]){
    char ch;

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

bool is_anagram(int counts[26]){
    for (int i = 0; i < 26; i++){
        if (counts[i] != 0) return false;
    }
    return true;
}

