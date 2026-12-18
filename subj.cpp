#include "subj.h"
#include <iostream>
#include <limits>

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
    double dist = 0.0;
    if (!HasDistanceToEarth(dist)) {
        return false;
    }
    return dist >= minDist && dist <= maxDist;
}

const std::string* Base::GetStarSystemName() const {
    if (type == btPlanet) {
        return &((const Planet*)this)->GetStarSystem();
    }
    return nullptr;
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
        bool matched = false;
        double starDist = 0.0;

        if (b->GetType() == btStar) {
            matched = b->IsInDistanceRange(minDist, maxDist);
        } else if (b->GetType() == btPlanet) {
            const std::string* sysName = b->GetStarSystemName();
            if (sysName && !sysName->empty()) {
                for (Item* sCur = Head(); sCur; sCur = sCur->Next()) {
                    Base* sb = (Base*)sCur;
                    if (sb->GetType() == btStar && sb->GetName() == *sysName) {
                        if (sb->HasDistanceToEarth(starDist)) {
                            matched = (starDist >= minDist && starDist <= maxDist);
                        }
                        break;
                    }
                }
            }
        }

        if (matched) {
            std::cout << "Индекс " << idx << ": ";
            b->Print();
            if (b->GetType() == btPlanet) {
                std::cout << "   (расстояние до Земли взято от звезды \"" << *b->GetStarSystemName()
                          << "\": " << starDist << ")\n";
            }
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

    int total = 0;
    for (Item* cur = Head(); cur; cur = cur->Next()) {
        ++total;
    }

    Base** items = new Base*[total];
    int n = 0;
    while (Head()) {
        items[n++] = (Base*)Remove(0);
    }

    Base** stars = new Base*[n];
    Base** planets = new Base*[n];
    int starCount = 0;
    int planetCount = 0;

    for (int i = 0; i < n; ++i) {
        if (items[i]->GetType() == btStar) {
            stars[starCount++] = items[i];
        } else {
            planets[planetCount++] = items[i];
        }
    }

    // сортируем звезды по алфавиту
    for (int i = 0; i < starCount; ++i) {
        for (int j = i + 1; j < starCount; ++j) {
            if (stars[j]->GetName() < stars[i]->GetName()) {
                Base* tmp = stars[i];
                stars[i] = stars[j];
                stars[j] = tmp;
            }
        }
    }

    // сортируем планеты по диаметру орбиты по возрастанию
    bool* planetPlaced = new bool[planetCount];
    for (int i = 0; i < planetCount; ++i) {
        planetPlaced[i] = false;
        for (int j = i + 1; j < planetCount; ++j) {
            double orbI = 0.0, orbJ = 0.0;
            planets[i]->GetOrbitDiameter(orbI);
            planets[j]->GetOrbitDiameter(orbJ);
            if (orbJ < orbI) {
                Base* tmp = planets[i];
                planets[i] = planets[j];
                planets[j] = tmp;
            }
        }
    }
	
	// каждая звезда и следом за ней планеты её системы
    for (int i = 0; i < starCount; ++i) {
        Add(stars[i]);
        const std::string& sName = stars[i]->GetName();
        for (int p = 0; p < planetCount; ++p) {
            if (!planetPlaced[p]) {
                const std::string* pStar = planets[p]->GetStarSystemName();
                if (pStar && *pStar == sName) {
                    Add(planets[p]);
                    planetPlaced[p] = true;
                }
            }
        }
    }
	
	// планеты без звезды добавляются в конец
    for (int p = 0; p < planetCount; ++p) {
        if (!planetPlaced[p]) {
            Add(planets[p]);
        }
    }

    delete[] planetPlaced;
    delete[] planets;
    delete[] stars;
    delete[] items;

    std::cout << "Список отсортирован: звезды по алфавиту, за каждой - планеты по диаметру орбиты.\n";
}