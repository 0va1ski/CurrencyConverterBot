#include <iostream>
#include <string>
using namespace std;

//Точка входа в программу
int main() {
    //Название проекта
    const string projectName = "CurrencyConverterBot";
    cout << "Project Name: " << projectName << "\n";
    cout << "Language: C++20\n";
    cout << "Status: Initialized!\n";

    cout << "Supported fiat currencies: \n USD, EUR, GBP, JPY\n";
    cout << "Supported cryptocurrencies: \n BTC, ETH, SOL\n";

    cout << "Enviroment is ready! \n";
    return 0;
}
