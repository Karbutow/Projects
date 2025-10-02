#include <iostream>
#include <cstdlib>
#include <ctime>

using namespace std;

struct Node {
    char data;
    Node* next;
};

const int UNIVERSE_SIZE = 26;
const char FIRST_LETTER = 'A';

int charToIndex(char c) {
    return c - FIRST_LETTER;
}

char indexToChar(int index) {
    return FIRST_LETTER + index;
}

bool isValidSet(const char* input) {
    for (int i = 0; input[i] != '\0'; i++) {
        if (input[i] < 'A' || input[i] > 'Z') {
            return false;
        }
    }
    return true;
}

int safeInputInt(const char* prompt, int minVal, int maxVal) {
    int value;
    while (true) {
        cout << prompt;
        cin >> value;
        
        if (cin.fail() || value < minVal || value > maxVal) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Error! Enter number from " << minVal << " to " << maxVal << ": ";
        } else {
            cin.ignore(1000, '\n');
            return value;
        }
    }
}

void safeInputSet(char* buffer, int bufferSize, const char* setName) {
    while (true) {
        cout << "Enter set " << setName << " (capital Latin letters A-Z): ";
        cin.getline(buffer, bufferSize);
        
        if (isValidSet(buffer)) {
            break;
        } else {
            cout << "Error! The set must contain only uppercase Latin letters A-Z.\n";
        }
    }
}

void generateRandomString(char* result, int& size) {
    size = 0;
    for (int i = 0; i < UNIVERSE_SIZE; i++) {
        if (rand() % 2) {
            result[size++] = indexToChar(i);
        }
    }
    result[size] = '\0';
}

void generateRandomStringWithProbability(char* result, int& size, int p, int q) {
    size = 0;
    for (int i = 0; i < UNIVERSE_SIZE; i++) {
        if (rand() % p > q) {
            result[size++] = indexToChar(i);
        }
    }
    result[size] = '\0';
}

void generateRandomSubsetFixedSize(char* result, int& size, int k) {
    if (k > UNIVERSE_SIZE) k = UNIVERSE_SIZE;
    if (k < 0) k = 0;
    
    char universe[UNIVERSE_SIZE];
    for (int i = 0; i < UNIVERSE_SIZE; i++) {
        universe[i] = indexToChar(i);
    }
    
    for (int i = 0; i < k; i++) {
        int p = rand() % (UNIVERSE_SIZE - i);
        if (p != 0) {
            char temp = universe[i];
            universe[i] = universe[i + p];
            universe[i + p] = temp;
        }
    }
    
    size = k;
    for (int i = 0; i < k; i++) {
        result[i] = universe[i];
    }
    result[size] = '\0';
}

void stringToCharArray(const char* input, char* output, int& size) {
    size = 0;
    bool used[UNIVERSE_SIZE] = {false};
    
    for (int i = 0; input[i] != '\0'; i++) {
        if (input[i] >= 'A' && input[i] <= 'Z') {
            int index = charToIndex(input[i]);
            if (!used[index]) {
                used[index] = true;
                output[size++] = input[i];
            }
        }
    }
    output[size] = '\0';
}

void stringToBitArray(const char* input, bool bitArray[]) {
    for (int i = 0; i < UNIVERSE_SIZE; i++) {
        bitArray[i] = false;
    }
    
    for (int i = 0; input[i] != '\0'; i++) {
        if (input[i] >= 'A' && input[i] <= 'Z') {
            int index = charToIndex(input[i]);
            bitArray[index] = true;
        }
    }
}

unsigned int stringToMachineWord(const char* input) {
    unsigned int result = 0;
    for (int i = 0; input[i] != '\0'; i++) {
        if (input[i] >= 'A' && input[i] <= 'Z') {
            int index = charToIndex(input[i]);
            result |= (1U << index);
        }
    }
    return result;
}

void machineWordToString(unsigned int word, char* result, int& size) {
    size = 0;
    for (int i = 0; i < UNIVERSE_SIZE; i++) {
        if ((word >> i) & 1) {
            result[size++] = indexToChar(i);
        }
    }
    result[size] = '\0';
}

unsigned int calculateWithMachineWords(unsigned int A, unsigned int B, unsigned int C, unsigned int D) {
    return A & (B | C | D);
}

void calculateWithBitArrays(const bool A[], const bool B[], const bool C[], const bool D[], bool result[]) {
    bool temp[UNIVERSE_SIZE];
    for (int i = 0; i < UNIVERSE_SIZE; i++) {
        temp[i] = B[i] || C[i] || D[i];
        result[i] = A[i] && temp[i];
    }
}

bool containsInArray(const char* arr, int size, char c) {
    for (int i = 0; i < size; i++) {
        if (arr[i] == c) return true;
    }
    return false;
}

void calculateWithArrays(const char* A, int sizeA, const char* B, int sizeB,
                        const char* C, int sizeC, const char* D, int sizeD,
                        char* result, int& resultSize) {
    resultSize = 0;
    for (int i = 0; i < sizeA; i++) {
        char current = A[i];
        if (containsInArray(B, sizeB, current) ||
            containsInArray(C, sizeC, current) ||
            containsInArray(D, sizeD, current)) {
            result[resultSize++] = current;
        }
    }
    result[resultSize] = '\0';
}

Node* createNode(char value) {
    Node* newNode = new Node;
    newNode->data = value;
    newNode->next = nullptr;
    return newNode;
}

void addToList(Node*& head, char value) {
    Node* current = head;
    while (current != nullptr) {
        if (current->data == value) return;
        current = current->next;
    }
    Node* newNode = createNode(value);
    newNode->next = head;
    head = newNode;
}

Node* arrayToList(const char* arr, int size) {
    Node* head = nullptr;
    for (int i = 0; i < size; i++) {
        addToList(head, arr[i]);
    }
    return head;
}

bool containsInList(Node* head, char value) {
    Node* current = head;
    while (current != nullptr) {
        if (current->data == value) return true;
        current = current->next;
    }
    return false;
}

Node* calculateWithLists(Node* A, Node* B, Node* C, Node* D) {
    Node* result = nullptr;
    Node* current = A;
    while (current != nullptr) {
        char value = current->data;
        if (containsInList(B, value) || containsInList(C, value) || containsInList(D, value)) {
            addToList(result, value);
        }
        current = current->next;
    }
    return result;
}

void listToArray(Node* head, char* result, int& size) {
    size = 0;
    Node* current = head;
    while (current != nullptr) {
        result[size++] = current->data;
        current = current->next;
    }
    result[size] = '\0';
}

void freeList(Node* head) {
    Node* current = head;
    while (current != nullptr) {
        Node* temp = current;
        current = current->next;
        delete temp;
    }
}

double measureTime(int repetitions, int method,
                  const char* A, int sizeA, const char* B, int sizeB,
                  const char* C, int sizeC, const char* D, int sizeD) {
    clock_t start = clock();
    
    for (int i = 0; i < repetitions; i++) {
        switch (method) {
            case 1: {
                unsigned int wA = stringToMachineWord(A);
                unsigned int wB = stringToMachineWord(B);
                unsigned int wC = stringToMachineWord(C);
                unsigned int wD = stringToMachineWord(D);
                unsigned int wE = calculateWithMachineWords(wA, wB, wC, wD);
                break;
            }
            case 2: {
                bool bitA[UNIVERSE_SIZE], bitB[UNIVERSE_SIZE], bitC[UNIVERSE_SIZE], bitD[UNIVERSE_SIZE];
                bool bitResult[UNIVERSE_SIZE];
                stringToBitArray(A, bitA);
                stringToBitArray(B, bitB);
                stringToBitArray(C, bitC);
                stringToBitArray(D, bitD);
                calculateWithBitArrays(bitA, bitB, bitC, bitD, bitResult);
                break;
            }
            case 3: {
                char result[UNIVERSE_SIZE + 1];
                int resultSize;
                calculateWithArrays(A, sizeA, B, sizeB, C, sizeC, D, sizeD, result, resultSize);
                break;
            }
            case 4: {
                Node* listA = arrayToList(A, sizeA);
                Node* listB = arrayToList(B, sizeB);
                Node* listC = arrayToList(C, sizeC);
                Node* listD = arrayToList(D, sizeD);
                Node* resultList = calculateWithLists(listA, listB, listC, listD);
                freeList(listA);
                freeList(listB);
                freeList(listC);
                freeList(listD);
                freeList(resultList);
                break;
            }
        }
    }
    
    clock_t end = clock();
    double totalSeconds = double(end - start) / CLOCKS_PER_SEC;
    return (totalSeconds / repetitions) * 1000000;
}

void printArray(const char* arr, int size) {
    if (size == 0) {
        cout << "∅";
        return;
    }
    cout << "{ ";
    for (int i = 0; i < size; i++) {
        cout << arr[i];
        if (i < size - 1) cout << ", ";
    }
    cout << " }";
}

void printMachineWord(unsigned int word) {
    char temp[UNIVERSE_SIZE + 1];
    int size;
    machineWordToString(word, temp, size);
    printArray(temp, size);
}

void runSingleTest() {
    cout << "\n=== SINGLE TEST WITH RANDOM SETS ===\n";
    
    char A[UNIVERSE_SIZE + 1], B[UNIVERSE_SIZE + 1], C[UNIVERSE_SIZE + 1], D[UNIVERSE_SIZE + 1];
    int sizeA, sizeB, sizeC, sizeD;
    
    generateRandomString(A, sizeA);
    generateRandomString(B, sizeB);
    generateRandomString(C, sizeC);
    generateRandomString(D, sizeD);
    
    cout << "Generated sets:\n";
    cout << "A = "; printArray(A, sizeA); cout << " (power: " << sizeA << ")\n";
    cout << "B = "; printArray(B, sizeB); cout << " (power: " << sizeB << ")\n";
    cout << "C = "; printArray(C, sizeC); cout << " (power: " << sizeC << ")\n";
    cout << "D = "; printArray(D, sizeD); cout << " (power: " << sizeD << ")\n";
    
    cout << "\n=== MEASURING COMPUTATION TIME (clock()) ===\n";
    
    const char* methodNames[] = {"Machine words", "Bit arrays", "Character arrays", "Linear lists"};
    int repetitions[] = {100000, 100000, 10000, 1000};
    
    for (int method = 1; method <= 4; method++) {
        double timePerOperation = measureTime(repetitions[method-1], method, A, sizeA, B, sizeB, C, sizeC, D, sizeD);
        cout << methodNames[method-1] << " (" << repetitions[method-1] << " repetitions): "
             << timePerOperation << " mks/operation\n";
    }
    
    unsigned int wE = calculateWithMachineWords(
        stringToMachineWord(A),
        stringToMachineWord(B),
        stringToMachineWord(C),
        stringToMachineWord(D)
    );
    
    cout << "\nResult E = A ∩ (B ∪ C ∪ D): ";
    printMachineWord(wE);
    cout << endl;
}

void runPerformanceTest() {
    cout << "\n=== POWER PERFORMANCE TEST ===\n";
    
    int testSizes[] = {0, 1, 5, 10, 15, 20, 26};
    int numTests = sizeof(testSizes) / sizeof(testSizes[0]);
    const char* methodNames[] = {"Mach.words", "Arr.bits", "Arr.symb.", "Line list"};
    
    cout << "Power  | ";
    for (int i = 0; i < 4; i++) {
        cout << methodNames[i] << "  | ";
    }
    cout << "\n-------|-------------|-----------|------------|------------|\n";
    
    int repetitions[] = {100000, 100000, 10000, 1000};
    
    for (int i = 0; i < numTests; i++) {
        int k = testSizes[i];
        char A[UNIVERSE_SIZE + 1], B[UNIVERSE_SIZE + 1], C[UNIVERSE_SIZE + 1], D[UNIVERSE_SIZE + 1];
        int sizeA, sizeB, sizeC, sizeD;
        
        generateRandomSubsetFixedSize(A, sizeA, k);
        generateRandomSubsetFixedSize(B, sizeB, k);
        generateRandomSubsetFixedSize(C, sizeC, k);
        generateRandomSubsetFixedSize(D, sizeD, k);
        
        cout << k << "     | ";
        
        for (int method = 1; method <= 4; method++) {
            double timePerOperation = measureTime(repetitions[method-1], method,
                                                 A, sizeA, B, sizeB, C, sizeC, D, sizeD);
            cout << timePerOperation << " | ";
        }
        cout << endl;
    }
}

void runManualInput() {
    cout << "\n=== MANUAL ENTRY OF SETS ===\n";
    
    char inputA[100], inputB[100], inputC[100], inputD[100];
    
    safeInputSet(inputA, 100, "A");
    safeInputSet(inputB, 100, "B");
    safeInputSet(inputC, 100, "C");
    safeInputSet(inputD, 100, "D");
    
    char A[UNIVERSE_SIZE + 1], B[UNIVERSE_SIZE + 1], C[UNIVERSE_SIZE + 1], D[UNIVERSE_SIZE + 1];
    int sizeA, sizeB, sizeC, sizeD;
    
    stringToCharArray(inputA, A, sizeA);
    stringToCharArray(inputB, B, sizeB);
    stringToCharArray(inputC, C, sizeC);
    stringToCharArray(inputD, D, sizeD);
    
    cout << "\nProcessed sets:\n";
    cout << "A = "; printArray(A, sizeA); cout << " (power: " << sizeA << ")\n";
    cout << "B = "; printArray(B, sizeB); cout << " (power: " << sizeB << ")\n";
    cout << "C = "; printArray(C, sizeC); cout << " (power: " << sizeC << ")\n";
    cout << "D = "; printArray(D, sizeD); cout << " (power: " << sizeD << ")\n";
    
    cout << "\n=== COMPUTATION TIME (clock()) ===\n";
    const char* methodNames[] = {"Machine words", "Bit arrays", "Character arrays", "Linear lists"};
    int repetitions[] = {100000, 100000, 10000, 1000};
    
    for (int method = 1; method <= 4; method++) {
        double timePerOperation = measureTime(repetitions[method-1], method,
                                             A, sizeA, B, sizeB, C, sizeC, D, sizeD);
        cout << methodNames[method-1] << ": " << timePerOperation << " mks/operation\n";
    }
    
    unsigned int wE = calculateWithMachineWords(
        stringToMachineWord(A),
        stringToMachineWord(B),
        stringToMachineWord(C),
        stringToMachineWord(D)
    );
    
    cout << "\nResult E = A ∩ (B ∪ C ∪ D): ";
    printMachineWord(wE);
    cout << endl;
}

int main() {
    cout << "=== TIME-BASED RANDOM SET GENERATOR ===\n\n";
    
    int seedChoice = safeInputInt("Select the generator initialization mode:\n1 - Fixed seed (for debugging)\n2 - Random seed (time(0))\n3 - Enter seed manually\nYour choice: ", 1, 3);
    
    switch (seedChoice) {
        case 1: srand(1); cout << "Used fixed seed: 1\n"; break;
        case 2: srand(time(0)); cout << "Random is used seed\n"; break;
        case 3:
            int manualSeed;
            cout << "Enter value seed: ";
            cin >> manualSeed;
            if (cin.fail()) {
                cin.clear(); cin.ignore(1000, '\n');
                cout << "Error! Default seed used.: 1\n";
                srand(1);
            } else {
                srand(manualSeed);
                cout << "Used seed: " << manualSeed << endl;
            }
            break;
    }
    
    while (true) {
        int testChoice = safeInputInt("\nSelect test type:\n1 - Single test with random sets\n2 - Power Performance Test\n3 - Manual input of sets\n4 - Exit\nYour choice: ", 1, 4);
        
        if (testChoice == 4) break;
        
        switch (testChoice) {
            case 1: runSingleTest(); break;
            case 2: runPerformanceTest(); break;
            case 3: runManualInput(); break;
        }
        
        cout << "\nClick Enter to continue...";
        cin.ignore(1000, '\n');
        cin.get();
    }
    
    cout << "Program completed.\n";
    return 0;
}
