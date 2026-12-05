#include <iostream>
#include <fstream>   //Чтение содержимого файлов (.env)
#include <string>
#include <optional>  //Использование std::optional для безопасного доступа к значениям
#include <stdexcept> //Обработка исключений
#include <variant>   //Использование std::variant для хранения различных типов данных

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


//Создание меню
TgBot::InlineKeyboardMarkup::Ptr createMainMenu() {
    //Создаем объект inline клавиатуры
    TgBot::InlineKeyboardMarkup::Ptr keyboard(new TgBot::InlineKeyboardMarkup);

    //Создаем кнопку для получения текущего курса валют
    TgBot::InlineKeyboardButton::Ptr ratesButton(new TgBot::InlineKeyboardButton);
    ratesButton->text = "Курсы валют";
    ratesButton->callbackData = "rates";
    //Добавляем кнопку в клавиатуру
    keyboard->inlineKeyboard.push_back({ ratesButton });

    //Создаем кнопку для конвертации валюты
    TgBot::InlineKeyboardButton::Ptr convertButton(new TgBot::InlineKeyboardButton);
    convertButton->text = "Конвертировать валюту";
    convertButton->callbackData = "convert";
    //Добавляем кнопку в клавиатуру
    keyboard->inlineKeyboard.push_back({ convertButton });

    //Создаем кнопку помощи
    TgBot::InlineKeyboardButton::Ptr helpButton(new TgBot::InlineKeyboardButton);
    helpButton->text = "Помощь";
    helpButton->callbackData = "help";
    //Добавляем кнопку в клавиатуру
    keyboard->inlineKeyboard.push_back({ helpButton });

    return keyboard;
}

//Создание кнопки назад для возврата в главное меню
TgBot::InlineKeyboardMarkup::Ptr createBackButton() {
    TgBot::InlineKeyboardMarkup::Ptr keyboard(new TgBot::InlineKeyboardMarkup);

    TgBot::InlineKeyboardButton::Ptr backButton(new TgBot::InlineKeyboardButton);
    backButton->text = "Назад в главное меню";
    backButton->callbackData = "back";
    keyboard->inlineKeyboard.push_back({ backButton });

    return keyboard;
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

        //Обработчик всех входящих сообщений
        bot.getEvents().onAnyMessage([&bot](TgBot::Message::Ptr message) {
            //Проверяем, что сообщение не пустое и содержит текст
            if (!message->text.has_value()) {
                return;
            }
            //Получаем текст сообщения
            string command = message->text.value();
            //Учитываем возможные аргументы команд
            const size_t spacePosition = command.find(' ');
            if (spacePosition != string::npos) {
                command = command.substr(0, spacePosition);
            }
            
            //Убираем имя бота из команды, если оно указано (например, /start@CurrencyConverterBot)
            const size_t atPosition = command.find('@');
            if (atPosition != string::npos) {
                command = command.substr(0, atPosition);
            }

            

            //Обрабатываем команду /start
            if (command == "/start") {
                //Создаем меню с кнопками для ответа пользователю
                TgBot::InlineKeyboardMarkup::Ptr keyboard = createMainMenu();
                bot.getApi().sendMessage(message->chat->id, 
                    "Привет! Я CurrencyConverterBot.\n"
                    "Используй кнопки, чтобы узнать текущий курс валют или конвертировать валюту.\n\n",
                    nullptr,
                    nullptr,
                    keyboard
                );
            }
            //Обрабатываем команду /help
            else if (command == "/help") {
                bot.getApi().sendMessage(message->chat->id, 
                    "Доступные команды и кнопки:\n\n"
                    "/start - начать работу с ботом\n"
                    "/help - получить помощь\n\n"
                    "Курсы валют - нажмите, чтобы узнать текущий курс валюты\n"
                    "Конвертировать валюту - нажмите, чтобы конвертировать валюту\n"
                    "Помощь - справка по командам\n"
                );
            }
            //Обработка неизвестных команд
            else {
                bot.getApi().sendMessage(message->chat->id, 
                    "Неизвестная команда. Используй /help, чтобы узнать мои команды."
                );
            }

        });

        //Обработчик нажатий на кнопки inline-клавиатуры
        bot.getEvents().onCallbackQuery([&bot](TgBot::CallbackQuery::Ptr query) {
            //Проверка наличия сообщений
            if (!query->message) {
                bot.getApi().answerCallbackQuery(query->id, "Ошибка: сообщение не найдено.");
                return;
            }

            //Получаем данные, связанные с нажатой кнопкой
            const string callbackData = query->data.value_or(""); 

            //Получение обычного сообщения из MaybeInaccessibleMessage
            auto message = get_if<TgBot::Message::Ptr>(&query->message->value);
            //Проверка доступности сообщения
            if (message == nullptr || !(*message)->chat) {
                bot.getApi().answerCallbackQuery(query->id, "Ошибка: сообщение недоступно.");
                return;
            }

            //Получение идентификатор сообщения и чата
            const auto messageId = (*message)->messageId;
            const auto chatId = (*message)->chat->id;

            //Создаем кнопку Назад для возврата в главное меню
            TgBot::InlineKeyboardMarkup::Ptr backButton = createBackButton();

            //Обработка нажатия кнопки "Курсы валют"
            if (callbackData == "rates") {
                bot.getApi().editMessageText(
                    "Скоро здесь буду курсы валют!\n",
                    chatId,
                    messageId,
                    "",
                    "",
                    nullptr,
                    backButton
                );
            }
            //Обработка нажатия кнопки "Конвертировать валюту"
            else if (callbackData == "convert") {
                bot.getApi().editMessageText(
                    "Скоро здесь будет возможность конвертировать валюту!\n",
                    chatId,
                    messageId,
                    "",
                    "",
                    nullptr,
                    backButton
                );
            }
            //Обработка нажатия кнопки "Помощь"
            else if (callbackData == "help") {
                bot.getApi().editMessageText(
                    "Доступные команды и кнопки:\n\n"
                    "/start - начать работу с ботом\n"
                    "/help - получить помощь\n\n"
                    "Курсы валют - нажмите, чтобы узнать текущий курс валюты\n"
                    "Конвертировать валюту - нажмите, чтобы конвертировать валюту\n"
                    "Помощь - справка по командам\n",
                    chatId,
                    messageId,
                    "",
                    "",
                    nullptr,
                    backButton
                );
            }
            //Обработка нажатия кнопки "Назад в главное меню"
            else if (callbackData == "back") {
                //Создаем главное меню с кнопками для ответа пользователю
                TgBot::InlineKeyboardMarkup::Ptr mainMenu = createMainMenu();
                bot.getApi().editMessageText(
                    "Вы вернулись в главное меню.\n"
                    "Используй кнопки, чтобы узнать текущий курс валют или конвертировать валюту.\n\n",
                    chatId,
                    messageId,
                    "",
                    "",
                    nullptr,
                    mainMenu
                );
            }

            //Уведомляем Telegram, что запрос обработан
            bot.getApi().answerCallbackQuery(query->id);
        });

        cout << "Bot is running. Press Ctrl+C to stop.\n";

        //Получение обновлений от Telegram и обработка сообщений
        TgBot::TgLongPoll longPoll(bot);
        while (true) {
            longPoll.start();
        }
    }
    catch (const exception& e) {
        cerr << "\nError: " << e.what() << "\n";
        return 1;
    }

    return 0;
}
