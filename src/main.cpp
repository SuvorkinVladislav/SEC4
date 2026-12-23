#include "replacer.hpp"
#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <exception>

using namespace std;

namespace fs = filesystem;

string readFile(const fs::path& path) {
    ifstream input(path, ios::binary);

    if (!input) {
        throw runtime_error("Не удалось открыть файл: " + path.string());
    }

    string text;
    char symbol;
    while (input.get(symbol)) {
        text += symbol;
    }

    if (input.bad()) {
        throw runtime_error("Ошибка чтения файла: " + path.string());
    }
    return text;
}

void writeFile(const fs::path& path, const string& text) {
    ofstream output(path, ios::binary);

    if (!output) {
        throw runtime_error("Не удалось открыть файл для записи: " + path.string());
    }

    output << text;
    output.close();

    if (!output) {
        throw runtime_error("Ошибка записи файла: " + path.string());
    }
}

void usage() {
    std::cout << "Использование: cmake_repo_replacer <входной_файл> <файл_правил> <выходной_файл>" << endl;
}

int main(int argc, char *argv[]) {
    if (argc != 4) {
        usage();
        return 1;
    }
    try {
        // Создаём переменную, которая хранит путь к обрабатываемому файлу.
        // fs::path — тип для хранения пути;
        const fs::path inputPath = argv[1];
        const fs::path rulesPath = argv[2];
        const fs::path outputPath = argv[3];

        // Читаем правила и преобразуем их в таблицу замен.
        const string rulesText = readFile(rulesPath);
        const Rules rules = rdRules(rulesText);

        // Читаем исходный CMake-файл и обрабатываем его текст.
        const string inputText = readFile(inputPath);
        const RewriteResult result = rewrite(inputText, rules);

        // Сохраняем обработанный текст в выходной файл.
        writeFile(outputPath, result.text);

        cout << "Найдено Git-репозиториев: " << result.found << '\n'
             << "Выполнено замен: " << result.replaced << '\n'
             << "Уже допустимы: " << result.already_allowed << '\n'
             << "Предупреждений: " << result.warnings.size() << '\n';

        for (const auto& warning : result.warnings) {
            cerr << warning << '\n';
        }

        if (!result.warnings.empty()) {
            return 2;
        }

        return 0;

        return 0;
    } catch (const exception& error) {
        // what() — метод исключения, который предоставляет его текстовое описание.
        // cerr — стандартный поток для сообщений об ошибках.
        cerr << "Ошибка: " << error.what() << endl;
        return 1;
    }
}
