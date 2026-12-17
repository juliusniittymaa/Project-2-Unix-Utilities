#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
    int count;     //count how many times the character is printed
    char letter;   //the charecter

    //if no files were given
    if (argc == 1) {
        printf("my-unzip: file1 [file2 ...]\n");
        exit(1);
    }

    
    //this goes through all the files
    for (int i = 1; i < argc; i++) {
        FILE *fp = fopen(argv[i], "r");
        if (fp == NULL) {
            printf("my-unzip: cannot open file\n");
            exit(1);
        }

        //read a 4byte integer and then one character until the file ends
        while (fread(&count, sizeof(int), 1, fp) == 1) {
            letter = fgetc(fp);

            //then print the character as many times as the count says
            for (int j = 0; j < count; j++) {
                printf("%c", letter);
            }
        }

        fclose(fp);
    }

    return 0;
}