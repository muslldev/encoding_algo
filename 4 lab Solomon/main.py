import random
from reedsolo import RSCodec, ReedSolomonError


# Преобразование текстового файла в бинарный
def text_to_binary(file_path):
    with open(file_path, 'r', encoding='utf-8') as f:
        text = f.read()
    binary_data = ''.join(format(ord(char), '08b') for char in text)
    return binary_data


# Запись бинарных данных в файл
def binary_to_text(binary_data, output_file):
    byte_data = [binary_data[i:i + 8] for i in range(0, len(binary_data), 8)]
    decoded_text = ''.join(chr(int(byte, 2)) for byte in byte_data)
    with open(output_file, 'w', encoding='utf-8') as f:
        f.write(decoded_text)


# Разбиение бинарных данных на блоки
def split_into_blocks(binary_data, block_size):
    return [binary_data[i:i + block_size] for i in range(0, len(binary_data), block_size)]


# Кодирование данных с использованием Рида-Соломона
def encode_data(binary_data, n, k):
    rsc = RSCodec(n - k)
    byte_blocks = split_into_blocks(binary_data, 8)  # Разбиваем бинарные данные на байты
    encoded_blocks = []
    for block in byte_blocks:
        encoded_data = rsc.encode(block.encode('utf-8'))  # Кодируем каждый блок
        encoded_blocks.append(encoded_data)
    return encoded_blocks


# Внесение ошибок в закодированные данные
def introduce_errors(encoded_blocks, num_errors):
    corrupted_blocks = []
    error_indices = []

    for block in encoded_blocks:
        block = bytearray(block)  # Преобразуем в изменяемый тип
        indices = []  # Индексы внесенных ошибок в текущий блок
        for _ in range(num_errors):
            index = random.randint(0, len(block) - 1)
            block[index] ^= 0xFF  # Инвертируем байт, чтобы создать ошибку
            indices.append(index)
        corrupted_blocks.append(bytes(block))
        error_indices.append(indices)  # Запоминаем ошибки для каждого блока

    return corrupted_blocks, error_indices


# Декодирование данных
def decode_data(corrupted_blocks, n, k):
    rsc = RSCodec(n - k)
    restored_data = []
    for block in corrupted_blocks:
        try:
            decoded_tuple = rsc.decode(block)
            decoded_data = decoded_tuple[0]  # Извлекаем декодированные данные
            restored_data.append(decoded_data.decode('utf-8'))
        except ReedSolomonError as e:
            print(f"Ошибка декодирования: {e}")
            return None
    return ''.join(restored_data)


# Основная функция
def main():
    # Параметры кода Рида-Соломона (например, n=255, k=223)
    n = 50
    k = 25

    # Шаг 1: Преобразование файла input.txt в бинарный вид
    binary_data = text_to_binary('input.txt')
    print("Исходные бинарные данные:", binary_data)

    # Шаг 2: Кодирование данных с использованием Рида-Соломона и запись в encoded.txt
    encoded_blocks = encode_data(binary_data, n, k)
    with open('encoded.txt', 'wb') as f:
        for block in encoded_blocks:
            f.write(block)
    print("Данные закодированы и сохранены в 'encoded.txt'.")

    # Шаг 3: Внесение ошибок
    choice = input("Хотите внести ошибки в данные? (y/n): ")
    if choice.lower() == 'y':
        num_errors = int(input("Сколько ошибок внести?: "))
        corrupted_blocks, error_indices = introduce_errors(encoded_blocks, num_errors)
        print(f"Ошибки внесены в закодированные данные. ({num_errors} ошибок)")

        # Вывод ошибок и их позиций
        for block_num, indices in enumerate(error_indices):
            if indices:
                print(f"Ошибки в блоке {block_num + 1}: Индексы {indices}")
    else:
        corrupted_blocks = encoded_blocks

    # Шаг 4: Декодирование и запись результата в decoded.txt
    choice = input("Хотите декодировать данные? (y/n): ")
    if choice.lower() == 'y':
        restored_text = decode_data(corrupted_blocks, n, k)
        if restored_text:
            binary_to_text(restored_text, 'decoded.txt')
            print("Данные декодированы и сохранены в 'decoded.txt'.")
        else:
            print("Не удалось декодировать данные.")
    else:
        print("Декодирование пропущено.")


if __name__ == "__main__":
    main()