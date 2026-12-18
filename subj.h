#ifndef SUBJ_H
#define SUBJ_H

#include "list.h"
#include <string>

enum BodyType {
    btStar = 1,
    btPlanet = 2
};

class Base : public Item {
protected:
    std::string name;
    double mass;
    double diameter;

public:
    Base();
    virtual ~Base() {}

    virtual BodyType GetType() const = 0;
    const std::string& GetName() const { return name; }
    double GetMass() const { return mass; }
    double GetDiameter() const { return diameter; }

    virtual void Print() const = 0;
    virtual void Input() = 0;

    virtual bool HasDistanceToEarth(double& outDist) const {
        (void)outDist;
        return false;
    }

    virtual bool HasOrbitDiameter(double& outOrbit) const {
        (void)outOrbit;
        return false;
    }

    virtual const std::string* GetStarSystemName() const {
        return nullptr;
    }

    // Сравнение двух объектов по названию для сортировки
    virtual bool operator>(const Base& other) const {
        return name > other.name;
    }

    bool HasName(const std::string& targetName) const {
        return name == targetName;
    }

	// Сравнение объекта со значением (для поиска по интервалу)
    virtual bool operator>=(double value) const {
        (void)value;
        return false;
    }

    virtual bool operator<=(double value) const {
        (void)value;
        return false;
    }
};

class Star : public Base {
private:
    double surfaceTemp;
    double magnitude;
    double distanceToEarth;

public:
    Star();

    BodyType GetType() const override { return btStar; }
    double GetSurfaceTemp() const { return surfaceTemp; }
    double GetMagnitude() const { return magnitude; }

    void Print() const override;
    void Input() override;
    bool HasDistanceToEarth(double& outDist) const override;

    bool operator>=(double value) const override;
    bool operator<=(double value) const override;
};

class Planet : public Base {
private:
    std::string starSystem;
    double orbitDiameter;

public:
    Planet();

    BodyType GetType() const override { return btPlanet; }
    const std::string& GetStarSystem() const { return starSystem; }

    void Print() const override;
    void Input() override;
    bool HasOrbitDiameter(double& outOrbit) const override;
    const std::string* GetStarSystemName() const override;
};

class SubjList : public List {
public:
    // Перегрузка операции индексирования
    Base& operator[](int index) const;

    void PrintAll() const;
    void PrintByType(BodyType t) const;
    void FindByName(const std::string& targetName) const;
    void FindByDistanceRange(double minDist, double maxDist) const;
    void SortStarsWithPlanets();
};

#endif