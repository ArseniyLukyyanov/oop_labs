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

Base::Base()
    : name(""), mass(0.0), diameter(0.0) {}

// Star

Star::Star()
    : Base(), surfaceTemp(0.0), magnitude(0.0), distanceToEarth(0.0) {}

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

void Star::Print() const {
    std::cout << "[Звезда] \"" << name << "\""
              << " | масса: " << mass
              << " | диаметр: " << diameter
              << " | темп.: " << surfaceTemp
              << " | вид. вел.: " << magnitude
              << " | расст. до Земли: " << distanceToEarth << '\n';
}

bool Star::HasDistanceToEarth(double& outDist) const {
    outDist = distanceToEarth;
    return true;
}

// Planet

Planet::Planet()
    : Base(), starSystem(""), orbitDiameter(0.0) {}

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

void Planet::Print() const {
    std::cout << "[Планета] \"" << name << "\""
              << " | масса: " << mass
              << " | диаметр: " << diameter
              << " | система звезды: \"" << starSystem << "\""
              << " | диам. орбиты: " << orbitDiameter << '\n';
}

bool Planet::HasOrbitDiameter(double& outOrbit) const {
    outOrbit = orbitDiameter;
    return true;
}

const std::string* Planet::GetStarSystemName() const {
    return &starSystem;
}

// SubjList

void SubjList::PrintAll() const {
    if (!Head()) {
        std::cout << "Список пуст.\n";
        return;
    }
    int idx = 0;
    for (Item* cur = Head(); cur; cur = cur->Next()) {
        Base* b = dynamic_cast<Base*>(cur);
        if (b) {
            std::cout << idx++ << ". ";
            b->Print();
        }
    }
}

void SubjList::PrintByType(BodyType t) const {
    if (!Head()) {
        std::cout << "Список пуст.\n";
        return;
    }
    bool found = false;
    int idx = 0;
    for (Item* cur = Head(); cur; cur = cur->Next()) {
        Base* b = dynamic_cast<Base*>(cur);
        if (b && b->GetType() == t) {
            std::cout << idx++ << ". ";
            b->Print();
            found = true;
        }
    }
    if (!found) {
        std::cout << "Объекты выбранного типа не найдены.\n";
    }
}

void SubjList::FindByName(const std::string& targetName) const {
    bool found = false;
    int idx = 0;
    for (Item* cur = Head(); cur; cur = cur->Next()) {
        Base* b = dynamic_cast<Base*>(cur);
        if (b && b->HasName(targetName)) {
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

void SubjList::FindByDistanceRange(double minDist, double maxDist) const {
    if (minDist > maxDist) {
        double tmp = minDist;
        minDist = maxDist;
        maxDist = tmp;
    }

    bool found = false;
    int idx = 0;
    for (Item* cur = Head(); cur; cur = cur->Next()) {
        Base* b = dynamic_cast<Base*>(cur);
        if (!b) {
            ++idx;
            continue;
        }

        bool matched = false;
        double dist = 0.0;

        if (b->HasDistanceToEarth(dist)) {
            matched = (dist >= minDist && dist <= maxDist);
        } else {
            const std::string* sysName = b->GetStarSystemName();
            if (sysName && !sysName->empty()) {
                for (Item* sCur = Head(); sCur; sCur = sCur->Next()) {
                    Base* sb = dynamic_cast<Base*>(sCur);
                    if (sb && sb->HasName(*sysName) && sb->HasDistanceToEarth(dist)) {
                        matched = (dist >= minDist && dist <= maxDist);
                        break;
                    }
                }
            }
        }

        if (matched) {
            std::cout << "Индекс " << idx << ": ";
            b->Print();
            if (!b->HasDistanceToEarth(dist)) {
                const std::string* sysName = b->GetStarSystemName();
                std::cout << "   (расстояние до Земли взято от звезды \"" << *sysName
                          << "\": " << dist << ")\n";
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
        items[n++] = dynamic_cast<Base*>(Remove(0));
    }

    Base** stars = new Base*[n];
    Base** planets = new Base*[n];
    int starCount = 0;
    int planetCount = 0;

    for (int i = 0; i < n; ++i) {
        if (!items[i]) continue;
        if (items[i]->GetType() == btStar) {
            stars[starCount++] = items[i];
        } else {
            planets[planetCount++] = items[i];
        }
    }

    // сортируем звезды по алфавиту
    for (int i = 0; i < starCount; ++i) {
        for (int j = i + 1; j < starCount; ++j) {
            if (stars[i]->IsGreaterByName(*stars[j])) {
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
        double orbI = 0.0;
        if (!planets[i]->HasOrbitDiameter(orbI)) continue;

        for (int j = i + 1; j < planetCount; ++j) {
            double orbJ = 0.0;
            if (planets[j]->HasOrbitDiameter(orbJ) && orbJ < orbI) {
                Base* tmp = planets[i];
                planets[i] = planets[j];
                planets[j] = tmp;
                planets[i]->HasOrbitDiameter(orbI);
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