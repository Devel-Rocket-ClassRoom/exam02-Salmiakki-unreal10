#pragma once
#include <vector>
#include <memory>
#include <string>
#include "Moves.h"
using namespace std;

class Weapon
{
protected:
	string Name;
public:	
	Weapon(const string& name)
		: Name(name)
	{}
	virtual ~Weapon() = default;
	virtual vector<unique_ptr<Moves>> CreateMoveSet() const = 0;
	const string GetName() const {return Name;} 
};

enum class WeaponType
{
	OneHandedSword,
	CursedSword,
	CursedLance
};

