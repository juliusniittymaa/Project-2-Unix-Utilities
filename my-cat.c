#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
    char buffer[1000];

    //we go through all the files. argv[0] is the program name so we start from 1
    //and if no files are given the loop does nothing
    for (int i = 1; i < argc; i++) {
        FILE *fp = fopen(argv[i], "r");
        if (fp == NULL) {
            printf("my-cat: cannot open file\n");
            exit(1);
        }

        
        //read and printt the file until it ends.
        //lines longer than the buffer is read in many parts
        while (fgets(buffer, sizeof(buffer), fp) != NULL) {
            printf("%s", buffer);
        }

        fclose(fp);
    }

    return 0;
}