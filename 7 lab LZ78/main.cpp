#include <iostream>
#include <fstream>
#include <unordered_map>
#include <vector>
#include <string>

struct CompressedData
{
    int index;
    char character;
};

// Функция для сжатия данных с помощью LZ78
std::vector<CompressedData> lz78_compress(const std::string &data)
{
    std::unordered_map<std::string, int> dictionary;
    std::vector<CompressedData> compressed_data;
    std::string buffer;
    int dict_size = 1;

    for (char c : data)
    {
        std::string combined = buffer + c;

        if (dictionary.find(combined) == dictionary.end())
        {
            dictionary[combined] = dict_size++;
            int index = buffer.empty() ? 0 : dictionary[buffer];
            compressed_data.push_back({index, c});
            buffer.clear();
        }
        else
        {
            buffer = combined;
        }
    }

    // Обработка оставшегося буфера
    if (!buffer.empty())
    {
        int index = dictionary[buffer];
        compressed_data.push_back({index, '\0'});
    }

    return compressed_data;
}

// Функция для декомпрессии данных с помощью LZ78
std::string lz78_decompress(const std::vector<CompressedData> &compressed_data)
{
    std::unordered_map<int, std::string> dictionary;
    std::string decompressed_data;
    int dict_size = 1;

    for (const auto &item : compressed_data)
    {
        std::string entry;

        if (item.index == 0)
        {
            entry = std::string(1, item.character);
        }
        else
        {
            entry = dictionary[item.index] + item.character;
        }

        decompressed_data += entry;
        dictionary[dict_size++] = entry;
    }

    return decompressed_data;
}

// Функция для записи сжатых данных в файл
void write_compressed_file(const std::string &file_path, const std::vector<CompressedData> &compressed_data)
{
    std::ofstream file(file_path, std::ios::binary);

    for (const auto &item : compressed_data)
    {
        file.write(reinterpret_cast<const char *>(&item.index), sizeof(item.index));
        file.write(&item.character, sizeof(item.character));
    }
}

// Функция для чтения сжатых данных из файла
std::vector<CompressedData> read_compressed_file(const std::string &file_path)
{
    std::vector<CompressedData> compressed_data;
    std::ifstream file(file_path, std::ios::binary);

    while (file.peek() != EOF)
    {
        CompressedData item;
        file.read(reinterpret_cast<char *>(&item.index), sizeof(item.index));
        file.read(&item.character, sizeof(item.character));
        compressed_data.push_back(item);
    }

    return compressed_data;
}

int main()
{
    // Пример использования
    std::ifstream input_file("input.txt", std::ios::binary);
    std::string data((std::istreambuf_iterator<char>(input_file)), std::istreambuf_iterator<char>());

    // Сжатие данных
    auto compressed_data = lz78_compress(data);

    // Запись сжатых данных в файл
    write_compressed_file("compressed.lz78", compressed_data);

    // Чтение сжатых данных из файла
    auto loaded_compressed_data = read_compressed_file("compressed.lz78");

    // Декомпрессия данных
    std::string decompressed_data = lz78_decompress(loaded_compressed_data);

    // Запись декомпрессированных данных в файл
    std::ofstream output_file("output.txt", std::ios::binary);
    output_file << decompressed_data;

    return 0;
}
