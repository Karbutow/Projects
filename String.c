#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define END '\0'

void help() {   //enters instructions
    printf("command list:\n");
    printf("start - set up the program with initial parameters of input and output\n");
    printf("\t-in file.txt - input from file, default from console\n");
    printf("\t-out file.txt - output in file, default in console\n");
    printf("help - print the all command\n");
    printf("clear - clear console\n");
    printf("end - end program process\n\n");
}

char* enter_seps(char rfile[50]) { //reads an array of separators
    FILE* file;
    int i = 0;
    char* seps = (char*)calloc(100, sizeof(char));
    char last = ' '; //last character to read (need it to know when to stop reading)
    if (strcmp(rfile, "c") == 0) { //compare the name of file with default setting ("c" for console, default)
        printf("enter separators: ");
    
        while (last!='\n') { //reading of characters; when last = '\n', stop reading
            scanf("%c", &last);
            seps[i] = last;
            i++;
        }
        i--;
        seps[i] = '\0'; //make an array of characters a sting
    }
    else{ // the same actions but with reading from file
        if((file=fopen(rfile,"r"))!=NULL) {
            fgets(seps, 100, file);
            seps[strlen(seps)-1] = (char)NULL;
            fclose(file);
        }
    }
    return seps;
}

// seps - user enters the separators
// local_seps - found separators from current string
// global_seps - multiplied version of seps (only length differs)
char** enter_text(char* seps, char rfile[50]) { //reads the text
    FILE* file;
    char** text = (char**)calloc(100, sizeof(char*));
    char last = ' ';
    int i = 0, j = 0, k = 0, kk = 0, h, hh;
    char* local_seps;
    char* global_seps;
    int l;
    int f = 1, ff = 0;
    char odd[100];

    if (strcmp(rfile, "c") == 0) {   //reading of characters; when last = '\n', stop reading
        printf("enter text:\n");
    
        while (f == 1) {
            text[i] = (char*)calloc(500, sizeof(char)); //set the memory for one (current) string
            local_seps = (char*)calloc(100, sizeof(char)); //an array to store separators from current string
            
            while (last!='\n') {   //reading of characters; when last = '\n', stop reading
                scanf("%c", &last);
                for (h = 0; h < strlen(seps); h++) {   // check if current character is a separator
                    if (last == seps[h]) {   //if yes, push a separator in local_seps
                        local_seps[k] = last; k++;
                    }
                }
                text[i][j] = last;
                j++;
            }

            // add a sep in the end if there's no sep
            j--;
            ff = 0; // set up a new flag
            for (h = 0; h < strlen(seps); h++) if (text[i][j-1]==seps[h]) ff = 1;
            if (ff == 1) text[i][j] = '\0'; // if there's a sep, make a string
            else { text[i][j] = seps[kk%strlen(seps)]; text[i][j+1] = '\0'; kk++; } // if there's no sep, add sep from an array of separators in order and make a string
            
            local_seps[k] = '\0'; // make an array of local seps a string

            l = strlen(seps)>strlen(local_seps) ? strlen(seps)*2 : strlen(local_seps)+strlen(seps); // condition : if length of seps greater than length of local_seps, l = 2 * length of seps, else l = length of seps + leng of local_seps
            global_seps = (char*)calloc(l, sizeof(char));
            for (h = 0; h < l-1; h++) global_seps[h] = seps[h%strlen(seps)]; // watch the image!!!
            global_seps[l-1] = '\0';
            
            // check if local_seps is a substring of global_seps
            ff = 0;
            for (h = 0; h < strlen(seps); h++) {
                f = 1;
                for (hh = 0; hh < strlen(local_seps); hh++) {
                    if (local_seps[hh]!=global_seps[hh+h]) f = 0;
                }
                if (f == 1) ff = 1;
            }
            f = ff;
            
            i++;

            // clean all flags and local indexes
            j = 0; k = 0;
            last = ' ';
        }
        // the end of text
        text[i] = (char*)calloc(1, sizeof(char));
        text[i][0] = END;
    }
    else { // same actions but with file
        if((file=fopen(rfile,"r"))!=NULL) {
            fgets(odd, 100, file);
            while (f == 1) {
                text[i] = (char*)calloc(500, sizeof(char));
                local_seps = (char*)calloc(strlen(seps)+1, sizeof(char));
                
                while (last!='\n') {
                    last = fgetc(file);
                    for (h = 0; h < strlen(seps); h++) {
                        if (last == seps[h]) { 
                            local_seps[k] = last; k++;
                        }
                    }
                    text[i][j] = last;
                    j++;
                }

                j--;
                text[i][j] = (char)NULL;
                ff = 0;
                for (h = 0; h < strlen(seps); h++) if (text[i][j-1]==seps[h]) { ff = 1; break; }
                if (ff == 1) text[i][j] = '\0';
                else { text[i][j] = seps[kk%strlen(seps)]; text[i][j+1] = '\0'; kk++; }
                
                local_seps[k] = '\0';

                l = strlen(seps)>strlen(local_seps) ? strlen(seps)*2 : strlen(local_seps)+strlen(seps);
                global_seps = (char*)calloc(l, sizeof(char));
                for (h = 0; h < l-1; h++) global_seps[h] = seps[h%strlen(seps)];
                global_seps[l-1] = '\0';
                
                ff = 0;
                for (h = 0; h < strlen(seps); h++) {
                    f = 1;
                    for (hh = 0; hh < strlen(local_seps); hh++) {
                        if (local_seps[hh]!=global_seps[hh+h]) f = 0;
                    }
                    if (f == 1) ff = 1;
                }
                f = ff;
                
                i++;
                j = 0; k = 0;
                last = ' ';
            }
            text[i] = (char*)calloc(1, sizeof(char));
            text[i][0] = END;

            fclose(file);
        }
    }


    return text;
}

char* create_new_str(char* str, char* seps) {
    char* new_str;
    char** words = (char**)calloc(500, sizeof(char*));
    int* count;
    int i, j = 0, k = 0, kk, h;
    int f = 0;
    int min;
    
    // separate the str into words
    for (i = 0; i < strlen(str); i++) {
        for (h = 0; h < strlen(seps); h++) if (str[i] == seps[h]) f = 1; //check if current char (str[i]) is a sep
        if (f == 1) {
            // j - index of the begining of word and i - index of curent char
            words[k] = (char*)calloc(i-j+2, sizeof(char));
            for (h = j; h < i+1; h++) words[k][h-j] = str[h]; // copy all char from string in word (from j to i included)
            words[k][i-j+1] = '\0';
            k++;
            j=i+1;
            f=0;
        }
    }

    // count the length of all words and save in array count
    count = (int*)calloc(k-1, sizeof(int));
    f = 0;
    count[0] = strlen(words[0]);
    for (i = 1; i < k; i++) {
        count[i] = strlen(words[i]); 
        if (count[i-1] > count[i]) f = 1; // in same time check if we really need to change the string (f flag stands for it)
    }
    

    kk = 0;
    new_str = (char*)calloc(strlen(str)+1, sizeof(char));
    // change the order of words in str
    if (f == 1) { 
        for (i = 0; i < k; i++) {
            min = 1000;
            for (j = 0; j < k; j++) if (min > count[j]) {min = count[j]; h = j;} //find min in str
            count[h] = 1000; // 
            for (j = 0; j < min; j++) new_str[j+kk] = words[h][j]; // copy all char from word which index is the same as the minimum in count 
            kk += j;
        }
        new_str[kk] = '\0';
        return new_str;
    }
    else return END;
}

int main() {
    // vars for parsing the commands
    int i, j, k;
    int in = 0, out = 0;
    char rfile[50] = "c";
    char wfile[50] = "c";
    
    char commands[4][10] = {"start", "help", "clear", "end"};
    char command[50];
    char word[50];
    int f;

    /////
    // vars for algorithm
    char* seps;
    char** text;

    char* str;

    FILE* file;

    ////

    help();

    while (f != 3) {
        // init the names of files as default ("c")
        strcpy(rfile, "c");
        strcpy(wfile, "c");
        f = -1;

        fgets(command, 50, stdin);
        for (i = 0; i < 4; i++) if (strncmp(commands[i], command, strlen(commands[i])) == 0) f = i; //we find f flag that is a index of command

        if (f == 0) {
            j = 0;
            for (i = 5; i < strlen(command); i++) { // char that are after the command name
                if (command[i] == ' ' || command[i] == '\n') {
                    if (strcmp(word, "-in") == 0) { in = 1; }
                    else if (strcmp(word, "-out") == 0) { out = 1; }
                    else {
                        if (in == 1) { strcpy(rfile, word); in = 0; }
                        if (out == 1) { strcpy(wfile, word); out = 0; }
                    }
                    for (k = 0; k < 49; k++) word[k] = (char)NULL; 
                    j = 0;
                } else {
                    word[j] = command[i]; word[j+1] = '\0'; // copy char from command string to word
                    j++;
                }
            }

            ///////

            seps = enter_seps(rfile);
            text = enter_text(seps, rfile);

            i = 0;
            if (strcmp(wfile, "c") == 0) {
                printf("\n");
                while(text[i][0]!=END) {
                    str = create_new_str(text[i], seps);
                    if (str != END) printf("%s\n", str);
                    i++;
                }
            }
            else { // the same for file
                if((file=fopen(wfile,"w"))!=NULL) {
                    while(text[i][0]!=END) {
                        str = create_new_str(text[i], seps);
                        if (str != END) fprintf(file, "%s\n", str);
                        i++;
                    }
                    fclose(file);
                }
            }
        }
        if (f == 1) help();
        if (f == 2) system("clear");
    }
    
    return 0;    
}