// project_11_3.cpp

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
        const string& getKey() const {
            return sData;
        }
};

class HashTable {
    private:
        DataItem** hashArray;
        DataItem* nonItem;
        int arraySize;
    private:
        int string_to_int(const string& str) {
            int num = 0;
            int dec = 1;
            for (int i = str.size() - 1; i >= 0; i--) {
                num += (str[i] - '0') * dec;
                dec *= 10;
            }
            return num;
        }
    public:
        HashTable(int size) {
            arraySize = size;
            hashArray = new DataItem*[arraySize]();
            nonItem = new DataItem("N/A");
        }
        ~HashTable() {
            for (int i = 0; i < arraySize; i++)
                if (hashArray[i] != nullptr && hashArray[i] != nonItem)
                    delete hashArray[i];
            delete nonItem;
            delete[] hashArray;
        }
        void displayTable() const {
            cout << "Table: ";
            for (int j = 0; j < arraySize; j++) {
                if (hashArray[j] != nullptr)
                    cout << hashArray[j]->getKey() << " ";
                else
                    cout << "** ";
            }
            cout << endl;
        }
        int hashFunc(const string& key) {
            int groupLen = to_string(arraySize).size();
            string group = "";
            int hashVal = 0;

            for (char c : key) {
                if (c >= '0' && c <= '9')
                    group += c;
                if ((int)group.size() == groupLen) {
                    hashVal += string_to_int(group);
                    hashVal %= arraySize;
                    group.clear();
                }
            }
            if (!group.empty()) {
                hashVal += string_to_int(group);
                hashVal %= arraySize;
            }
            return hashVal;
        }
        void insert(DataItem* item) {
            int steps = 0;
            string key = item->getKey();
            int hashVal = hashFunc(key);
            while (hashArray[hashVal] != nullptr && hashArray[hashVal]->getKey() != "N/A") {
                ++hashVal;
                hashVal %= arraySize;
                ++steps;
                if (steps == arraySize)
                    return;
            }
            hashArray[hashVal] = item;
        }
        DataItem* Delete(string key) {
            int steps = 0;
            int hashVal = hashFunc(key);
            while (hashArray[hashVal] != nullptr) {
                if (hashArray[hashVal]->getKey() == key) {
                    DataItem* temp = hashArray[hashVal];
                    hashArray[hashVal] = nonItem;
                    return temp;
                }
                ++hashVal;
                hashVal %= arraySize;
                steps++;
                if (steps == arraySize)
                    return nullptr;
            }
            return nullptr;
        }
        DataItem* find(string key) {
            int steps = 0;
            int hashVal = hashFunc(key);
            while (hashArray[hashVal] != nullptr) {
                if (hashArray[hashVal]->getKey() == key)
                    return hashArray[hashVal];
                ++hashVal;
                hashVal %= arraySize;
                steps++;
                if (steps == arraySize)
                    return nullptr;
            }
            return nullptr;
        }
};

int main() {
    srand(static_cast<unsigned>(time(nullptr)));

    DataItem* aDataItem;
    int size, n;
    char choice;
    string aKey;

    cout << "Enter size of hash table: ";
    cin >> size;
    cout << "Enter initial number of items: ";
    cin >> n;

    HashTable* theHashTable = new HashTable(size);

    for (int j = 0; j < n; j++) {
        string aKey = "";
        int k = rand() % 10 + 1;
        for (int i = 0; i < k; i++)
            aKey += ('0' + rand() % 10);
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
}