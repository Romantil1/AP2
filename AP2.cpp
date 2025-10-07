#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

struct Product {
    string name;
    int price;
};

bool compareByName(const Product& a, const Product& b) {
    return a.name < b.name;
}

int main()
{
    system("chcp 1251 > nul");

    vector<Product> products;
    ifstream file("products.txt");
    string line;
    while (getline(file, line)) {
        size_t comma = line.find(',');
        if (comma != string::npos) {
            string name = line.substr(0, comma);
            int price = stoi(line.substr(comma + 1));
            products.push_back({ name, price });
        }
    }
    file.close();

    int choice;
    while (true) {
        cout << "Меню:\n1. Линейный поиск\n2. Бинарный поиск\n0. Выход\nВыбор: ";
        cin >> choice;
        if (choice == 0) break;

        string target;
        cout << "Название товара: ";
        cin >> target;

        if (choice == 1) { 
            int steps = 0;
            bool found = false;
            for (const auto& p : products) {
                ++steps;
                if (p.name == target) {
                    cout << "Цена: " << p.price << ". Шаги: " << steps << endl;
                    found = true;
                    break;
                }
            }
            if (!found) cout << "Не найдено. Шаги: " << steps << endl;
        }






        else if (choice == 2) {
            sort(products.begin(), products.end(), compareByName);
            int left = 0, right = products.size() - 1, steps = 0;
            bool found = false;
            while (left <= right) {
                ++steps;
                int mid = left + (right - left) / 2;
                if (products[mid].name == target) {
                    cout << "Цена: " << products[mid].price << ". Шаги: " << steps << endl;
                    found = true;
                    break;
                }
                else if (products[mid].name < target) {
                    left = mid + 1;
                }
                else {
                    right = mid - 1;
                }
            }
            if (!found) cout << "Не найдено. Шаги: " << steps << endl;
        }
    }
    return 0;
}