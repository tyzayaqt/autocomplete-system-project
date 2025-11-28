#include <iostream> 
#include <vector> 
#include <string> 
using namespace std;

const int alphabet = 26;

struct TrieNode { 
    TrieNode* children[alphabet]];
     bool isEndOfWord; 
     TrieNode(); 
    
    };

    class AutocompleteSystem { 
        private: 
        TrieNode* root; 
        int getLetter(char c); 
        void suggestWord(TrieNode* node, string currPrefix, vector<string>& results);
        bool removeWord(TrieNode* node, const string& key, int depth);

        public:
           AutocompleteSystem(); 
           void insert(string key); 
           vector<string> getSuggestions(string prefix); 
           void remove(const string& key); 
        };

int main (){
    return 0;
}