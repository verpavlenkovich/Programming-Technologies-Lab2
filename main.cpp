
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <stdexcept>
#include <cctype>

#ifdef _WIN32
#include <windows.h>
#endif

#include "ROUTE.h"
#include "RouteCollection.h"

int readInt(const std::string& prompt) {
    std::cout << prompt;

    std::string line;

    if (!std::getline(std::cin, line))
        throw std::runtime_error("Ввод завершён.");

    std::istringstream converter(line);

    int value;
    char extra;

    if (!(converter >> value) || (converter >> extra))
        throw std::invalid_argument(
            "Введите одно целое число."
        );

    return value;
}

std::string readText(const std::string& prompt) {
    std::cout << prompt;

    std::string value;

    if (!std::getline(std::cin, value))
        throw std::runtime_error("Ввод завершён.");

    if (value.empty())
        throw std::invalid_argument(
            "Строка не должна быть пустой."
        );

    return value;
}

int readPosition(int minValue, int maxValue) {
    int value = readInt(
        "Позиция (нумерация с 1): "
    );

    if (value < minValue || value > maxValue)
        throw std::out_of_range(
            "Такой позиции нет."
        );

    return value - 1;
}

ROUTE inputRoute() {
    ROUTE route;

    if (!(std::cin >> route))
        throw std::runtime_error(
            "Не удалось прочитать данные маршрута."
        );

    return route;
}

void inputEight(RouteCollection& routes) {
    RouteCollection initial(8);

    std::cout << "\nВВОД ВОСЬМИ МАРШРУТОВ\n";

    for (int i = 0; i < 8;) {
        std::cout << "\nМаршрут "
                  << i + 1 << " из 8\n";

        try {
            ROUTE route = inputRoute();
            initial.addSorted(route);
            ++i;
        }
        catch (const std::invalid_argument& e) {
            std::cout << "Ошибка: "
                      << e.what()
                      << " Повторите ввод записи.\n";
        }
    }

    routes = initial;

    std::cout
        << "Восемь маршрутов введены "
        << "и отсортированы по номерам.\n";
}

void addRoute(
    RouteCollection& routes,
    bool choosePosition) {

    int position = -1;

    if (choosePosition) {
        if (routes.getCount() == 0) {
            position = readPosition(1, 1);
        }
        else {
            std::cout
                << "Нужно сохранить порядок номеров маршрутов.\n";

            routes.print(std::cout);

            position = readPosition(
                1, routes.getCount() + 1
            );
        }
    }

    ROUTE route = inputRoute();

    if (choosePosition)
        routes.insertAt(position, route);
    else
        routes.addSorted(route);

    std::cout << "Маршрут добавлен.\n";
}

void editRoute(RouteCollection& routes) {
    if (routes.getCount() == 0)
        throw std::underflow_error(
            "Нет маршрутов для редактирования."
        );

    routes.print(std::cout);

    int position = readPosition(
        1, routes.getCount()
    );

    std::cout
        << "Введите новые данные маршрута.\n";

    ROUTE changed = inputRoute();

    routes.set(position, changed);

    std::cout
        << "Маршрут изменён, "
        << "порядок по номерам сохранён.\n";
}

void deleteRoute(RouteCollection& routes) {
    if (routes.getCount() == 0)
        throw std::underflow_error(
            "Нет маршрутов для удаления."
        );

    routes.print(std::cout);

    int position = readPosition(
        1, routes.getCount()
    );

    routes.remove(position);

    std::cout << "Маршрут удалён.\n";
}

void searchRoutes(const RouteCollection& routes) {
    std::string point = readText(
        "Введите название пункта: "
    );

    if (!routes.findByPoint(point, std::cout)) {
        std::cout
            << "Маршрутов с таким начальным "
            << "или конечным пунктом нет.\n";
    }
}

bool hasTwoDigitNumber(const std::string& line) {
    std::istringstream stream(line);
    std::string word;

    while (stream >> word) {
        for (std::size_t i = 0; i < word.size();) {

            if (!std::isdigit(
                    static_cast<unsigned char>(word[i]))) {
                ++i;
                continue;
            }

            std::size_t begin = i;

            while (i < word.size() &&
                   std::isdigit(
                       static_cast<unsigned char>(word[i]))) {
                ++i;
            }

            std::size_t length = i - begin;

            bool leftBoundary = begin == 0 ||
                !std::isalnum(
                    static_cast<unsigned char>(
                        word[begin - 1]
                    )
                );

            bool rightBoundary = i == word.size() ||
                !std::isalnum(
                    static_cast<unsigned char>(
                        word[i]
                    )
                );

            if (length == 2 &&
                leftBoundary &&
                rightBoundary) {

                return true;
            }
        }
    }

    return false;
}

void processTextFile() {
    std::string filename = readText(
        "Путь к текстовому файлу: "
    );

    std::ifstream file(filename.c_str());

    if (!file)
        throw std::runtime_error(
            "Не удалось открыть файл для чтения."
        );

    std::string line;

    int total = 0;
    int accepted = 0;

    std::cout
        << "\nСТРОКИ БЕЗ ДВУЗНАЧНЫХ ЧИСЕЛ\n";

    while (std::getline(file, line)) {
        ++total;

        if (!hasTwoDigitNumber(line)) {
            std::cout << line << '\n';
            ++accepted;
        }
    }

    if (file.bad())
        throw std::runtime_error(
            "Произошла ошибка чтения файла."
        );

    if (accepted == 0)
        std::cout << "Подходящих строк нет.\n";

    std::cout
        << "Прочитано строк: " << total
        << ". Выведено строк: " << accepted
        << ".\n";
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    try {
        RouteCollection routes;

        while (true) {
            try {
                std::cout
                    << "\nГЛАВНОЕ МЕНЮ\n"
                    << "1. Ввести восемь исходных маршрутов\n"
                    << "2. Показать все маршруты\n"
                    << "3. Найти маршруты по пункту\n"
                    << "4. Добавить маршрут с сортировкой\n"
                    << "5. Вставить маршрут на выбранную позицию\n"
                    << "6. Изменить маршрут\n"
                    << "7. Удалить маршрут\n"
                    << "8. Обработать текстовый файл\n"
                    << "9. Показать независимую копию массива\n"
                    << "0. Выход\n";

                int command = readInt(
                    "Выберите действие: "
                );

                switch (command) {
                    case 0:
                        return 0;

                    case 1:
                        inputEight(routes);
                        break;

                    case 2:
                        routes.print(std::cout);
                        break;

                    case 3:
                        searchRoutes(routes);
                        break;

                    case 4:
                        addRoute(routes, false);
                        break;

                    case 5:
                        addRoute(routes, true);
                        break;

                    case 6:
                        editRoute(routes);
                        break;

                    case 7:
                        deleteRoute(routes);
                        break;

                    case 8:
                        processTextFile();
                        break;

                    case 9: {
                        RouteCollection copy(routes);

                        std::cout
                            << "НЕЗАВИСИМАЯ КОПИЯ\n";

                        copy.print(std::cout);
                        break;
                    }

                    default:
                        throw std::invalid_argument(
                            "Неизвестная команда меню."
                        );
                }
            }
            catch (const std::exception& e) {
                std::cout
                    << "Ошибка: "
                    << e.what()
                    << '\n';

                if (std::cin.eof())
                    break;
            }
        }
    }
    catch (const std::exception& e) {
        std::cerr
            << "Критическая ошибка: "
            << e.what()
            << '\n';

        return 1;
    }

    return 0;
}