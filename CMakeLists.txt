#Указываем минимальную версию CMake
cmake_minimum_required(VERSION 3.20)

#Объявление проекта и его версии
project(CurrencyConverterBot
    VERSION 1.0.0
    LANGUAGES CXX
)

#Используем стандарт C++20
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

#Создаем исполняемый файл из исходного кода
add_executable(CurrencyConverterBot
    src/main.cpp
)

#Добавляем поддиректорию с библиотекой tgbot-cpp
add_subdirectory(external/tgbot-cpp)

#Подключение библиотеки tgbot-cpp к нашему проекту
target_link_libraries(CurrencyConverterBot PRIVATE 
    TgBot::TgBot
)

#Папка с заголовочными файлами
target_include_directories(CurrencyConverterBot PRIVATE
    ${PROJECT_SOURCE_DIR}/include
)

#Включение дополнительных предупреждений компилятора для MinGW
if(MINGW)
    target_compile_options(CurrencyConverterBot PRIVATE
        -Wall
        -Wextra
        -Wpedantic
    )
endif()
