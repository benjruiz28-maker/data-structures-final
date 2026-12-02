#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

struct Product
{
    int id;
    string name;
    double price;
    int quantity;
};

class ProductCatalog
{
private:
    Product* items;
    int size;
    int capacity;

    void resize()
    {
        int newCapacity = capacity * 2;
        Product* newItems = new Product[newCapacity];

        for (int i = 0; i < size; i++)
        {
            newItems[i] = items[i];
        }

        delete[] items;
        items = newItems;

        cout << "[Capacity Full -> Resizing dynamic array from "
            << capacity << " to " << newCapacity << "]" << endl;

        capacity = newCapacity;
    }

public:
    ProductCatalog()
    {
        capacity = 4;
        size = 0;
        items = new Product[capacity];
    }

    ProductCatalog(const ProductCatalog&) = delete;
    ProductCatalog& operator=(const ProductCatalog&) = delete;

    ~ProductCatalog()
    {
        delete[] items;
    }

    int getCapacity() const
    {
        return capacity;
    }

    void insertSorted(Product p)
    {
        if (size == capacity)
        {
            resize();
        }

        int position = size - 1;

        while (position >= 0 && items[position].id > p.id)
        {
            items[position + 1] = items[position];
            position--;
        }

        items[position + 1] = p;
        size++;

        cout << fixed << setprecision(2);
        cout << "Inserted: [" << p.id << "] " << p.name
            << " ($" << p.price << ") - Qty: " << p.quantity << endl;
    }

    int binarySearchById(int id) const
    {
        int low = 0;
        int high = size - 1;

        while (low <= high)
        {
            int mid = (low + high) / 2;

            if (items[mid].id == id)
            {
                return mid;
            }
            else if (items[mid].id < id)
            {
                low = mid + 1;
            }
            else
            {
                high = mid - 1;
            }
        }

        return -1;
    }

    int linearSearchByName(string name) const
    {
        for (int i = 0; i < size; i++)
        {
            if (items[i].name == name)
            {
                return i;
            }
        }

        return -1;
    }

    void display() const
    {
        cout << fixed << setprecision(2);
        for (int i = 0; i < size; i++)
        {
            cout << "ID: " << items[i].id << " | " << items[i].name
                << " | $" << items[i].price
                << " | Qty: " << items[i].quantity << endl;
        }
    }

    Product getProduct(int index) const
    {
        return items[index];
    }
};

int main()
{
    ProductCatalog catalog;

    cout << "--- Initializing Catalog (Capacity: " << catalog.getCapacity() << ") ---" << endl;

    catalog.insertSorted({ 105, "USB-C Cable", 12.50, 30 });
    catalog.insertSorted({ 101, "Wireless Mouse", 25.00, 15 });
    catalog.insertSorted({ 110, "Mechanical Keyboard", 65.00, 8 });
    catalog.insertSorted({ 103, "HDMI Adapter", 14.00, 20 });
    catalog.insertSorted({ 108, "Laptop Stand", 32.00, 12 });

    cout << endl << "Sorted Catalog:" << endl;
    catalog.display();
    cout << endl;

    cout << fixed << setprecision(2);

    int index = catalog.binarySearchById(108);
    if (index != -1)
    {
        Product p = catalog.getProduct(index);
        cout << "Binary Search for ID 108 -> Found at index " << index
            << ": " << p.name << " ($" << p.price << ")" << endl;
    }
    else
    {
        cout << "Binary Search for ID 108 -> Product not found (-1)." << endl;
    }

    index = catalog.linearSearchByName("HDMI Adapter");
    if (index != -1)
    {
        Product p = catalog.getProduct(index);
        cout << "Linear Search for \"HDMI Adapter\" -> Found at index " << index
            << ": ID " << p.id << " ($" << p.price << ")" << endl;
    }
    else
    {
        cout << "Linear Search for \"HDMI Adapter\" -> Product not found (-1)." << endl;
    }

    index = catalog.binarySearchById(999);
    if (index != -1)
    {
        Product p = catalog.getProduct(index);
        cout << "Binary Search for ID 999 -> Found at index " << index
            << ": " << p.name << " ($" << p.price << ")" << endl;
    }
    else
    {
        cout << "Binary Search for ID 999 -> Product not found (-1)." << endl;
    }

    return 0;
}
