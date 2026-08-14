#include <iostream>
#include <string>
#include <cmath>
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

void encodeHuffman(Node *root, string str, unordered_map<char, string> &huffmanCode)
{
    if (root == nullptr)
        return;

    if (!root->left && !root->right)
    {
        huffmanCode[root->ch] = str;
    }

    encodeHuffman(root->left, str + "0", huffmanCode);
    encodeHuffman(root->right, str + "1", huffmanCode);
}

json treeToJson(Node *root, const unordered_map<char, string> &huffmanCode)
{
    json j;

    if (root && !root->left && !root->right && root->ch != '\0')
    {
        j[string(1, root->ch)] = huffmanCode.at(root->ch);
    }

    if (root->left)
    {
        json leftJson = treeToJson(root->left, huffmanCode);
        j.update(leftJson);
    }

    if (root->right)
    {
        json rightJson = treeToJson(root->right, huffmanCode);
        j.update(rightJson);
    }

    return j;
}

void writeBinaryFile(const string &bitString, const string &fileName)
{
    ofstream outputFile(fileName, ios::binary);
    char byte = 0;
    int count = 0;

    for (char bit : bitString)
    {
        byte = (byte << 1) | (bit - '0');
        count++;

        if (count == 8)
        {
            outputFile.write(&byte, 1);
            byte = 0;
            count = 0;
        }
    }

    if (count > 0)
    {
        byte = byte << (8 - count);
        outputFile.write(&byte, 1);
    }

    outputFile.close();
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
    encodeHuffman(root, "", huffmanCode);

    cout << "\nOriginal string was :\n\n"
         << text << '\n';

    string str = "";
    for (char ch : text)
    {
        str += huffmanCode[ch];
    }

    cout << "\nEncoded string is :\n\n"
         << str << '\n';

    writeBinaryFile(str, "output.txt");

    json jTree = treeToJson(root, huffmanCode);
    ofstream outFile("huffman_tree.json");
    outFile << jTree.dump(4);
    outFile.close();

    cout << "\nDecoded string written to output.txt\n";
}

struct CharacterT
{
    char c;
    int freq;
    string code;
};

void shannonFano(CharacterT *chars, int end, int start = 0, const string &branch = "", const string &fullBranch = "")
{
    string code = fullBranch + branch;

    if (start == end)
    {
        chars[start].code = code;
        return;
    }

    int sum = 0;
    for (int i = start; i <= end; i++)
        sum += chars[i].freq;

    sum /= 2;
    int i, sum2 = chars[start].freq;

    for (i = start + 1; abs(sum - (sum2 + chars[i].freq)) < abs(sum - sum2) && i < end; i++)
        sum2 += chars[i].freq;

    shannonFano(chars, i - 1, start, "0", code);
    shannonFano(chars, end, i, "1", code);
}

void saveTreeToJson(CharacterT *chars, int size, const string &filename)
{
    json j;

    for (int i = 0; i < size; i++)
    {
        j[string(1, chars[i].c)] = chars[i].code;
    }

    ofstream file(filename);
    file << j.dump(4);
    file.close();
}

string encodingShannonFano(const string &text, CharacterT *chars, int size)
{
    string encoded;
    for (char c : text)
    {
        for (int i = 0; i < size; i++)
        {
            if (chars[i].c == c)
            {
                encoded += chars[i].code;
                break;
            }
        }
    }
    return encoded;
}

void buildShannonFanoTree(string text)
{
    CharacterT *chars = new CharacterT[text.length()];
    int size = 0;

    for (int i = 0; i < text.length(); i++)
    {
        int j = 0;

        while (j < size && chars[j].c != text[i])
            j++;

        if (j == size)
        {
            chars[size].c = text[i];
            chars[size++].freq = 1;
        }
        else
            chars[j].freq++;
    }

    sort(chars, chars + size, [](CharacterT &a, CharacterT &b)
         { return a.freq > b.freq; });

    shannonFano(chars, size - 1);

    saveTreeToJson(chars, size, "shannon_fano_tree.json");

    string encoded = encodingShannonFano(text, chars, size);
    cout << "Encoded string: \n\n"
         << encoded << '\n';

    writeBinaryFile(encoded, "output.txt");

    delete[] chars;
}

int main()
{
    ifstream inputFile("input.txt");
    if (!inputFile)
    {
        cout << "Could not open input file!" << endl;
        return 1;
    }

    string text((istreambuf_iterator<char>(inputFile)), istreambuf_iterator<char>());
    inputFile.close();

    int choice;
    cout << "Choose the algorithm:\n";
    cout << "1. Huffman Encoding\n";
    cout << "2. Shannon-Fano Encoding\n";
    cin >> choice;

    switch (choice)
    {
    case 1:
        buildHuffmanTree(text);
        break;
    case 2:
        buildShannonFanoTree(text);
        break;
    default:
        cout << "Invalid choice!" << endl;
    }

    return 0;
}
