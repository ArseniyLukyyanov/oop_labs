#include "subj.h"
#include <iostream>
#include <limits>
#include <algorithm>
#include <vector>

namespace {
    void ClearInputLine() {
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }

    bool ReadDouble(double& value) {
        if (std::cin >> value) {
            ClearInputLine();
            return true;
        }
        std::cin.clear();
        ClearInputLine();
        return false;
    }
}

// Base

Base::Base(BodyType t)
    : type(t), name(""), mass(0.0), diameter(0.0) {}

Base* Base::Create(BodyType t) {
    switch (t) {
        case btStar:
            return new Star();
        case btPlanet:
            return new Planet();
        default:
            return nullptr;
    }
}

void Base::Print() {
    switch (type) {
        case btStar:
            ((Star*)this)->Print();
            break;
        case btPlanet:
            ((Planet*)this)->Print();
            break;
        default:
            std::cout << "[Неизвестный тип небесного тела]\n";
            break;
    }
}

void Base::Input() {
    switch (type) {
        case btStar:
            ((Star*)this)->Input();
            break;
        case btPlanet:
            ((Planet*)this)->Input();
            break;
        default:
            std::cout << "Ошибка: неизвестный тип объекта для ввода.\n";
            break;
    }
}

bool Base::HasDistanceToEarth(double& outDist) const {
    if (type == btStar) {
        outDist = ((const Star*)this)->GetDistanceToEarth();
        return true;
    }
    return false;
}

bool Base::IsInDistanceRange(double minDist, double maxDist) const {
    if (type == btPlanet) {
        return false;
    }
    double dist = ((const Star*)this)->GetDistanceToEarth();
    return dist >= minDist && dist <= maxDist;
}

const std::string& Base::GetStarSystemName() const {
    if (type == btPlanet) {
        return ((const Planet*)this)->GetStarSystem();
    }
    return name;
}

bool Base::GetOrbitDiameter(double& outOrbit) const {
    if (type == btPlanet) {
        outOrbit = ((const Planet*)this)->GetOrbitDiameter();
        return true;
    }
    return false;
}

// Star

Star::Star()
    : Base(btStar), surfaceTemp(0.0), magnitude(0.0), distanceToEarth(0.0) {}

void Star::Input() {
    std::cout << "Название звезды: ";
    std::getline(std::cin, name);

    std::cout << "Масса: ";
    while (!ReadDouble(mass)) {
        std::cout << "Некорректное число. Введите массу заново: ";
    }

    std::cout << "Диаметр: ";
    while (!ReadDouble(diameter)) {
        std::cout << "Некорректное число. Введите диаметр заново: ";
    }

    std::cout << "Температура на поверхности: ";
    while (!ReadDouble(surfaceTemp)) {
        std::cout << "Некорректное число. Введите температуру заново: ";
    }

    std::cout << "Видимая величина: ";
    while (!ReadDouble(magnitude)) {
        std::cout << "Некорректное число. Введите видимую величину заново: ";
    }

    std::cout << "Расстояние до Земли: ";
    while (!ReadDouble(distanceToEarth)) {
        std::cout << "Некорректное число. Введите расстояние заново: ";
    }
}

void Star::Print() {
    std::cout << "[Звезда] \"" << name << "\""
              << " | масса: " << mass
              << " | диаметр: " << diameter
              << " | темп.: " << surfaceTemp
              << " | вид. вел.: " << magnitude
              << " | расст. до Земли: " << distanceToEarth << '\n';
}

// Planet

Planet::Planet()
    : Base(btPlanet), starSystem(""), orbitDiameter(0.0) {}

void Planet::Input() {
    std::cout << "Название планеты: ";
    std::getline(std::cin, name);

    std::cout << "Масса: ";
    while (!ReadDouble(mass)) {
        std::cout << "Некорректное число. Введите массу заново: ";
    }

    std::cout << "Диаметр: ";
    while (!ReadDouble(diameter)) {
        std::cout << "Некорректное число. Введите диаметр заново: ";
    }

    std::cout << "Звезда планетарной системы: ";
    std::getline(std::cin, starSystem);

    std::cout << "Диаметр орбиты: ";
    while (!ReadDouble(orbitDiameter)) {
        std::cout << "Некорректное число. Введите диаметр орбиты заново: ";
    }
}

void Planet::Print() {
    std::cout << "[Планета] \"" << name << "\""
              << " | масса: " << mass
              << " | диаметр: " << diameter
              << " | система звезды: \"" << starSystem << "\""
              << " | диам. орбиты: " << orbitDiameter << '\n';
}

// SubjList

void SubjList::PrintAll() {
    if (!Head()) {
        std::cout << "Список пуст.\n";
        return;
    }
    int idx = 0;
    for (Item* cur = Head(); cur; cur = cur->Next()) {
        std::cout << idx++ << ". ";
        ((Base*)cur)->Print();
    }
}

void SubjList::PrintByType(BodyType t) {
    if (!Head()) {
        std::cout << "Список пуст.\n";
        return;
    }
    bool found = false;
    int idx = 0;
    for (Item* cur = Head(); cur; cur = cur->Next()) {
        Base* b = (Base*)cur;
        if (b->GetType() == t) {
            std::cout << idx++ << ". ";
            b->Print();
            found = true;
        }
    }
    if (!found) {
        std::cout << "Объекты выбранного типа не найдены.\n";
    }
}

void SubjList::FindByName(const std::string& targetName) {
    bool found = false;
    int idx = 0;
    for (Item* cur = Head(); cur; cur = cur->Next()) {
        Base* b = (Base*)cur;
        if (b->GetName() == targetName) {
            std::cout << "Индекс " << idx << ": ";
            b->Print();
            found = true;
        }
        ++idx;
    }
    if (!found) {
        std::cout << "Небесное тело с названием \"" << targetName << "\" не найдено.\n";
    }
}

void SubjList::FindByDistanceRange(double minDist, double maxDist) {
    if (minDist > maxDist) {
        double tmp = minDist;
        minDist = maxDist;
        maxDist = tmp;
    }

    bool found = false;
    int idx = 0;
    for (Item* cur = Head(); cur; cur = cur->Next()) {
        Base* b = (Base*)cur;
        if (b->IsInDistanceRange(minDist, maxDist)) {
            std::cout << "Индекс " << idx << ": ";
            b->Print();
            found = true;
        }
        ++idx;
    }

    if (!found) {
        std::cout << "Объекты в интервале [" << minDist << "; " << maxDist << "] не найдены.\n";
    }
}

void SubjList::SortStarsWithPlanets() {
    if (!Head()) {
        std::cout << "Список пуст, сортировать нечего.\n";
        return;
    }

    std::vector<Base*> items;
    while (Head()) {
        items.push_back((Base*)Remove(0));
    }

    auto compare = [](const Base* a, const Base* b) {
        const std::string& sysA = a->GetStarSystemName();
        const std::string& sysB = b->GetStarSystemName();

        if (sysA != sysB) {
            return sysA < sysB;
        }
        if (a->GetType() != b->GetType()) {
            return a->GetType() == btStar;
        }
        if (a->GetType() == btPlanet) {
            double orbA = 0.0, orbB = 0.0;
            a->GetOrbitDiameter(orbA);
            b->GetOrbitDiameter(orbB);
            return orbA < orbB;
        }
        return false;
    };

    std::sort(items.begin(), items.end(), compare);

    for (Base* b : items) {
        Add(b);
    }

    std::cout << "Список отсортирован: звезды по алфавиту, за каждой - планеты по диаметру орбиты.\n";
}