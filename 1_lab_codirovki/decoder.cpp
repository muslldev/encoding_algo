#include <iostream>
#include <fstream>
#include <iconv.h>
#include <cstring>
#include <cerrno>
#include <vector>
#include <uchardet/uchardet.h>

std::string detectEncoding(const std::string &input)
{
    uchardet_t ud = uchardet_new();
    if (uchardet_handle_data(ud, input.data(), input.size()) != 0)
    {
        std::cerr << "Ошибка при определении кодировки" << std::endl;
        uchardet_delete(ud);
        return "";
    }
    uchardet_data_end(ud);
    const char *detectedCharset = uchardet_get_charset(ud);
    std::string encoding(detectedCharset);
    uchardet_delete(ud);
    return encoding;
}

std::string convertEncoding(const std::string &input, const char *fromEncoding, const char *toEncoding)
{
    iconv_t cd = iconv_open(toEncoding, fromEncoding);
    if (cd == (iconv_t)-1)
    {
        std::cerr << "Ошибка при открытии конвертера: " << strerror(errno) << std::endl;
        return "";
    }
    size_t inBytesLeft = input.size();
    size_t outBytesLeft = inBytesLeft * 4;
    std::vector<char> outputBuffer(outBytesLeft);
    char *inBuffer = const_cast<char *>(input.data());
    char *outBuffer = outputBuffer.data();
    size_t result = iconv(cd, &inBuffer, &inBytesLeft, &outBuffer, &outBytesLeft);
    if (result == (size_t)-1)
    {
        std::cerr << "Ошибка при конвертации: " << strerror(errno) << std::endl;
        return "";
    }
    std::string output(outputBuffer.data(), outputBuffer.size() - outBytesLeft);
    iconv_close(cd);
    return output;
}

std::string readFile(const std::string &filePath)
{
    std::ifstream file(filePath, std::ios::binary);
    if (!file.is_open())
    {
        std::cerr << "Не удалось открыть файл для чтения: " << filePath << std::endl;
        return "";
    }
    std::string content((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());
    file.close();
    return content;
}

void writeFile(const std::string &filePath, const std::string &data)
{
    std::ofstream file(filePath, std::ios::binary);
    if (!file.is_open())
    {
        std::cerr << "Не удалось открыть файл для записи: " << filePath << std::endl;
        return;
    }

    file.write(data.c_str(), data.size());
    file.close();
}

void convertFile(const std::string &inputFile, const std::string &outputFile, const char *toEncoding)
{
    std::string inputData = readFile(inputFile);
    if (inputData.empty())
    {
        std::cerr << "Ошибка чтения файла" << std::endl;
        return;
    }

    std::string fromEncoding = detectEncoding(inputData);
    if (fromEncoding.empty())
    {
        std::cerr << "Не удалось определить кодировку файла" << std::endl;
        return;
    }

    std::cout << "Определенная кодировка файла: " << fromEncoding << std::endl;

    std::string convertedData = convertEncoding(inputData, fromEncoding.c_str(), toEncoding);
    if (convertedData.empty())
    {
        std::cerr << "Ошибка конвертации данных" << std::endl;
        return;
    }

    writeFile(outputFile, convertedData);
    std::cout << "Файл успешно преобразован в кодировку " << toEncoding << " и записан: " << outputFile << std::endl;
}

int main()
{
    std::string inputData = readFile("output.txt");

    std::string fromEncoding = detectEncoding(inputData);
    if (fromEncoding.empty())
    {
        std::cerr << "Ошибка: Не удалось определить кодировку файла" << std::endl;
        return 1;
    }

    std::cout << "Определенная кодировка файла: " << fromEncoding << std::endl;
    std::cout << "В какую кодировку хотите преобразовать?" << std::endl;
    std::cout << "1 - ISO-8859-5" << std::endl;
    std::cout << "2 - CP1251" << std::endl;
    std::cout << "3 - CP866" << std::endl;
    std::cout << "4 - Macintosh" << std::endl;
    const char *toEncoding = nullptr;
    int select;
    std::cin >> select;
    switch (select)
    {
    case 1:
        toEncoding = "ISO-8859-5";
        break;
    case 2:
        toEncoding = "WINDOWS-1251";
        break;
    case 3:
        toEncoding = "IBM866";
        break;
    case 4:
        toEncoding = "MAC-CYRILLIC";
        break;
    default:
        std::cerr << "Неверный выбор!" << std::endl;
        return 1;
    }
    const std::string inputFile = "8859-5input.txt";
    const std::string outputFile = "output.txt";

    convertFile(inputFile, outputFile, toEncoding);

    return 0;
}