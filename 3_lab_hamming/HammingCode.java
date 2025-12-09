import java.io.*;
import java.util.ArrayList;
import java.util.List;

public class HammingCode {

    // Метод для вычисления кода Хэмминга
    public static String calculateHammingCode(byte dataByte) {
        char[] hammingCode = new char[13]; // 12 бит данных + 1 общий бит четности
        String dataBits = String.format("%8s", Integer.toBinaryString(dataByte & 0xFF)).replace(' ', '0');
        int dataIndex = 0;

        // Заполняем битами данных на позиции, не являющиеся степенями двойки
        for (int i = 0; i < 12; i++) {
            if ((i + 1 & i) != 0) { // Позиции, не являющиеся степенями двойки
                hammingCode[i] = dataBits.charAt(dataIndex++);
            } else {
                hammingCode[i] = '0'; // Заглушка для битов четности
            }
        }

        // Вычисляем биты четности
        for (int parityPos : new int[]{1, 2, 4, 8}) {
            int count = 0;
            for (int i = parityPos - 1; i < 12; i += 2 * parityPos) {
                for (int j = i; j < Math.min(i + parityPos, 12); j++) {
                    if (hammingCode[j] == '1') count++;
                }
            }
            hammingCode[parityPos - 1] = (count % 2 == 0) ? '0' : '1';
        }

        // Вычисляем общий бит четности
        int totalOnes = 0;
        for (char bit : hammingCode) {
            totalOnes += (bit == '1') ? 1 : 0;
        }
        hammingCode[12] = (totalOnes % 2 == 0) ? '0' : '1';

        return new String(hammingCode);
    }

    // Метод для преобразования текста в код Хэмминга
    public static void textToHamming(String inputFile, String hammingFile) {
        try (FileInputStream fis = new FileInputStream(inputFile);
             BufferedWriter writer = new BufferedWriter(new FileWriter(hammingFile))) {

            int byteRead;
            while ((byteRead = fis.read()) != -1) {
                String hammingCode = calculateHammingCode((byte) byteRead);
                writer.write(hammingCode);
                writer.newLine();
            }
            System.out.println("Запись с кодом Хэмминга завершена.");
        } catch (IOException e) {
            System.err.println("Ошибка при обработке файлов: " + e.getMessage());
        }
    }

    // Метод для исправления кода Хэмминга
    public static String correctHammingCode(String hammingCode) {
        char[] codeArray = hammingCode.toCharArray();
        int[] parityPositions = {1, 2, 4, 8};
        int errorPos = 0;

        // Проверка битов четности
        for (int parityPos : parityPositions) {
            int count = 0;
            for (int i = parityPos - 1; i < 12; i += 2 * parityPos) {
                for (int j = i; j < Math.min(i + parityPos, 12); j++) {
                    if (codeArray[j] == '1') count++;
                }
            }
            if (count % 2 != 0) errorPos += parityPos;
        }

        // Проверка общего бита четности
        int totalOnes = 0;
        for (char bit : codeArray) {
            totalOnes += (bit == '1') ? 1 : 0;
        }
        boolean overallParityCheck = (totalOnes % 2 == 0);

        // Обработка ошибок
        if (errorPos > 0) {
            if (overallParityCheck) {
                return hammingCode + " - Двойная ошибка";
            } else {
                codeArray[errorPos - 1] = (codeArray[errorPos - 1] == '1') ? '0' : '1';
                return new String(codeArray) + " - Исправлена, позиция " + errorPos;
            }
        } else if (!overallParityCheck) {
            codeArray[12] = (codeArray[12] == '1') ? '0' : '1';
            return new String(codeArray) + " - Исправлена, позиция 13";
        }
        return hammingCode + " - Без ошибок";
    }

    // Метод для восстановления текста из кода Хэмминга
    public static void hammingToText(String hammingFile, String outputFile) {
        try (BufferedReader reader = new BufferedReader(new FileReader(hammingFile));
             FileOutputStream fos = new FileOutputStream(outputFile)) {

            List<String> summary = new ArrayList<>();
            String line;
            int lineNumber = 1;

            while ((line = reader.readLine()) != null) {
                if (line.length() != 13) {
                    System.err.println("Неверная длина кода Хэмминга в строке " + lineNumber);
                    continue;
                }

                String correctedCode = correctHammingCode(line);
                summary.add("Строка " + lineNumber + ": " + correctedCode);

                // Извлекаем данные
                StringBuilder dataBits = new StringBuilder();
                for (int i = 0; i < 12; i++) {
                    if ((i + 1 & i) != 0) { // Позиции не степени двойки
                        dataBits.append(correctedCode.charAt(i));
                    }
                }
                fos.write(Integer.parseInt(dataBits.toString(), 2));
                lineNumber++;
            }

            // Вывод сводки
            summary.forEach(System.out::println);
            System.out.println("Восстановление текста завершено.");
        } catch (IOException e) {
            System.err.println("Ошибка при обработке файлов: " + e.getMessage());
        }
    }

    public static void main(String[] args) {
    String inputFile = "input.txt";
    String hammingFile = "encoded.txt";
    String restoredFile = "output.txt";

    try (BufferedReader consoleReader = new BufferedReader(new InputStreamReader(System.in))) {
        while (true) {
            textToHamming(inputFile, hammingFile);
            System.out.println("Внесите ошибку в файл " + hammingFile + ", затем нажмите Enter...");
            consoleReader.readLine();

            hammingToText(hammingFile, restoredFile);

            System.out.println("Хотите продолжить? (y/n): ");
            String choice = consoleReader.readLine().trim();
            if (!choice.equalsIgnoreCase("y")) break;
        }
    } catch (IOException e) {
        System.err.println("Ошибка ввода-вывода: " + e.getMessage());
    }

    System.out.println("Завершение работы программы.");
}

}
