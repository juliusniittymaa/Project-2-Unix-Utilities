#include <stdio.h>
#include <stdlib.h>

//This writes the count as a 4byte int and then the character
void write_run(int count, char letter) {
    fwrite(&count, sizeof(int), 1, stdout);
    fwrite(&letter, sizeof(char), 1, stdout);
}

int main(int argc, char *argv[]) {
    int c;              //this is the character that was just read
    int previous = 0;   //this is the character before it
    int count = 0;      //count how many times previous was seen in a row

    //if no files were given
    if (argc == 1) {
        printf("my-zip: file1 [file2 ...]\n");
        exit(1);
    }

    //this goes through all the files.
    //the count is not reset between files because they are all compressed into one output
    for (int i = 1; i < argc; i++) {
        FILE *fp = fopen(argv[i], "r");
        if (fp == NULL) {
            printf("my-zip: cannot open file\n");
            exit(1);
        }

        //this reads the file one character at a time
        while ((c = fgetc(fp)) != EOF) {
            if (count > 0 && c == previous) {
                count++;
            } else {
                //the character changed so write the old one
                //at the very start there is nothing to write yet
                if (count > 0) {
                    write_run(count, previous);
                }
                previous = c;
                count = 1;
            }
        }

        fclose(fp);
    }

    //this writes the last characters
    if (count > 0) {
        write_run(count, previous);
    }

    return 0;
}