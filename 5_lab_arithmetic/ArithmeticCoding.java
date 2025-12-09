import java.io.*;
import java.math.BigDecimal;
import java.math.MathContext;
import java.util.HashMap;
import java.util.Map;
import java.util.TreeMap;

public class ArithmeticCoding {
    private final Map<Character, BigDecimal> probabilities;
    private final Map<Character, Range> cumulativeProbabilities;

    private static class Range {
        BigDecimal low, high;

        Range(BigDecimal low, BigDecimal high) {
            this.low = low;
            this.high = high;
        }
    }

    public ArithmeticCoding(String message) {
        probabilities = calculateProbabilities(message);
        cumulativeProbabilities = calculateCumulativeProbabilities(probabilities);

        System.out.println("Symbol probabilities:");
        probabilities.forEach((symbol, probability) -> 
            System.out.printf("'%c': %.4f%n", symbol, probability));
    }

    private Map<Character, BigDecimal> calculateProbabilities(String message) {
        Map<Character, Integer> symbolCounts = new HashMap<>();
        for (char c : message.toCharArray()) {
            symbolCounts.put(c, symbolCounts.getOrDefault(c, 0) + 1);
        }

        BigDecimal totalCount = BigDecimal.valueOf(message.length());
        Map<Character, BigDecimal> probabilities = new HashMap<>();
        symbolCounts.forEach((symbol, count) -> 
            probabilities.put(symbol, BigDecimal.valueOf(count).divide(totalCount, MathContext.DECIMAL128)));
        return probabilities;
    }

    private Map<Character, Range> calculateCumulativeProbabilities(Map<Character, BigDecimal> probabilities) {
        Map<Character, Range> cumulative = new TreeMap<>(); // TreeMap for sorted order
        BigDecimal cumulativeSum = BigDecimal.ZERO;

        for (Map.Entry<Character, BigDecimal> entry : probabilities.entrySet()) {
            BigDecimal probability = entry.getValue();
            cumulative.put(entry.getKey(), new Range(cumulativeSum, cumulativeSum.add(probability)));
            cumulativeSum = cumulativeSum.add(probability);
        }
        return cumulative;
    }

    public BigDecimal encode(String message) {
        BigDecimal low = BigDecimal.ZERO;
        BigDecimal high = BigDecimal.ONE;

        for (char symbol : message.toCharArray()) {
            Range range = cumulativeProbabilities.get(symbol);
            BigDecimal rangeWidth = high.subtract(low);
            high = low.add(rangeWidth.multiply(range.high));
            low = low.add(rangeWidth.multiply(range.low));
        }
        return low.add(high).divide(BigDecimal.valueOf(2), MathContext.DECIMAL128);
    }

    public String decode(BigDecimal encodedValue, int messageLength) {
        StringBuilder decodedMessage = new StringBuilder();

        for (int i = 0; i < messageLength; i++) {
            for (Map.Entry<Character, Range> entry : cumulativeProbabilities.entrySet()) {
                Range range = entry.getValue();
                if (encodedValue.compareTo(range.low) >= 0 && encodedValue.compareTo(range.high) < 0) {
                    decodedMessage.append(entry.getKey());
                    BigDecimal rangeWidth = range.high.subtract(range.low);
                    encodedValue = encodedValue.subtract(range.low).divide(rangeWidth, MathContext.DECIMAL128);
                    break;
                }
            }
        }
        return decodedMessage.toString();
    }

    public static String readMessageFromFile(String filePath) throws IOException {
        BufferedReader reader = new BufferedReader(new FileReader(filePath));
        StringBuilder message = new StringBuilder();
        String line;
        while ((line = reader.readLine()) != null) {
            message.append(line);
        }
        reader.close();
        return message.toString().trim();
    }

    public static void main(String[] args) {
        try {
            String filePath = "input.txt"; // Change to your file path
            String message = readMessageFromFile(filePath);

            ArithmeticCoding arithmeticCoder = new ArithmeticCoding(message);

            // Encoding
            BigDecimal encodedValue = arithmeticCoder.encode(message);
            System.out.println("\nEncoded Value: " + encodedValue);

            // Decoding
            String decodedMessage = arithmeticCoder.decode(encodedValue, message.length());
            System.out.println("Decoded Message: " + decodedMessage);

        } catch (IOException e) {
            e.printStackTrace();
        }
    }
}