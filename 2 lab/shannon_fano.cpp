#include <iostream>
#include <string>
#include <cmath>
#include <cstdio>
#include <fstream>
#include <nlohmann/json.hpp>

using json = nlohmann::json;
using namespace std;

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
        j.push_back({{"character", string(1, chars[i].c)},
                     {"frequency", chars[i].freq},
                     {"code", chars[i].code}});
    }

    ofstream file(filename);
    file << j.dump(4);
    file.close();
}

string encoding(const string &text, CharacterT *chars, int size)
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

string decoding(const string &encoded, const json &j)
{
    string decoded;
    string currentCode;
    for (char bit : encoded)
    {
        currentCode += bit;
        for (const auto &entry : j)
        {
            if (entry["code"] == currentCode)
            {
                decoded += entry["character"].get<string>()[0];
                currentCode = "";
                break;
            }
        }
    }
    return decoded;
}

int main()
{
    ifstream inputFile("input.txt");
    if (!inputFile)
    {
        cout << "Could not open input file!" << endl;
        return 1;
    }

    string s((istreambuf_iterator<char>(inputFile)), istreambuf_iterator<char>());
    inputFile.close();

    cout << "\nOriginal string was : \n\n"
         << s << '\n'
         << endl;

    CharacterT *chars = new CharacterT[s.length()];
    int size = 0;

    for (int i = 0; i < s.length(); i++)
    {
        int j = 0;

        while (j < size && chars[j].c != s[i])
            j++;

        if (j == size)
        {
            chars[size].c = s[i];
            chars[size++].freq = 1;
        }
        else
            chars[j].freq++;
    }

    bool isSorted = false;
    while (!isSorted)
    {
        isSorted = true;

        for (int i = 0; i < size - 1; i++)
        {
            if (chars[i].freq < chars[i + 1].freq)
            {
                CharacterT tmp = chars[i];
                chars[i] = chars[i + 1];
                chars[i + 1] = tmp;
                isSorted = false;
            }
        }
    }

    shannonFano(chars, size - 1);

    saveTreeToJson(chars, size, "shannon_fano_tree.json");

    string encoded = encoding(s, chars, size);
    cout << "Encoded string: \n\n"
         << encoded << '\n'
         << endl;

    ifstream jsonFile("shannon_fano_tree.json");
    json j;
    jsonFile >> j;
    jsonFile.close();

    string decoded = decoding(encoded, j);
    cout << "Decoded string: \n\n"
         << decoded << '\n'
         << endl;

    delete[] chars;
}
