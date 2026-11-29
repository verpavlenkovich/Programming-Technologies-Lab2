
#include "RouteCollection.h"

#include <windows.h>
#include <climits>
#include <iostream>
#include <stdexcept>
#include <string>

static std::wstring decodeText(
    const std::string& text, UINT codepage) {

    if (text.empty())
        return L"";

    DWORD flags = codepage == CP_UTF8
        ? MB_ERR_INVALID_CHARS : 0;

    int length = MultiByteToWideChar(
        codepage,
        flags,
        text.data(),
        static_cast<int>(text.size()),
        nullptr,
        0
    );

    if (length <= 0)
        return L"";

    std::wstring result(length, L'\0');

    if (!MultiByteToWideChar(
        codepage,
        flags,
        text.data(),
        static_cast<int>(text.size()),
        &result[0],
        length)) {

        return L"";
    }

    return result;
}

static std::wstring normalizeText(std::wstring text) {
    std::wstring result;

    for (std::size_t i = 0; i < text.size(); ++i) {
        wchar_t ch = text[i];

        if (ch >= L'А' && ch <= L'Я')
            ch = ch - L'А' + L'а';

        if (ch == L'Ё')
            ch = L'ё';

        if (ch >= L'A' && ch <= L'Z')
            ch = ch - L'A' + L'a';

        if (ch == L' ' || ch == L'\t' ||
            ch == L'\r' || ch == L'\n' ||
            ch == 0x00A0) {

            if (!result.empty() && result.back() != L' ')
                result += L' ';

            continue;
        }

        result += ch;
    }

    if (!result.empty() && result.back() == L' ')
        result.pop_back();

    return result;
}

static bool samePoint(
    const std::string& first,
    const std::string& second) {

    const UINT codepages[] = {
        CP_UTF8, 1251, 866
    };

    for (int i = 0; i < 3; ++i) {
        std::wstring a = normalizeText(
            decodeText(first, codepages[i])
        );

        if (a.empty())
            continue;

        for (int j = 0; j < 3; ++j) {
            std::wstring b = normalizeText(
                decodeText(second, codepages[j])
            );

            if (!b.empty() && a == b)
                return true;
        }
    }

    return false;
}

RouteCollection::RouteCollection()
    : routes_(nullptr), count_(0), capacity_(0) {

    std::cout
        << "RouteCollection: конструктор без параметров, объект "
        << this << '\n';
}

RouteCollection::RouteCollection(int capacity)
    : RouteCollection() {

    if (capacity < 0)
        throw std::invalid_argument(
            "Вместимость массива не может быть отрицательной."
        );

    reserve(capacity);

    std::cout
        << "RouteCollection: конструктор с параметром, объект "
        << this << '\n';
}

RouteCollection::RouteCollection(const RouteCollection& other)
    : RouteCollection() {

    try {
        reserve(other.capacity_);

        for (int i = 0; i < other.count_; ++i) {
            routes_[count_] = new ROUTE(*other.routes_[i]);
            ++count_;
        }
    }
    catch (...) {
        for (int i = 0; i < count_; ++i)
            delete routes_[i];

        delete[] routes_;
        throw;
    }

    std::cout
        << "RouteCollection: конструктор копирования, объект "
        << this << '\n';
}

RouteCollection& RouteCollection::operator=(
    const RouteCollection& other) {

    if (this != &other) {
        RouteCollection copy(other);
        swap(copy);
    }

    return *this;
}

RouteCollection::~RouteCollection() {
    for (int i = 0; i < count_; ++i)
        delete routes_[i];

    delete[] routes_;

    std::cout
        << "RouteCollection: деструктор, объект "
        << this << '\n';
}

void RouteCollection::reserve(int newCapacity) {
    if (newCapacity <= capacity_)
        return;

    ROUTE** grown = new ROUTE*[newCapacity]();

    for (int i = 0; i < count_; ++i)
        grown[i] = routes_[i];

    delete[] routes_;

    routes_ = grown;
    capacity_ = newCapacity;
}

void RouteCollection::swap(RouteCollection& other) {
    ROUTE** p = routes_;
    routes_ = other.routes_;
    other.routes_ = p;

    int n = count_;
    count_ = other.count_;
    other.count_ = n;

    int c = capacity_;
    capacity_ = other.capacity_;
    other.capacity_ = c;
}

int RouteCollection::getCount() const {
    return count_;
}

const ROUTE& RouteCollection::get(int index) const {
    if (index < 0 || index >= count_)
        throw std::out_of_range(
            "Нет маршрута с таким номером записи."
        );

    return *routes_[index];
}

void RouteCollection::set(int index, const ROUTE& route) {
    get(index);

    ROUTE* replacement = new ROUTE(route);

    delete routes_[index];
    routes_[index] = replacement;

    while (index > 0 &&
           routes_[index - 1]->getNumber() >
           routes_[index]->getNumber()) {

        ROUTE* p = routes_[index - 1];

        routes_[index - 1] = routes_[index];
        routes_[index] = p;

        --index;
    }

    while (index + 1 < count_ &&
           routes_[index]->getNumber() >
           routes_[index + 1]->getNumber()) {

        ROUTE* p = routes_[index + 1];

        routes_[index + 1] = routes_[index];
        routes_[index] = p;

        ++index;
    }
}

void RouteCollection::addSorted(const ROUTE& route) {
    int index = 0;

    while (index < count_ &&
           routes_[index]->getNumber() <= route.getNumber()) {
        ++index;
    }

    insertAt(index, route);
}

void RouteCollection::insertAt(
    int index,
    const ROUTE& route) {

    if (index < 0 || index > count_)
        throw std::out_of_range(
            "Позиция вставки выходит за границы массива."
        );

    if (index > 0 &&
        routes_[index - 1]->getNumber() > route.getNumber()) {

        throw std::invalid_argument(
            "Номер маршрута меньше предыдущего: "
            "выберите другую позицию."
        );
    }

    if (index < count_ &&
        routes_[index]->getNumber() < route.getNumber()) {

        throw std::invalid_argument(
            "Номер маршрута больше следующего: "
            "выберите другую позицию."
        );
    }

    if (count_ == INT_MAX)
        throw std::overflow_error(
            "Достигнут максимальный размер массива."
        );

    ROUTE* created = new ROUTE(route);

    try {
        if (count_ == capacity_) {
            int next = capacity_ == 0
                ? 2
                : (capacity_ > INT_MAX / 2
                    ? INT_MAX
                    : capacity_ * 2);

            reserve(next);
        }
    }
    catch (...) {
        delete created;
        throw;
    }

    for (int i = count_; i > index; --i)
        routes_[i] = routes_[i - 1];

    routes_[index] = created;
    ++count_;
}

void RouteCollection::remove(int index) {
    get(index);

    delete routes_[index];

    for (int i = index; i < count_ - 1; ++i)
        routes_[i] = routes_[i + 1];

    --count_;
    routes_[count_] = nullptr;
}

void RouteCollection::print(std::ostream& out) const {
    if (count_ == 0) {
        out << "Маршрутов пока нет.\n";
        return;
    }

    for (int i = 0; i < count_; ++i) {
        out << i + 1 << ". "
            << *routes_[i] << '\n';
    }
}

bool RouteCollection::findByPoint(
    const std::string& point,
    std::ostream& out) const {

    bool found = false;

    for (int i = 0; i < count_; ++i) {
        if (samePoint(routes_[i]->getStart(), point) ||
            samePoint(routes_[i]->getFinish(), point)) {

            out << *routes_[i] << '\n';
            found = true;
        }
    }

    return found;
}
