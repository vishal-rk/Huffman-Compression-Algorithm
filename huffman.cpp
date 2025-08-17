// huffman.cpp
// Simple file compression tool using Huffman coding
// Usage: huffman <compress|decompress> <input_file> <output_file>

#include <iostream>
#include <fstream>
#include <queue>
#include <unordered_map>
#include <vector>
#include <bitset>

using namespace std;

struct Node {
    char ch;
    int freq;
    Node *left, *right;
    Node(char c, int f) : ch(c), freq(f), left(nullptr), right(nullptr) {}
    Node(Node* l, Node* r) : ch('\0'), freq(l->freq + r->freq), left(l), right(r) {}
};

struct Compare {
    bool operator()(Node* l, Node* r) {
        return l->freq > r->freq;
    }
};

void buildCodes(Node* root, string str, unordered_map<char, string>& codes) {
    if (!root) return;
    if (!root->left && !root->right) {
        codes[root->ch] = str;
    }
    buildCodes(root->left, str + "0", codes);
    buildCodes(root->right, str + "1", codes);
}

Node* buildHuffmanTree(const unordered_map<char, int>& freq) {
    priority_queue<Node*, vector<Node*>, Compare> pq;
    for (auto& p : freq) {
        pq.push(new Node(p.first, p.second));
    }
    while (pq.size() > 1) {
        Node* l = pq.top(); pq.pop();
        Node* r = pq.top(); pq.pop();
        pq.push(new Node(l, r));
    }
    return pq.top();
}

void freeTree(Node* root) {
    if (!root) return;
    freeTree(root->left);
    freeTree(root->right);
    delete root;
}

void compress(const string& inFile, const string& outFile) {
    ifstream in(inFile, ios::binary);
    ofstream out(outFile, ios::binary);
    unordered_map<char, int> freq;
    string data((istreambuf_iterator<char>(in)), istreambuf_iterator<char>());
    for (char c : data) freq[c]++;
    Node* root = buildHuffmanTree(freq);
    unordered_map<char, string> codes;
    buildCodes(root, "", codes);
    // Write frequency table
    out << freq.size() << '\n';
    for (auto& p : freq) out << (int)p.first << ' ' << p.second << '\n';
    // Encode data
    string encoded;
    for (char c : data) encoded += codes[c];
    // Write bits as bytes
    while (encoded.size() % 8 != 0) encoded += '0';
    for (size_t i = 0; i < encoded.size(); i += 8) {
        bitset<8> b(encoded.substr(i, 8));
        out.put((char)b.to_ulong());
    }
    freeTree(root);
}

Node* readTree(ifstream& in) {
    int n; in >> n; in.get();
    unordered_map<char, int> freq;
    for (int i = 0; i < n; ++i) {
        int ch, f;
        in >> ch >> f; in.get();
        freq[(char)ch] = f;
    }
    return buildHuffmanTree(freq);
}

void decompress(const string& inFile, const string& outFile) {
    ifstream in(inFile, ios::binary);
    ofstream out(outFile, ios::binary);
    Node* root = readTree(in);
    // Read rest of file as bits
    string bits;
    char byte;
    while (in.get(byte)) {
        bitset<8> b((unsigned char)byte);
        bits += b.to_string();
    }
    // Decode bits
    Node* node = root;
    for (char bit : bits) {
        node = (bit == '0') ? node->left : node->right;
        if (!node->left && !node->right) {
            out.put(node->ch);
            node = root;
        }
    }
    freeTree(root);
}

int main(int argc, char* argv[]) {
    if (argc != 4) {
        cout << "Usage: huffman <compress|decompress> <input_file> <output_file>\n";
        return 1;
    }
    string mode = argv[1];
    if (mode == "compress") {
        compress(argv[2], argv[3]);
    } else if (mode == "decompress") {
        decompress(argv[2], argv[3]);
    } else {
        cout << "Unknown mode: " << mode << endl;
        return 1;
    }
    return 0;
}
