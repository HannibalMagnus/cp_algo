#include <iostream>
#include <cstring>

using namespace std;

const int alphabet_size = 26;

// Trie node
struct trie {
    trie* child[alphabet_size];
    // endOfWord is true if the node represents
    // end of a word
    bool endOfWord;
};
 
// Function will return the new node(initialized to NULLs)
trie* createNode()
{
    trie* temp = new trie();
    temp->endOfWord = false;
    for (int i = 0; i < alphabet_size; i++) {
        // initially assign null to the all child
        temp->child[i] = NULL;
    }
    return temp;
}

trie* root = createNode();

/*function will insert the string in a trie recursively*/
void insertRecursively(trie* itr, string str, int i)
{
    if (i < str.length()) {
        int index = str[i] - 'a';
        if (itr->child[index] == NULL) {
 
            // Insert a new node
            itr->child[index] = createNode();
        }
        // Recursive call for insertion of a string
        insertRecursively(itr->child[index], str, i + 1);
    }
    else {
        // Make the endOfWord true which represents
        // the end of string
        itr->endOfWord = true;
    }
}
// Function call to insert a string
void insert(trie* itr, string str)
{
    // Function call with necessary arguments
    insertRecursively(itr, str, 0);
}
 
// Function to search the string in a trie recursively
int searchRecursively(trie* itr, char str[], int i, int len) {
    // When a string or any character of a string is not found
    if (itr == NULL)
        return 0;
 
    // Condition of finding string successfully
    if (itr->endOfWord == true && i == len) {
        // Return true when endOfWord
        // of last node containes true
        return 1;
    }
 
    if (str[i] == '?') {
        //iterate over all sons
        int found = 0;
        for (int j = 0; j < alphabet_size; j++) found += searchRecursively(itr->child[j], str, i + 1, len);
        return found;
    } else {
        int index = str[i] - 'a';
        // Recursive call and return value of function call stack
        return searchRecursively(itr->child[index], str, i + 1, len);
    }
}

string strSearchRecursively(trie* itr, char str[], int i, int len) {
    // When a string or any character of a string is not found
    if (itr == NULL)
        return "";
 
    // Condition of finding string successfully
    if (itr->endOfWord == true && i == len) {
        // Return true when endOfWord
        // of last node containes true
        return "";
    }
 
    if (str[i] == '?') {
        //iterate over all sons
        for (int j = 0; j < alphabet_size; j++) if (searchRecursively(itr->child[j], str, i + 1, len)) return (char)(j + 'a') + strSearchRecursively(itr->child[j], str, i + 1, len);
    } else {
        int index = str[i] - 'a';
        // Recursive call and return value of function call stack
        return str[i] + strSearchRecursively(itr->child[index], str, i + 1, len);
    }
}
 
// Function call to search the string
int search(trie* root, string str)
{
    char arr[str.length()];
    strcpy(arr, str.c_str());
    //strings found
    return searchRecursively(root, arr, 0, str.length());
}

// Function call to search the string
string strSearch(trie* root, string str)
{
    char arr[str.length()];
    strcpy(arr, str.c_str());
    //string found
    return strSearchRecursively(root, arr, 0, str.length());
}

int main() {
    int n;
    scanf("%d", &n);
    for (int i = 0; i < n; i++) {
        //adding strings to trie root
        string s;
        cin >> s;
        insert(root, s);
    }
    int q;
    scanf("%d", &q);
    //answering questions
    while (q--) {
        string s;
        cin >> s;
        int x = search(root, s);
        if (x == 1) cout << strSearch(root, s) << "\n";
        else printf("%d\n", x);
    }
}