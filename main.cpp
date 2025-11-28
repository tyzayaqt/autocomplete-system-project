#include <iostream> 
#include <vector> 
#include <string> 
using namespace std;

const int alphabet = 26;

struct trieNode { 
    trieNode* children[alphabet];
     bool isEndOfWord; 
     trieNode(); 
    
    };

    class autocompleteSystem { 
        private: 
        trieNode* root; 
        int getLetter(char c); 
        void suggestWord(trieNode* node, string currPrefix, vector<string>& results);
        bool removeWord(trieNode* node, const string& key, int depth);

        public:
           autocompleteSystem(); 
           void insert(string key); 
           vector<string> getSuggestions(string prefix); 
           void remove(const string& key); 
        };

int main (){
    return 0;
}

// ------------------------------------------------- // IMPLEMENTATION OF ALL FUNCTIONS // ------------------------------------------------- // 

trieNode::trieNode() { 
    isEndOfWord = false; 
    for (int i = 0; i < alphabet; i++){
    children[i] = nullptr;
    }
 }

 autocompleteSystem::autocompleteSystem()  { 
    root = new trieNode();
 }

 int autocompleteSystem::getLetter(char c) { 
    return c - 'a'; 
}
