#include <stdio.h>
#include <stdlib.h>
#include <string.h>

//This prints all the lines of the file that have the search term in them
void search(char *term, FILE *fp) {
    char *line = NULL;   //getline makes this as big as needed
    size_t size = 0;

    while (getline(&line, &size, fp) != -1) {
        //strstr returns null if the term is not in the line
        if (strstr(line, term) != NULL) {
            printf("%s", line);
        }
    }

    free(line);
}

int main(int argc, char *argv[]) {
    //if no search term was given
    if (argc == 1) {
        printf("my-grep: searchterm [file ...]\n");
        exit(1);
    }


    //if only the search term was given so then read what the user types
    if (argc == 2) {
        search(argv[1], stdin);
    }

    
    //this goes through all the files. argv[1] is the search term so start from 2
    for (int i = 2; i < argc; i++) {
        FILE *fp = fopen(argv[i], "r");
        if (fp == NULL) {
            printf("my-grep: cannot open file\n");
            exit(1);
        }

        search(argv[1], fp);
        fclose(fp);
    }

    return 0;
}