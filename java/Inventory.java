// Inventory Management System (Java)
// A console program to add, view, search, update and delete stock items.
// Items are saved to inventory.csv so they are still there next time.
//
// Build:  javac Inventory.java
// Run:    java Inventory

import java.io.BufferedReader;
import java.io.FileReader;
import java.io.FileWriter;
import java.io.IOException;
import java.io.PrintWriter;
import java.util.ArrayList;
import java.util.List;
import java.util.Locale;
import java.util.Scanner;

public class Inventory {

    private static final String DATA_FILE = "inventory.csv";
    private static final int LOW_STOCK_LIMIT = 5;

    /** One product in stock. */
    static class Item {
        final int id;
        String name;
        int quantity;
        double price;

        Item(int id, String name, int quantity, double price) {
            this.id = id;
            this.name = name;
            this.quantity = quantity;
            this.price = price;
        }
    }

    private final List<Item> items = new ArrayList<>();
    private final Scanner in = new Scanner(System.in);
    private int nextId = 1;

    public static void main(String[] args) {
        Locale.setDefault(Locale.US); // always use "." for decimals
        Inventory inventory = new Inventory();
        inventory.load();
        inventory.run();
    }

    private void run() {
        while (true) {
            System.out.println();
            System.out.println("===== Inventory Management System =====");
            System.out.println("1) Add item");
            System.out.println("2) View all items");
            System.out.println("3) Search by name");
            System.out.println("4) Stock in / stock out");
            System.out.println("5) Change price");
            System.out.println("6) Delete item");
            System.out.println("7) Low-stock report");
            System.out.println("8) Total stock value");
            System.out.println("0) Exit");
            int choice = readInt("Choose an option: ", 0);
            System.out.println();

            switch (choice) {
                case 1: addItem(); break;
                case 2: listItems(); break;
                case 3: searchItems(); break;
                case 4: updateQuantity(); break;
                case 5: updatePrice(); break;
                case 6: deleteItem(); break;
                case 7: lowStockReport(); break;
                case 8: totalValue(); break;
                case 0:
                    save();
                    System.out.println("Saved. Goodbye!");
                    return;
                default:
                    System.out.println("Please choose a number from the menu.");
            }
        }
    }

    // ---------- input helpers ----------

    private String nextLine() {
        if (!in.hasNextLine()) { // input ended (Ctrl+Z / Ctrl+D, or a piped file)
            System.out.println();
            System.out.println("Input ended. Goodbye!");
            save();
            System.exit(0);
        }
        return in.nextLine().trim();
    }

    private int readInt(String prompt, int minValue) {
        while (true) {
            System.out.print(prompt);
            try {
                int value = Integer.parseInt(nextLine());
                if (value >= minValue) return value;
            } catch (NumberFormatException ignored) {
                // fall through to the message below
            }
            System.out.println("  Please enter a whole number of at least " + minValue + ".");
        }
    }

    private double readPrice(String prompt) {
        while (true) {
            System.out.print(prompt);
            try {
                double value = Double.parseDouble(nextLine());
                if (value >= 0) return value;
            } catch (NumberFormatException ignored) {
                // fall through to the message below
            }
            System.out.println("  Please enter a price of 0 or more.");
        }
    }

    private String readName(String prompt) {
        while (true) {
            System.out.print(prompt);
            String line = nextLine();
            if (!line.isEmpty() && !line.contains(",")) return line;
            System.out.println("  Please enter a name (commas are not allowed).");
        }
    }

    // ---------- file storage ----------

    private void load() {
        try (BufferedReader reader = new BufferedReader(new FileReader(DATA_FILE))) {
            String line;
            while ((line = reader.readLine()) != null) {
                String[] parts = line.split(",");
                if (parts.length != 4) continue;
                Item item = new Item(Integer.parseInt(parts[0]), parts[1],
                        Integer.parseInt(parts[2]), Double.parseDouble(parts[3]));
                items.add(item);
                nextId = Math.max(nextId, item.id + 1);
            }
        } catch (IOException e) {
            // first run: no file yet
        }
    }

    private void save() {
        try (PrintWriter writer = new PrintWriter(new FileWriter(DATA_FILE))) {
            for (Item item : items) {
                writer.printf("%d,%s,%d,%.2f%n", item.id, item.name, item.quantity, item.price);
            }
        } catch (IOException e) {
            System.out.println("Could not save " + DATA_FILE + ": " + e.getMessage());
        }
    }

    // ---------- display ----------

    private static void printHeader() {
        System.out.printf("%-5s%-24s%8s%12s%n", "ID", "Name", "Qty", "Price");
        System.out.println(repeat('-', 49));
    }

    private static void printRow(Item item) {
        String name = item.name.length() > 23 ? item.name.substring(0, 23) : item.name;
        System.out.printf("%-5d%-24s%8d%12.2f%n", item.id, name, item.quantity, item.price);
    }

    private static String repeat(char c, int count) {
        StringBuilder sb = new StringBuilder();
        for (int i = 0; i < count; i++) sb.append(c);
        return sb.toString();
    }

    private Item findById(int id) {
        for (Item item : items) {
            if (item.id == id) return item;
        }
        return null;
    }

    // ---------- menu actions ----------

    private void addItem() {
        String name = readName("Item name: ");
        int quantity = readInt("Quantity: ", 0);
        double price = readPrice("Price per unit: ");
        Item item = new Item(nextId++, name, quantity, price);
        items.add(item);
        save();
        System.out.println("Added \"" + item.name + "\" with ID " + item.id + ".");
    }

    private void listItems() {
        if (items.isEmpty()) {
            System.out.println("The inventory is empty.");
            return;
        }
        printHeader();
        for (Item item : items) printRow(item);
    }

    private void searchItems() {
        String query = readName("Search for: ").toLowerCase();
        boolean found = false;
        for (Item item : items) {
            if (item.name.toLowerCase().contains(query)) {
                if (!found) printHeader();
                printRow(item);
                found = true;
            }
        }
        if (!found) System.out.println("No items match \"" + query + "\".");
    }

    private void updateQuantity() {
        Item item = findById(readInt("Item ID: ", 1));
        if (item == null) {
            System.out.println("No item with that ID.");
            return;
        }
        System.out.println("Current quantity of " + item.name + ": " + item.quantity);
        System.out.println("1) Stock in   2) Stock out");
        int choice = readInt("Choose: ", 1);
        int amount = readInt("How many? ", 1);
        if (choice == 1) {
            item.quantity += amount;
        } else if (choice == 2) {
            if (amount > item.quantity) {
                System.out.println("Only " + item.quantity + " in stock. Nothing changed.");
                return;
            }
            item.quantity -= amount;
        } else {
            System.out.println("Unknown option. Nothing changed.");
            return;
        }
        save();
        System.out.println("New quantity: " + item.quantity);
    }

    private void updatePrice() {
        Item item = findById(readInt("Item ID: ", 1));
        if (item == null) {
            System.out.println("No item with that ID.");
            return;
        }
        item.price = readPrice("New price for " + item.name + ": ");
        save();
        System.out.println("Price updated.");
    }

    private void deleteItem() {
        int id = readInt("Item ID to delete: ", 1);
        Item item = findById(id);
        if (item == null) {
            System.out.println("No item with that ID.");
            return;
        }
        items.remove(item);
        save();
        System.out.println("Deleted \"" + item.name + "\".");
    }

    private void lowStockReport() {
        boolean found = false;
        for (Item item : items) {
            if (item.quantity <= LOW_STOCK_LIMIT) {
                if (!found) {
                    System.out.println("Items with " + LOW_STOCK_LIMIT + " or fewer in stock:");
                    printHeader();
                }
                printRow(item);
                found = true;
            }
        }
        if (!found) System.out.println("Every item has more than " + LOW_STOCK_LIMIT + " in stock.");
    }

    private void totalValue() {
        double total = 0;
        int units = 0;
        for (Item item : items) {
            total += item.quantity * item.price;
            units += item.quantity;
        }
        System.out.println(items.size() + " items, " + units + " units in stock.");
        System.out.printf("Total stock value: %.2f%n", total);
    }
}
