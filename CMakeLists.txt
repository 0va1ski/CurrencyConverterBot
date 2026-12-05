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

#Добавляем поддиректорию с библиотекой tgbot-cpp
add_subdirectory(external/tgbot-cpp)

#Поиск необходимых библиотек
find_package(CURL REQUIRED)
find_package(nlohmann_json CONFIG REQUIRED)

#Создаем исполняемый файл из исходного кода
add_executable(CurrencyConverterBot
    src/main.cpp
)

#Подключение библиотек к нашему проекту
target_link_libraries(CurrencyConverterBot PRIVATE 
    TgBot::TgBot
    CURL::libcurl
    nlohmann_json::nlohmann_json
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
