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
    BodyType type;
    std::string name;
    double mass;
    double diameter;

public:
    Base(BodyType t = btStar);
    static Base* Create(BodyType t);

    BodyType GetType() const { return type; }
    const std::string& GetName() const { return name; }
    double GetMass() const { return mass; }
    double GetDiameter() const { return diameter; }

    void Print();
    void Input();
    bool HasDistanceToEarth(double& outDist) const;
    bool IsInDistanceRange(double minDist, double maxDist) const;
    const std::string& GetStarSystemName() const;
    bool GetOrbitDiameter(double& outOrbit) const;
};

class Star : public Base {
private:
    double surfaceTemp;
    double magnitude;
    double distanceToEarth;

public:
    Star();

    double GetSurfaceTemp() const { return surfaceTemp; }
    double GetMagnitude() const { return magnitude; }
    double GetDistanceToEarth() const { return distanceToEarth; }

    void Print();
    void Input();
};

class Planet : public Base {
private:
    std::string starSystem;
    double orbitDiameter;

public:
    Planet();

    const std::string& GetStarSystem() const { return starSystem; }
    double GetOrbitDiameter() const { return orbitDiameter; }

    void Print();
    void Input();
};

class SubjList : public List {
public:
    void PrintAll();
    void PrintByType(BodyType t);
    void FindByName(const std::string& targetName);
    void FindByDistanceRange(double minDist, double maxDist);
    void SortStarsWithPlanets();
};

#endif