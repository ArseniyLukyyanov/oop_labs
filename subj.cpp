#include "subj.h"
#include <iostream>
#include <limits>
#include <stdexcept>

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

bool Star::operator>=(double value) const {
    return distanceToEarth >= value;
}

bool Star::operator<=(double value) const {
    return distanceToEarth <= value;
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

Base& SubjList::operator[](int index) const {
    Item* item = GetItem(index);
    if (!item) {
        throw std::out_of_range("Индекс вне диапазона списка");
    }
    return *(Base*)item;
}

void SubjList::PrintAll() const {
    int n = Count();
    if (n == 0) {
        std::cout << "Список пуст.\n";
        return;
    }
    for (int i = 0; i < n; ++i) {
        std::cout << i << ". ";
        (*this)[i].Print();
    }
}

void SubjList::PrintByType(BodyType t) const {
    int n = Count();
    if (n == 0) {
        std::cout << "Список пуст.\n";
        return;
    }
    bool found = false;
    for (int i = 0; i < n; ++i) {
        if ((*this)[i].GetType() == t) {
            std::cout << i << ". ";
            (*this)[i].Print();
            found = true;
        }
    }
    if (!found) {
        std::cout << "Объекты выбранного типа не найдены.\n";
    }
}

void SubjList::FindByName(const std::string& targetName) const {
    int n = Count();
    bool found = false;
    for (int i = 0; i < n; ++i) {
        if ((*this)[i].HasName(targetName)) {
            std::cout << "Индекс " << i << ": ";
            (*this)[i].Print();
            found = true;
        }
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

    int n = Count();
    bool found = false;
    for (int i = 0; i < n; ++i) {
        bool matched = false;
        double starDist = 0.0;

        if ((*this)[i].GetType() == btStar) {
            matched = ((*this)[i] >= minDist && (*this)[i] <= maxDist);
        } else if ((*this)[i].GetType() == btPlanet) {
            const std::string* sysName = (*this)[i].GetStarSystemName();
            if (sysName && !sysName->empty()) {
                for (int j = 0; j < n; ++j) {
                    if ((*this)[j].GetType() == btStar && (*this)[j].HasName(*sysName)) {
                        if ((*this)[j] >= minDist && (*this)[j] <= maxDist) {
                            matched = true;
                            (*this)[j].HasDistanceToEarth(starDist);
                        }
                        break;
                    }
                }
            }
        }

        if (matched) {
            std::cout << "Индекс " << i << ": ";
            (*this)[i].Print();
            if ((*this)[i].GetType() == btPlanet) {
                std::cout << "   (расстояние до Земли взято от звезды \""
                          << *(*this)[i].GetStarSystemName()
                          << "\": " << starDist << ")\n";
            }
            found = true;
        }
    }

    if (!found) {
        std::cout << "Объекты в интервале [" << minDist << "; " << maxDist << "] не найдены.\n";
    }
}

void SubjList::SortStarsWithPlanets() {
    int n = Count();
    if (n == 0) {
        std::cout << "Список пуст, сортировать нечего.\n";
        return;
    }

    Base** stars = new Base*[n];
    Base** planets = new Base*[n];
    int starCount = 0;
    int planetCount = 0;

    while (Count() > 0) {
        Base* b = dynamic_cast<Base*>(Remove(0));
        if (!b) continue;
        if (b->GetType() == btStar) {
            stars[starCount++] = b;
        } else {
            planets[planetCount++] = b;
        }
    }

    // сортируем звезды по алфавиту через перегруженный оператор>
    for (int i = 0; i < starCount - 1; ++i) {
        for (int j = i + 1; j < starCount; ++j) {
            if (*stars[i] > *stars[j]) {
                Base* tmp = stars[i];
                stars[i] = stars[j];
                stars[j] = tmp;
            }
        }
    }

    // сортируем планеты по диаметру орбиты по возрастанию
    for (int i = 0; i < planetCount - 1; ++i) {
        for (int j = i + 1; j < planetCount; ++j) {
            double orbI = 0.0, orbJ = 0.0;
            if (planets[i]->HasOrbitDiameter(orbI) && planets[j]->HasOrbitDiameter(orbJ)) {
                if (orbI > orbJ) {
                    Base* tmp = planets[i];
                    planets[i] = planets[j];
                    planets[j] = tmp;
                }
            }
        }
    }

    bool* planetPlaced = new bool[planetCount];
    for (int p = 0; p < planetCount; ++p) {
        planetPlaced[p] = false;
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

    // Проверка и досортировка звезд в списке через перегруженные операторы [] и >
    for (int i = 0; i < Count() - 1; ++i) {
        if ((*this)[i].GetType() == btStar) {
            for (int j = i + 1; j < Count(); ++j) {
                if ((*this)[j].GetType() == btStar && (*this)[i] > (*this)[j]) {
                    Insert(Remove(j), i);
                }
            }
        }
    }

    delete[] planetPlaced;
    delete[] planets;
    delete[] stars;

    std::cout << "Список отсортирован: звезды по алфавиту, за каждой - планеты по диаметру орбиты.\n";
}