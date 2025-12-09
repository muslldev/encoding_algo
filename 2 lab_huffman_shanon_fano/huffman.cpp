#include <iostream>
#include <string>
#include <fstream>
#include <queue>
#include <unordered_map>
#include <nlohmann/json.hpp>

using json = nlohmann::json;
using namespace std;

struct Node
{
    char ch;
    int freq;
    Node *left, *right;
};

Node *getNode(char ch, int freq, Node *left, Node *right)
{
    Node *node = new Node();

    node->ch = ch;
    node->freq = freq;
    node->left = left;
    node->right = right;

    return node;
}

struct comp
{
    bool operator()(Node *l, Node *r)
    {
        return l->freq > r->freq;
    }
};

void encode(Node *root, string str, unordered_map<char, string> &huffmanCode)
{
    if (root == nullptr)
        return;

    if (!root->left && !root->right)
    {
        huffmanCode[root->ch] = str;
    }

    encode(root->left, str + "0", huffmanCode);
    encode(root->right, str + "1", huffmanCode);
}

void decode(Node *root, int &index, string str)
{
    if (root == nullptr)
    {
        return;
    }

    if (!root->left && !root->right)
    {
        cout << root->ch;
        return;
    }

    index++;

    if (str[index] == '0')
        decode(root->left, index, str);
    else
        decode(root->right, index, str);
}

json treeToJson(Node *root)
{
    if (root == nullptr)
        return nullptr;

    json j;
    if (root->ch == '\0')
    {
        j["char"] = nullptr;
    }
    else
    {
        j["char"] = string(1, root->ch);
    }
    j["freq"] = root->freq;
    j["left"] = treeToJson(root->left);
    j["right"] = treeToJson(root->right);

    return j;
}

void buildHuffmanTree(string text)
{
    unordered_map<char, int> freq;
    for (char ch : text)
    {
        freq[ch]++;
    }

    priority_queue<Node *, vector<Node *>, comp> pq;

    for (auto pair : freq)
    {
        pq.push(getNode(pair.first, pair.second, nullptr, nullptr));
    }

    while (pq.size() != 1)
    {
        Node *left = pq.top();
        pq.pop();
        Node *right = pq.top();
        pq.pop();

        int sum = left->freq + right->freq;
        pq.push(getNode('\0', sum, left, right));
    }

    Node *root = pq.top();

    unordered_map<char, string> huffmanCode;
    encode(root, "", huffmanCode);

    cout << "\nOriginal string was :\n\n"
         << text << '\n';

    string str = "";
    for (char ch : text)
    {
        str += huffmanCode[ch];
    }

    cout << "\nEncoded string is :\n\n"
         << str << '\n';

    int index = -1;
    cout << "\nDecoded string is: " << "\n\n";

    while (index < (int)str.size() - 2)
    {
        decode(root, index, str);
    }
    cout << "\n\n";

    json jTree = treeToJson(root);
    ofstream outFile("huffman_tree.json");
    outFile << jTree.dump(4);
    outFile.close();
}

int main()
{
    ifstream inputFile("input.txt");
    string text((istreambuf_iterator<char>(inputFile)), istreambuf_iterator<char>());
    inputFile.close();

    buildHuffmanTree(text);

    return 0;
}
