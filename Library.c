//Connecting libraries
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

//Declaring constants
#define MAX_WEAPONS 10
#define MAX_DESCRIPTION_LENGTH 30
#define MAX_NAME_LENGTH 40

//Structure for a doubly linked list node
struct PoleListNode {
    int id;
    char* description;
    struct PoleListNode* prev;
    struct PoleListNode* next;
};

typedef struct PoleListNode PoleListNode;

//Structure for the head of a doubly linked list
struct PoleHead {
    int count;
    PoleListNode* first;
    PoleListNode* last;
};

typedef struct PoleHead PoleHead;

//The structure for the node of a doubly connected ring list
struct HeroNode {
    int id;
    struct HeroNode* prev;
    struct HeroNode* next;
    char name[MAX_NAME_LENGTH];
    PoleListNode* description;
    int age;
    int power;
    float height;
    float speed;
    int weapon_ids[MAX_WEAPONS];
    int weapon_count;
};

typedef struct HeroNode HeroNode;

//Structure for the head of a doubly linked ring list
struct HeroHead {
    int count;
    HeroNode* first;
    HeroNode* last;
};

typedef struct HeroHead HeroHead;

//The function of displaying information about commands with numeric codes
void information() {
    printf("\n\t\tCommand list\n\n");
    printf("0 - display information about commands\n");
    printf("1 - reading Star Wars heroes info from file\n");
    printf("2 - adding new Star Wars heroes\n");
    printf("3 - editing Star Wars hero information\n");
    printf("4 - deleting information about Star Wars heroes from the card file\n");
    printf("5 - display all information about the heroes of Star Wars\n");
    printf("6 - search for Star Wars hero by parameter\n");
    printf("7 - sorting the entire Star Wars heroes card file by parameter\n");
    printf("8 - saving the entire Star Wars Heroes file to a file\n");
    printf("9 - exit the program\n");
}

//The function of reading the file name from the user
char* getFileName() {
    char* fileName = NULL;
    size_t size = 16;
    size_t length = 0;

    printf("\n");
    fileName = (char*)malloc(size * sizeof(char*)); //Memory allocation

    //Checking for successful memory allocation
    if (fileName == NULL) {
        printf("Memory allocation error\n");
        return NULL;
    }

    printf("Enter file name: ");
    int c;

    //A loop for accepting a file name with a memory extension
    while ((c = getchar()) != '\n' && c != EOF) {
        if (length + 1 >= size) {
            size *= 2;
            fileName = (char*)realloc(fileName, size * sizeof(char));
            if (fileName == NULL) {
                printf("Memory allocation error\n");
                return NULL;
            }
        }
        fileName[length++] = (char)c;
    }

    fileName[length] = '\0'; //Ensuring zero-termination
    printf("\n");
    return fileName;
}

//Line clearing function
char* trim_whitespace(char* str) {
    char* end;

    while (isspace((unsigned char)*str)) str++;

    if (*str == 0) return str;

    end = str + strlen(str) - 1;
    while (end > str && isspace((unsigned char)*end)) end--; //Removing unnecessary spaces

    *(end + 1) = '\0'; //Ensuring zero-termination

    return str;
}

//The function of creating the head of a doubly ring linked list
HeroHead* create_hero_head() {
    HeroHead* hero_head = (HeroHead*)malloc(sizeof(HeroHead));
    if (hero_head == NULL) {
        printf("Memory allocation error\n");
        return 0;
    }
    //Setting the pointers to their original position
    hero_head -> count = 0;
    hero_head -> first = NULL;
    hero_head -> last = NULL;
    return hero_head;
}

//The function of creating a node of a doubly ring linked list
HeroNode* create_hero_node() {
    HeroNode* new_node = (HeroNode*)malloc(sizeof(HeroNode));
    if (new_node == NULL) {
        printf("Memory allocation error\n");
        return 0;
    }
    return new_node;
}

//The function of creating the head of a doubly linked list
PoleHead* create_pole_head() {
    PoleHead* pole_head = (PoleHead*)malloc(sizeof(PoleHead));
    if (pole_head == NULL) {
        printf("Memory allocation error\n");
        return 0;
    }
    //Setting the pointers to their original position
    pole_head->count = 0;
    pole_head->first = NULL;
    pole_head->last = NULL;
    return pole_head;
}

//The function of creating a node of a doubly linked list
PoleListNode* create_pole_node(int id, char *description) {
    PoleListNode* pole_node = (PoleListNode*)malloc(sizeof(PoleListNode));
    if (pole_node == NULL) {
        printf("Memory allocation error\n");
        return 0;
    }
    //Setting the pointers to their original position
    pole_node->id = id;
    pole_node->description = strdup(description); //Copying the description of the hero
    pole_node->prev = NULL;
    pole_node->next = NULL;
    return pole_node;
}

//The function of adding a description of the hero to a doubly linked list
void add_to_pole_list(PoleHead* pole_head, const char* description) {
    PoleListNode* current = pole_head -> first;
    char* trimmed_description = trim_whitespace(strdup(description)); //Clearing the description of unnecessary spaces

    PoleListNode* new_node = create_pole_node(pole_head -> count + 1, trimmed_description); //Creating a new node with a role
    //Updating pointers
    if (pole_head -> count == 0) {
        pole_head -> first = new_node;
        pole_head -> last = new_node;
    } else {
        pole_head -> last -> next = new_node;
        new_node -> prev = pole_head -> last;
        pole_head -> last = new_node;
    }
    pole_head -> count++;
    free(trimmed_description); //Clearing the memory
}

//The function of dividing a string by delimiter characters
void parse_line(const char* line, PoleHead* pole_head, HeroHead* hero_head) {
    char* token;
    char* line_copy = strdup(line);
    char* rest = line_copy;
    int weapon_index = 0;
    HeroNode* new_node = create_hero_node(); //Creating a new node for the hero
    
    //Updating pointers when adding a node
    hero_head->count++;
    if (hero_head->count == 1) {
        hero_head->first = new_node;
        hero_head->last = new_node;
        new_node->prev = new_node;
        new_node->next = new_node;
        new_node->id = hero_head->count;
    } else {
        hero_head->first = hero_head->first;
        new_node->prev = hero_head->last;
        new_node->next = hero_head->first;
        hero_head->first->prev = new_node;
        hero_head->last->next = new_node;
        hero_head->last = new_node;
        new_node->id = hero_head->count;
    }

    //Hero's Name Department
    token = strsep(&rest, ";");
    if (token) {
        strncpy(new_node->name, token, MAX_NAME_LENGTH);
    }
    //Hero Description Department
    token = strsep(&rest, ";");
    if (token) {
        int k = 1;
        PoleListNode* pnt = pole_head->first;
        if (pole_head->count > 0) {
            for (int i = 0; i < pole_head->count; i++) {
                if (strcmp(pnt->description, token) == 0 && k == 1) { //If the role is already in the list
                    new_node->description = pnt; //Referencing an existing node
                    k = 0;
                }
                pnt = pnt->next;
            }
        }
        if (pole_head->count == 0 || k == 1) { //If the hero's role is new
            add_to_pole_list(pole_head, token); //Adding a role to the list
            new_node->description = pole_head->last;
        }
    }

    //Separating the age of the hero
    token = strsep(&rest, ";");
    if (token) {
        new_node->age = atoi(token);
    }
    //Separation of the Hero's power
    token = strsep(&rest, ";");
    if (token) {
        new_node->power = atoi(token);
    }
    //Hero Growth Department
    token = strsep(&rest, ";");
    if (token) {
        new_node->height = atof(token);
    }
    //Hero Speed Squad
    token = strsep(&rest, ";");
    if (token) {
        new_node->speed = atof(token);
    }

    //Hero Armament Index Division
    token = strsep(&rest, ";");
    if (token) {
        char* weapon_rest = token;
        char* weapon_token = strsep(&weapon_rest, ","); //Taking one index
        new_node->weapon_count = 0;

        while (weapon_token != NULL && weapon_index < MAX_WEAPONS) {
            new_node->weapon_ids[weapon_index++] = atoi(weapon_token);
            weapon_token = strsep(&weapon_rest, ","); //We divide until we run out of dividers
        }
        new_node->weapon_count = weapon_index;
    }
    free(line_copy); //Clearing the memory
}

//The function of reading data from a file
void read_heroes_from_file(const char* filename, int* hero_count, HeroHead* hero_head, PoleHead* pole_head) {
    FILE* file = fopen(filename, "r");
    if (!file) { //Checking for a successful opening
        perror("Unable to open file");
    }

    char line[256];
    while (fgets(line, sizeof(line), file)) { //As long as there are lines
        if (strlen(line) > 1) {
            parse_line(line, pole_head, hero_head); //Sending the strings for parsing
            (*hero_count)++;
        }
    }
    fclose(file); //Closing the file
}

//The function of adding a hero to the list
void addHero(int hero_count, HeroHead* hero_head, PoleHead* pole_head) {
    char input [256];

    printf("Enter the data about the new hero in the format: name;description;age;strength;height;speed;id1,id2,...\n");
    fgets(input, sizeof(input), stdin); //We accept the data
    input[strcspn(input, "\n")] = '\0';

    if (strlen(input) > 1) {
        parse_line(input, pole_head, hero_head); //Sending the data for parsing
        hero_count++; //Increasing the number of heroes
    }
}

//Hero editing function
void editingHeroes(int id, HeroHead* hero_head) {
    char input[256];
    HeroNode* pnt = hero_head -> first;
    int flag;
    char* token;
    char* line_copy;
    char* rest;
    char* weapon_rest;
    char* weapon_token;
    int weapon_index = 0;

    flag = 0;
    for (int i = 0; i < hero_head -> count && flag != 1; i++) { //Search for a hero with a given id
        if (pnt -> id == id) {
            //Displaying information about the hero
            printf("|%-3s| %-15s | %-20s | %3s | %5s | %5s |%8s  | %-10s |\n", 
                "ID", "Name", "Description", "Age", "Power", "Height", "Speed", "Weapon IDs");
            printf("|---|-----------------|----------------------|-----|-------|--------|----------|------------|\n");
            printf("|%-3d| %-15s |", pnt -> id, pnt -> name);
            printf("%20s  |", pnt -> description -> description);
            printf("%3d  |%5d  | %5.2fm | %5.2fm/s |", pnt -> age, pnt -> power, pnt -> height, pnt -> speed);
            for (size_t j = 0; j < pnt -> weapon_count; j++) {
                printf("%2d ", pnt -> weapon_ids[j]);
            }
            printf("   |");
            printf("\n");
            printf("|---|-----------------|----------------------|-----|-------|--------|----------|------------|\n\n");
            flag = 1;
        }   
        pnt = pnt -> next; //If you haven't found it, move on to the next one.
    }
    if (flag == 0) {
        printf("There is no such id, try again");
    } else {
        //Requesting a field and data
        printf("Enter the data about the hero in the format: name;description;age;strength;height;speed;id1,id2,...\n");
        printf("If you don't need to edit the field, skip entering information'\n");
        getchar();
        fgets(input, sizeof(input), stdin);
        input[strcspn(input, "\n")] = '\0'; //Ensuring zero-termination

        line_copy = strdup(input); //Saving a copy of the string
        rest = line_copy;

        //Name Editing Check
        token = strsep(&rest, ";");
        if (token[0] != '\0') {
            strncpy(pnt -> prev -> name, token, MAX_NAME_LENGTH);
        }
        //Checking for editing the description
        token = strsep(&rest, ";");
        if (token[0] != '\0') {
            (pnt -> prev -> description -> description) = token;
        }
        //Age editing check
        token = strsep(&rest, ";");
        if (token[0] != '\0') {
            pnt -> prev -> age = atoi(token);
        }
        //Checking for editing power
        token = strsep(&rest, ";");
        if (token[0] != '\0') {
            pnt -> prev -> power = atoi(token);
        }
        //Checking for height editing
        token = strsep(&rest, ";");
        if (token[0] != '\0') {
            pnt -> prev -> height = atof(token);
        }
        //Checking for speed editing
        token = strsep(&rest, ";");
        if (token[0] != '\0') {
            pnt -> prev -> speed = atof(token);
        }
        //Checking for editing of weapon indexes
        token = strsep(&rest, ";");
        if (token[0] != '\0') {
            weapon_rest = token;
            weapon_token = strsep(&weapon_rest, ",");
            while (weapon_token != NULL) {
                pnt -> prev -> weapon_ids[weapon_index++] = atoi(weapon_token);
                weapon_token = strsep(&weapon_rest, ",");
            }
        }
        free(line_copy); //Clearing the memory
    }
}

//Hero removal function
void deletingHeroes(int id, HeroHead* hero_head) {
    HeroNode* pnt = hero_head -> first;
    int flag_main = 0;
    int flag_helper = 0;
    HeroNode* temp = hero_head -> first;
    int newID = 1;

    for (int i = 0; i < hero_head -> count && flag_main != 1; i++) { //Search for the right ID
        if (pnt -> id == id) { //If you have found the required id
            if (id == 1 && flag_helper == 0) { //If you need to delete the first node
                //Updating the pointers
                hero_head -> first = pnt -> next;
                pnt -> next -> prev = hero_head -> last;
                hero_head -> last -> next = hero_head -> first;
                hero_head -> count--;
                flag_helper = -1;
                flag_main = 1;
            }
            if (id == hero_head -> last -> id && flag_helper == 0) { //If you need to delete the last node
                //Updating the pointers
                hero_head -> last = pnt -> prev;
                pnt -> next = hero_head -> first;
                hero_head -> first -> prev = pnt -> prev;
                hero_head -> count--;
                flag_helper = -1;
                flag_main = 1;
            }
            if (flag_helper == 0) { //If the node is somewhere in the middle
                //Updating the pointers
                pnt -> prev -> next = pnt -> next;
                pnt -> next -> prev = pnt -> prev;
                hero_head -> count--;
                flag_helper = -1;
                flag_main = 1;
            }
        }
        pnt = pnt -> next; //Moving to the next node
    }
    if (flag_main == 0) {
        printf("There is no such id, try again");
    }

    for (int j = 0; j < hero_head -> count; j++) { //Updating the Hero indexes
        temp -> id = newID++;
        temp = temp -> next;
    }
}

//The function of displaying information about heroes
void printTable(HeroHead* hero_head) {
    //output of the table header
    printf("|%-3s| %-15s | %-20s | %3s | %5s | %5s |%8s  | %-10s |\n", 
           "ID", "Name", "Description", "Age", "Power", "Height", "Speed", "Weapon IDs");
    printf("|---|-----------------|----------------------|-----|-------|--------|----------|------------|\n");
    
    //Displaying information about heroes
    HeroNode* pnt = hero_head -> first;
    for (int i = 0; i < hero_head -> count; i++) {
        printf("|%-3d| %-15s |", pnt -> id, pnt -> name);
        printf("%20s  |", pnt -> description -> description);
        printf("%3d  |%5d  | %5.2fm | %5.2fm/s |", pnt -> age, pnt -> power, pnt -> height, pnt -> speed);
        for (size_t j = 0; j < pnt -> weapon_count; j++) {
            printf("%2d ", pnt -> weapon_ids[j]);
        }
        printf("   |");
        printf("\n");
        pnt = pnt -> next; //Moving on to the next hero
    }
    printf("|---|-----------------|----------------------|-----|-------|--------|----------|------------|\n\n"); //End of the table
}

//The hero information output function
void printHero(HeroNode* pnt) {
    printf("|%-3d| %-15s |", pnt -> id, pnt -> name);
    printf("%20s  |", pnt -> description -> description);
    printf("%3d  |%5d  | %5.2fm | %5.2fm/s |", pnt -> age, pnt -> power, pnt -> height, pnt -> speed);
    for (size_t j = 0; j < pnt -> weapon_count; j++) {
        printf("%2d ", pnt -> weapon_ids[j]);
    }
    printf("   |");
    printf("\n");
}

//Hero search function by the value of the information field
void finder(HeroHead* hero_head, char* pole_name, char* data) {
    const char* poles[] = {"name", "description", "age", "power", "height", "speed", "weapon_ids"}; //Field names
    char* value1;
    int value2[3];
    HeroNode* pnt = hero_head -> first;
    int flag = 0;
    char* endptr;
    char* weapon_token;
    int k = 0;

    //Output of the table header
    printf("|%-3s| %-15s | %-20s | %3s | %5s | %5s |%8s  | %-10s |\n", 
           "ID", "Name", "Description", "Age", "Power", "Height", "Speed", "Weapon IDs");
    printf("|---|-----------------|----------------------|-----|-------|--------|----------|------------|\n");
    
    //We search by name
    if (strcmp(pole_name, poles[0]) == 0) {
        value1 = data;
        for (int i = 0; i < hero_head -> count; i++) {
            if (strcmp(pnt -> name, value1) == 0) {
                printHero(pnt);
                flag++;
            }
            pnt = pnt -> next;
        }
    }

    //We search by description
    if (strcmp(pole_name, poles[1]) == 0) {
        value1 = data;
        for (int i = 0; i < hero_head -> count; i++) {
            if (strcmp(pnt -> description -> description, value1) == 0) {
                printHero(pnt);
                flag++;
            }
            pnt = pnt -> next;
        }
    }

    //We search by age
    if (strcmp(pole_name, poles[2]) == 0) {
        value1 = data;
        for (int i = 0; i < hero_head -> count; i++) {
            if (pnt -> age == atoi(value1)) {
                printHero(pnt);
                flag++;
            }
            pnt = pnt -> next;
        }
    }

    //We are searching by force
    if (strcmp(pole_name, poles[3]) == 0) {
        value1 = data;
        for (int i = 0; i < hero_head -> count; i++) {
            if (pnt -> power == atoi(value1)) {
                printHero(pnt);
                flag++;
            }
            pnt = pnt -> next;
        }
    }
    
    //We search by height
    if (strcmp(pole_name, poles[4]) == 0) {
        for (int i = 0; i < hero_head -> count; i++) {
            if (pnt -> height == strtof(data, &endptr)) {
                printHero(pnt);
                flag++;
            }
            pnt = pnt -> next;
        }
    }

    //We search by speed
    if (strcmp(pole_name, poles[5]) == 0) {
        for (int i = 0; i < hero_head -> count; i++) {
            if (pnt -> speed == strtof(data, &endptr)) {
                printHero(pnt);
                flag++;
            }
            pnt = pnt -> next;
        }
     }
    
    //We are searching through the indexes of armaments
    if (strcmp(pole_name, poles[6]) == 0) {
        int weapon_index = 0;
        char* weapon_rest = data;
        char* weapon_token = strsep(&weapon_rest, ",");
        while (weapon_token != NULL) {
            value2[weapon_index++] = atoi(weapon_token);
            weapon_token = strsep(&weapon_rest, ","); //We divide while there are separators
        }
        for (int i = 0; i < hero_head -> count; i++) { //Piecemeal copying
            if (memcmp(value2, pnt -> weapon_ids, 3) == 0) {
                printHero(pnt);
                flag++;
            }
            pnt = pnt -> next; //switching to the next element
        }
    }
    if (flag == 0) {
        printf("There are no heroes with this field value\n");
    }
    printf("|---|-----------------|----------------------|-----|-------|--------|----------|------------|\n");
}

//The smallest word search function
int find_less_word(char* word1, char* word2) {
    int len = strlen(word1) <= strlen(word2) ? strlen(word1) : strlen(word2);
    int ret = -1;
    int i = 0;
    while (ret == -1 && i < len) { //Character-by-character comparison
        if (word1[i] > word2[i]) ret = 1;
        if (word1[i] < word2[i]) ret = 0;
        i++;
    }
    //Return of comparison results
    if (ret == -1 && strlen(word1) > strlen(word2)) ret = 1;
    if (ret == -1 && strlen(word1) <= strlen(word2)) ret = 0;
    
    return ret;
}

//Function search for the smallest array
int find_less(int* w1, int* w2) {
    int ret = -1;
    int i = 0;
    while (ret == -1 && i < 3) { //Comparing each value
        if (w1[i] > w2[i]) ret = 1;
        if (w1[i] < w2[i]) ret = 0;
        i++;
    }
    if (ret == -1) ret = 0; //Return of comparison results
    return ret;
}

//Information field exchange function
void swap(struct HeroNode* pnt1, struct HeroNode* pnt2) {
    char name[MAX_NAME_LENGTH];
    //Name exchange
    strncpy(name, pnt1->name, MAX_NAME_LENGTH);
    strncpy(pnt1->name, pnt2->name, MAX_NAME_LENGTH);
    strncpy(pnt2->name, name, MAX_NAME_LENGTH);

    //Exchange of descriptions
    PoleListNode* desc = pnt1->description;
    pnt1->description = pnt2->description;
    pnt2->description = desc;

    //Age exchange
    int age = pnt1->age;
    pnt1->age = pnt2->age;
    pnt2->age = age;

    //Exchange of forces
    int power = pnt1->power;
    pnt1->power = pnt2->power;
    pnt2->power = power;

    //Growth Exchange
    float height = pnt1->height;
    pnt1->height = pnt2->height;
    pnt2->height = height;

    //Speed exchange
    float speed = pnt1->speed;
    pnt1->speed = pnt2->speed;
    pnt2->speed = speed;

    //Arms index exchange
    int weapon_count = pnt1->weapon_count;
    pnt1->weapon_count = pnt2->weapon_count;
    pnt2->weapon_count = weapon_count;

    int weapon_ids[MAX_WEAPONS];
    memcpy(weapon_ids, pnt1->weapon_ids, MAX_WEAPONS);
    memcpy(pnt1->weapon_ids, pnt2->weapon_ids, MAX_WEAPONS);
    memcpy(pnt2->weapon_ids, weapon_ids, MAX_WEAPONS);
}

//The function of sorting data in all directions
void sort_list(int hero_count, HeroHead* hero_head, PoleHead* pole_head, char* pole_name, int direction) {
    const char* poles[] = {"name", "description", "age", "power", "height", "speed", "weapon_ids"}; //Field names
    
    struct HeroNode* pnt1 = hero_head -> first;
    for (int i = 0; i < hero_count-1; i++) { //The first pointer
        struct HeroNode* pnt2 = pnt1 -> next;
        for (int j = 0; j < hero_count-i-1; j++) { //The second pointer

            //Checking all possible combinations for sorting
            if (strcmp(pole_name, poles[0]) == 0 && direction == 0) {if (find_less_word(pnt1->name, pnt2->name)) swap(pnt1, pnt2);}
            if (strcmp(pole_name, poles[0]) == 0 && direction == 1) {if (find_less_word(pnt1->name, pnt2->name)==0) swap(pnt1, pnt2);}
            if (strcmp(pole_name, poles[1]) == 0 && direction == 0) {if (find_less_word(pnt1->description->description, pnt2->description->description)) swap(pnt1, pnt2);}
            if (strcmp(pole_name, poles[1]) == 0 && direction == 1) {if (find_less_word(pnt1->description->description, pnt2->description->description)==0) swap(pnt1, pnt2);}
            if (strcmp(pole_name, poles[2]) == 0 && direction == 0) {if (pnt1->age > pnt2->age) swap(pnt1, pnt2);}
            if (strcmp(pole_name, poles[2]) == 0 && direction == 1) {if (pnt1->age < pnt2->age) swap(pnt1, pnt2);}
            if (strcmp(pole_name, poles[3]) == 0 && direction == 0) {if (pnt1->power > pnt2->power) swap(pnt1, pnt2);}
            if (strcmp(pole_name, poles[3]) == 0 && direction == 1) {if (pnt1->power < pnt2->power) swap(pnt1, pnt2);}
            if (strcmp(pole_name, poles[4]) == 0 && direction == 0) {if (pnt1->height > pnt2->height) swap(pnt1, pnt2);}
            if (strcmp(pole_name, poles[4]) == 0 && direction == 1) {if (pnt1->height < pnt2->height) swap(pnt1, pnt2);}
            if (strcmp(pole_name, poles[5]) == 0 && direction == 0) {if (pnt1->speed > pnt2->speed) swap(pnt1, pnt2);}
            if (strcmp(pole_name, poles[5]) == 0 && direction == 1) {if (pnt1->speed < pnt2->speed) swap(pnt1, pnt2);}
            if (strcmp(pole_name, poles[6]) == 0 && direction == 0) {if (find_less(pnt1->weapon_ids, pnt2->weapon_ids)) swap(pnt1, pnt2);}
            if (strcmp(pole_name, poles[6]) == 0 && direction == 1) {if (find_less(pnt1->weapon_ids, pnt2->weapon_ids)==0) swap(pnt1, pnt2);}
        
            pnt2 = pnt2 -> next; //Offset of the second pointer
        }
            
        pnt1 = pnt1 -> next; //Offset of the first pointer
    }
}

//The function of saving data to a file
void printFile(char* FileName, HeroHead* hero_head) {
    FILE* file = fopen(FileName, "w"); //Checking for a successful opening
    if (!file) {
        perror("Unable to open file");
    }

    //Writing the table header
    fprintf(file, "|%-3s| %-15s | %-20s | %3s | %5s | %5s |%8s  | %-10s |\n", 
           "ID", "Name", "Description", "Age", "Power", "Height", "Speed", "Weapon IDs");
    fprintf(file, "|---|-----------------|----------------------|-----|-------|--------|----------|------------|\n");
    
    HeroNode* pnt = hero_head -> first;
    for (int i = 0; i < hero_head -> count; i++) { //Recording of all the heroes
        fprintf(file, "|%-3d| %-15s |", pnt -> id, pnt -> name);
        fprintf(file, "%20s  |", pnt -> description -> description);
        fprintf(file, "%3d  |%5d  | %5.2fm | %5.2fm/s |", pnt -> age, pnt -> power, pnt -> height, pnt -> speed);
        for (size_t j = 0; j < pnt -> weapon_count; j++) {
            fprintf(file ,"%2d ", pnt -> weapon_ids[j]);
        }
        fprintf(file, "   |");
        fprintf(file, "\n");
        pnt = pnt -> next;
    }
    fprintf(file, "|---|-----------------|----------------------|-----|-------|--------|----------|------------|\n\n");
    fclose(file); //End of recording
}

//Main function
int main() {
    //Initializing variables and arrays
    int hero_count;
    char input[256];
    int direction;
    int command;
    char* fileName;
    char addMore;
    char editingMore;
    int editID;
    char deletingMore;
    int deleteID;
    PoleHead* pole_headALL;
    HeroHead* hero_headALL;
    char pole_name[256];
    char data[256];
    char* saveFileName;
    int countFile = 0;

    command = -1; //The starting value of the menu flag
    system("clear");
    printf("\nWelcome to the Star Wars heroes electronic file\n");
    information(); //Primary information output
    
    while (command != 9) { //While the flag code is not equal to 9, the exit code of the program
        printf("\nEnter the command number to execute: "); //Request for the first command
        if (scanf("%d", &command) != 1) {
            printf("\nInput error, please try again");
        } else {
            getchar();
            
            switch(command) {
                case 0: //Help output
                    information();
                    break;
                
                case 1: //Reading from a file
                    fileName = getFileName();
                    if (fileName != NULL) {
                        PoleHead* pole_head = create_pole_head(); //Creating the head of a doubly linked list
                        HeroHead* hero_head = create_hero_head(); //Creating the head of a doubly linked ring list
                        read_heroes_from_file(fileName, &hero_count, hero_head, pole_head);
                        printf("File '%s' successfully opened\n\n", fileName);
                        printTable(hero_head);
                        pole_headALL = pole_head;
                        hero_headALL = hero_head;
                        countFile++;
                        break;
                    }
                
                case 2: //Adding heroes to the list
                    if (countFile != 0) {
                        printf("\nWant to add more heroes? (y/n): ");
                        scanf(" %c", &addMore);
                        getchar();
                        while (addMore == 'y' || addMore == 'Y') { //Looping execution
                            hero_count++;
                            addHero(hero_count, hero_headALL, pole_headALL);
                            printf("\nWant to add more heroes? (y/n): ");
                            scanf(" %c", &addMore);
                            getchar();
                        }
                        printf("\n");
                        printTable(hero_headALL);
                     } else {
                        printf("\nThere are no heroes read from the file, enter command 1\n");
                     }
                     break;
                
                case 3: //Editing
                    if (countFile != 0) {
                        printf("\n\nWant to editing heroes? (y/n): ");
                        scanf(" %c", &editingMore);
                        getchar();
                        while (editingMore == 'y' || editingMore == 'Y') { //Looping execution
                            printf("\nEnter hero id to edit: ");
                            scanf("%d", &editID);
                            editingHeroes(editID, hero_headALL);
                            printf("\n\nWant to editing heroes? (y/n): ");
                            scanf(" %c", &editingMore);
                            getchar();
                        }
                        printf("\n\n");
                        printTable(hero_headALL);
                    } else {
                        printf("\nThere are no heroes read from the file, enter command 1\n");
                    }
                    break;

                case 4: //Removal
                    if (countFile != 0) {
                        printf("\n\nWant to delete heroes? (y/n): ");
                        scanf(" %c", &deletingMore);
                        getchar();
                        while (deletingMore == 'y' || deletingMore == 'Y') { //Looping execution
                            printf("\nEnter hero id to delete: ");
                            scanf("%d", &deleteID);
                            deletingHeroes(deleteID, hero_headALL);
                            hero_count--;
                            printf("\n\nWant to delete heroes? (y/n): ");
                            scanf(" %c", &deletingMore);
                            getchar();
                        }
                        printf("\n\n");
                        printTable(hero_headALL);
                    } else {
                        printf("\nThere are no heroes read from the file, enter command 1\n");
                    }
                    break;

                case 5: //Displaying information about heroes
                    if (countFile != 0) {
                        printTable(hero_headALL);
                    } else {
                        printf("\nThere are no heroes read from the file, enter command 1\n");
                    }
                    break;

                case 6: //Search
                    if (countFile != 0) {
                        printf("\nEnter the name of field for find(name/description/age/power/height/speed/weapon_ids): ");
                        fgets(pole_name, sizeof(pole_name), stdin);
                        pole_name[strcspn(pole_name, "\n")] = '\0'; //Zero-termination
                        printf("\nEnter the value of the field to search: ");
                        fgets(data, sizeof(data), stdin);
                        data[strcspn(data, "\n")] = '\0'; //Zero-termination
                        finder(hero_headALL, pole_name, data);
                    } else {
                        printf("\nThere are no heroes read from the file, enter command 1\n");
                    }
                    break;
                
                case 7: //Sorting
                    if (countFile != 0) {
                        printf("\nEnter the name of field for sort(name/description/age/power/height/speed/weapon_ids): ");
                        fgets(input, sizeof(input), stdin);
                        input[strcspn(input, "\n")] = '\0';
                        printf("\nEnter the direction of sort(0 - upper, 1 - lower): ");
                        scanf("%d", &direction);
                        sort_list(hero_count, hero_headALL, pole_headALL, input, direction);
                        printf("\n");
                        printTable(hero_headALL);
                    } else {
                        printf("\nThere are no heroes read from the file, enter command 1\n");
                    }
                    break;

                case 8: //Saving
                    if (countFile != 0) {
                        saveFileName = getFileName();
                        printTable(hero_headALL);
                        printFile(saveFileName, hero_headALL);
                        printf("\nThe file was saved successfully");
                    } else {
                        printf("\nThere are no heroes read from the file, enter command 1\n");
                    }
                    break;
            }
                    
        }
    }
    system("clear"); //Terminal Final cleaning

    return 0;
}