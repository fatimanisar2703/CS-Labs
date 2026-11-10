
#include <iostream>
#include <string>
#include <sstream>
#include <cctype>
using namespace std;

class Node {
public:
    string word;
    int frequency;
    Node* left;
    Node* right;

    Node(string w) {
        word = w;
        frequency = 1;
        left = nullptr;
        right = nullptr;
    }
};

class BST {
private:
    Node* root;
    int totalWords;
    int uniqueWords;
    int maxFrequency;

    string toLowerCase(string word) {
        for (int i = 0; i < word.length(); i++) {
            word[i] = tolower(word[i]);
        }
        return word;
    }

    Node* insert(Node* current, string word) {
        if (current == nullptr) {
            uniqueWords++;
            return new Node(word);
        }

        if (word == current->word) {
            current->frequency++;
        }
        else if (word < current->word) {
            current->left = insert(current->left, word);
        }
        else {
            current->right = insert(current->right, word);
        }

        return current;
    }

    void displayAlphabetical(Node* current) {
        if (current == nullptr)
            return;

        displayAlphabetical(current->left);

        cout << current->word << " : "
             << current->frequency << endl;

        displayAlphabetical(current->right);
    }

    void findMaxFrequency(Node* current) {
        if (current == nullptr)
            return;

        findMaxFrequency(current->left);

        if (current->frequency > maxFrequency) {
            maxFrequency = current->frequency;
        }

        findMaxFrequency(current->right);
    }

    void displayByFrequency(Node* current, int frequency) {
        if (current == nullptr)
            return;

        displayByFrequency(current->left, frequency);

        if (current->frequency == frequency) {
            cout << current->word << " : "
                 << current->frequency << endl;
        }

        displayByFrequency(current->right, frequency);
    }

    void displayAllByFrequency() {
        for (int i = maxFrequency; i >= 1; i--) {
            displayByFrequency(root, i);
        }
    }

    void displayMostFrequent(Node* current) {
        if (current == nullptr)
            return;

        displayMostFrequent(current->left);

        if (current->frequency == maxFrequency) {
            cout << current->word << endl;
        }

        displayMostFrequent(current->right);
    }

public:
    BST() {
        root = nullptr;
        totalWords = 0;
        uniqueWords = 0;
        maxFrequency = 0;
    }

    void insertWord(string word) {
        word = toLowerCase(word);
        root = insert(root, word);
        totalWords++;
    }

    void parseParagraph(string paragraph) {
        stringstream ss(paragraph);
        string word;

        while (ss >> word) {
            while (word.length() > 0 &&
                   ispunct(word[word.length() - 1])) {
                word.pop_back();
            }

            while (word.length() > 0 &&
                   ispunct(word[0])) {
                word.erase(0, 1);
            }

            if (word.length() > 0) {
                insertWord(word);
            }
        }
    }

    void displayAlphabetical() {
        cout << "\nWords in Alphabetical Order:\n";
        displayAlphabetical(root);
    }

    void displayByFrequency() {
        maxFrequency = 0;
        findMaxFrequency(root);

        cout << "\nWords Sorted by Frequency:\n";
        displayAllByFrequency();
    }

    void findMostFrequentWord() {
        maxFrequency = 0;
        findMaxFrequency(root);

        cout << "\nMost Frequent Word(s):\n";
        displayMostFrequent(root);

        cout << "Frequency: " << maxFrequency << endl;
    }

    void displaySummary() {
        cout << "\nSummary:\n";
        cout << "Total Unique Words: " << uniqueWords << endl;
        cout << "Total Word Count: " << totalWords << endl;
    }
};

int main() {
    BST tree;

    string paragraph =
        "The quick brown fox jumps over the lazy dog. "
        "The fox is quick and smart.";

    tree.parseParagraph(paragraph);

    tree.displayAlphabetical();
    tree.displayByFrequency();
    tree.findMostFrequentWord();
    tree.displaySummary();

    return 0;
}
