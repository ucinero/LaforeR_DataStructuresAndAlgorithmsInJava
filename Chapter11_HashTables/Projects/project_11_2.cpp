// project_11_2.cpp

#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
using namespace std;

class DataItem {
    private:
        string sData;
    public:
        DataItem(string sd) : sData(sd) {}
        string getKey() {
            return sData;
        }
};

class HashTable {
    private:
        DataItem** hashArray;
        DataItem* nonItem;
        int arraySize;
    public:
        HashTable(int size) {
            arraySize = size;
            hashArray = new DataItem*[arraySize]();
            nonItem = new DataItem("N/A");
        }
        void displayTable() {
            cout << "Table: ";
            for (int j = 0; j < arraySize; j++) {
                if (hashArray[j] != nullptr)
                    cout << hashArray[j]->getKey() << " ";
                else
                    cout << "** ";
            }
            cout << endl;
        }
        int hashFunc(string key) {
            int hashVal = 0;

            for (int j = 0; j < key.size(); j++) {
                int letter = key[j] - 96;
                hashVal = (hashVal * 27 + letter) % arraySize;
            }
            return hashVal;
        }
        void insert(DataItem* item) {
            string key = item->getKey();
            int hashVal = hashFunc(key);
            while (hashArray[hashVal] != nullptr && hashArray[hashVal]->getKey() != "N/A") {
                ++hashVal;
                hashVal %= arraySize;
            }
            hashArray[hashVal] = item;
        }
        DataItem* Delete(string key) {
            int hashVal = hashFunc(key);
            while (hashArray[hashVal] != nullptr) {
                if (hashArray[hashVal]->getKey() == key) {
                    DataItem* temp = hashArray[hashVal];
                    hashArray[hashVal] = nonItem;
                    return temp;
                }
                ++hashVal;
                hashVal %= arraySize;
            }
            return nullptr;
        }
        DataItem* find(string key) {
            int hashVal = hashFunc(key);
            while (hashArray[hashVal] != nullptr) {
                if (hashArray[hashVal]->getKey() == key)
                    return hashArray[hashVal];
                ++hashVal;
                hashVal %= arraySize;
            }
            return nullptr;
        }
};

int main() {
    srand(static_cast<unsigned>(time(nullptr)));

    DataItem* aDataItem;
    int size, n, keysPerCell;
    string aKey;
    char choice;

    cout << "Enter size of hash table: ";
    cin >> size;
    cout << "Enter initial number of items: ";
    cin >> n;
    keysPerCell = 10;

    HashTable* theHashTable = new HashTable(size);

    for (int j = 0; j < n; j++) {
        int k = rand() % 20 + 1;
        string aKey = "";
        for (int i = 0; i < k; i++) {
            aKey += static_cast<char>(rand() % 26 + 96);
        }
        aDataItem = new DataItem(aKey);
        theHashTable->insert(aDataItem);
    }

    while (true) {
        cout << "Enter first letter of ";
        cout << "show, insert, delete or find: ";
        cin >> choice;
        
        switch(choice) {
            case 's':
                theHashTable->displayTable();
                break;
            case 'i':
                cout << "Enter key value to insert: ";
                cin >> aKey;
                aDataItem = new DataItem(aKey);
                theHashTable->insert(aDataItem);
                break;
            case 'd':
                cout << "Enter key value to delete: ";
                cin >> aKey;
                theHashTable->Delete(aKey);
                break;
            case 'f':
                cout << "Enter key value to find: ";
                cin >> aKey;
                aDataItem = theHashTable->find(aKey);
                if (aDataItem != nullptr)
                    cout << "Found " << aKey;
                else
                    cout << "Could not find " << aKey;
                break;
            default:
                cout << "Invalid entry" << endl;
        }
    }

    return 0;
}