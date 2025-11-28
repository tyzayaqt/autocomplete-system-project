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
    autocompleteSystem ac;
    ac.insert("test");

    vector<string> suggestions = ac.getSuggestions("tes");

    if (!suggestions.empty()) {
        cout << "Insert Works. Here's your suggestions mama: \n";
        for (const string &s : suggestions)
        cout << s << endl;
    }
        else {
            cout << "Insert might not work." << endl;
}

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

void autocompleteSystem::insert(string key) { 
    trieNode* node = root; 
    for (char c : key) { 
        int index = getLetter(c); 
        if (!node->children[index]) 
        node->children[index] = new trieNode(); 
        node = node->children[index];
     } node->isEndOfWord = true; 
}

vector<string> autocompleteSystem::getSuggestions(string prefix) { 
    trieNode* node = root; 
    vector<string> results; 
    for (char c : prefix) { 
        int index = getLetter(c); 
        if (!node->children[index]) 
        return results; 
        node = node->children[index]; 
    }
suggestWord(node, prefix, results); 
return results; 
}

void autocompleteSystem::suggestWord(trieNode* node, string currPrefix, vector<string>& results) { 
    if (!node) return; 
    if (node->isEndOfWord) 
    results.push_back(currPrefix); 
    for (int i = 0; i < alphabet; i++) 
    if (node->children[i]) 
    suggestWord(node->children[i], currPrefix + char('a' + i), results); 
}

void autocompleteSystem::remove(const string& key) { 
    removeWord(root, key, 0); 
} 


bool autocompleteSystem::removeWord(trieNode* node, const string& key, int depth) { 
    if (!node) return false; 
    if (depth == key.size()) { 
        if (!node->isEndOfWord) 
        return false; node->isEndOfWord = false; 
        for (int i = 0; i < alphabet; i++) 
        if (node->children[i]) return false; 
        return true; 
    } 
    int index = getLetter(key[depth]); 
    if (!node->children[index]) {
    return false; 
    }
    bool shouldDeleteChild = removeWord(node->children[index], key, depth + 1);

     if (shouldDeleteChild) { delete node->children[index]; 
        node->children[index] = nullptr; 
        if (!node->isEndOfWord) { 
            for (int i = 0; i < alphabet; i++) 
            if (node->children[i]) 
            return false; 
            return true; } 
        } 
        return false; 
    }