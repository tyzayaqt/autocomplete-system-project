#include <iostream> 
#include <vector> 
#include <string> 
#include <chrono>
#include <thread>
#include <algorithm>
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
        const int maxSuggestions = 10;
        int getLetter(char c) { return tolower(c) - 'a'; }
        void suggestWord(trieNode* node, string currPrefix, vector<string>& results);
        bool removeWord(trieNode* node, const string& key, int depth);

        public:
           autocompleteSystem(); 
           void insert(string key); 
           vector<string> getSuggestions(string prefix); 
           void remove(const string& key); 
        };

        void printBanner(); 
        void frogHopAnimation(); 
        void ripple(); 
        void printPrompt(); 
        void printColoredSuggestion(const string& word);

int main() { 
    autocompleteSystem ac;

    ac.insert("apple"); 
    ac.insert("appetizer"); 
    ac.insert("application"); 
    ac.insert("bat"); 
    ac.insert("ball"); 
    ac.insert("batman"); 
    ac.insert("battle"); 
    ac.insert("frog"); 
    ac.insert("pond");
     ac.insert("lily"); 

     printBanner();

     string input; 
     printPrompt();
      while (true) { 
        getline(cin, input); 
        if (input == "exit") break;

        if (input.rfind("delete ", 0) == 0) { 
            string word = input.substr(7); 
            ac.remove(word); 
            cout << "🐸 Deleted: " << word << endl; 
            printPrompt(); 
            continue;
            
        if (input.rfind("add ", 0) == 0) {
        string word = input.substr(4);
        ac.insert(word);
        cout << "🐸 Added: " << word << endl;
        printPrompt();
        continue;
    }

        } frogHopAnimation();
         vector<string> suggestions = ac.getSuggestions(input);
          if (suggestions.empty()) { cout << "\033[91m❌ No suggestions found in Keroppi's pond.\033[0m\n"; }
           else {
             cout << "\033[93m🐸 Keroppi suggests:\033[0m\n";
              for (string s : suggestions) printColoredSuggestion(s); 
            } printPrompt(); 
        } 
            
        cout << "\033[95mGoodbye! Keroppi waves goodbye! 🐸🌸\033[0m\n"; 
            
            return 0;
 }

// IMPLEMENTATION OF ALL FUNCTIONS // 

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
    transform(key.begin(), key.end(), key.begin(), ::tolower);
    trieNode* node = root; 
    for (char c : key) { 
        int index = getLetter(c); 
        if (!node->children[index]) 
        node->children[index] = new trieNode(); 
        node = node->children[index];
     } node->isEndOfWord = true; 
}

vector<string> autocompleteSystem::getSuggestions(string prefix) { 
    transform(prefix.begin(), prefix.end(), prefix.begin(), ::tolower);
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
    if (!node || results.size() >= maxSuggestions) return;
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

 
    void printBanner() { 
        cout << "\033[96m"; cout << R"( ⠀⠀⠀
            ⠀⣀⣤⣤⣤⣤⣀⠀⠀⠀⠀ 
        ⠀⠀⣠⣾⣿⣿⣿⣿⣿⣿⣷⣄⠀⠀ 
        ⠀⣼⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣧⠀
     🐸 ⢸⣿⣿⣿⡿⠛⠛⠛⢿⣿⣿⣿⣿⡇ Keroppi’s 
        ⢸⣿⣿⣿⣇ ⠀⠀⠀⣸⣿⣿⣿⡇ Autocomplete Pond ⠀
         ⢿⣿⣿⣿⣷⣶⣾⣿⣿⣿⣿⡿⠀ ⠀⠀
          ⠻⣿⣿⣿⣿⣿⣿⣿⣿⠟⠀⠀ )"; 
        cout << "\n🌸 Welcome to the Pond! 🌸\n";
         cout << "-------------------------------------\n"; 
         cout << "\033[0m"; 
        } 
        void frogHopAnimation() { 
            string hops[] = { "🐸.", "🐸..", "🐸...", "🐸...." }; 
            for (int i = 0; i < 4; i++) { 
                cout << "\rKeroppi hops to fetch suggestions " << hops[i];
                 cout.flush(); this_thread::sleep_for(chrono::milliseconds(250)); }
                cout << "\r \r"; } void ripple() {
                 cout << "\033[96m"; 
                 cout << "~ ~ ~ the pond ripples gently ~ ~ ~\n"; 
                 cout << "\033[0m";
                  this_thread::sleep_for(chrono::milliseconds(300)); 
                } 
                
                void printPrompt() { 
                    ripple(); cout << "\033[92m"; 
                    cout << "Keroppi says: Type a prefix (or 'delete <word>' or 'exit'): ";
                     cout << "\033[0m";
                 } 
                 
                 void printColoredSuggestion(const string& word) { 
                    string color; 
                    if (word.size() <= 4) color = "\033[92m";
                    else if (word.size() <= 7) color = "\033[93m"; 
                 else color = "\033[95m";
                   cout << color << " 🐸 " << word << "\033[0m\n"; 
                }