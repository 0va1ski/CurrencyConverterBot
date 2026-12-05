#include <iostream>
#include <fstream>   //Чтение содержимого файлов (.env)
#include <string>
#include <optional>  //Использование std::optional для безопасного доступа к значениям
#include <stdexcept> //Обработка исключений 

#include <tgbot/tgbot.h>
using namespace std;


//Удаление пробелов и табуляции в начале и конце строки
string trim(const string& str) {
    const string whitespace = " \t\r\n";
    const size_t start = str.find_first_not_of(whitespace);
    if (start == string::npos) {
        return ""; //Строка состоит только из пробелов и табуляции
    }
    const size_t end = str.find_last_not_of(whitespace);
    return str.substr(start, end - start + 1);
}


//Чтение токена Telegram-бота из файла .env
string loadBotToken() {
    ifstream envFile(".env");
    if (!envFile.is_open()) {
        throw runtime_error("Cannot open .env file!");
    }
    string line;

    while (getline(envFile, line)) {
        line = trim(line);
        //Пропускаем пустые строки и комментарии
        if (line.empty() || line[0] == '#') {
            continue;
        }
        //Ищем знак равенства
        const size_t separator = line.find('=');
        if (separator == string::npos) {
            continue;
        }

        //Получаем название переменной и ее значение
        const string key = trim(line.substr(0, separator));
        const string value = trim(line.substr(separator + 1));

        //Ищем токен бота
        if (key == "BOT_TOKEN" && !value.empty()) {
            return value;
        }
    }

    throw runtime_error("BOT_TOKEN was not found in .env!");
}


//Точка входа в программу
int main() {
    try{
        cout << "CurrencyConverterBot\n";
        cout << "Loading configuration...\n";

        //Получение токена Telegram-бота из файла .env
        const string token = loadBotToken();
        cout << "Configuration loaded successfully!\n";

        //Создание экземпляра бота
        TgBot::Bot bot(token);
        cout << "Connecting to Telegram API...\n";

        //Отправляем getMe запрос для проверки подключения к Telegram API и выводим информацию о боте
        const TgBot::User::Ptr me = bot.getApi().getMe();
        //Выводим информацию о боте
        cout << "Connected to Telegram API as @" << me->username.value_or("unknown") << "\n";
        cout << "Bot name: " << me->firstName << "\n";
        cout << "Telegram API is working!\n";
    }
    catch (const exception& e) {
        cerr << "\nError: " << e.what() << "\n";
        return 1;
    }

    return 0;
}
