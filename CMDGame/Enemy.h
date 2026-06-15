#pragma once
#include "Actor.h"
#include "OneHandedSword.h"
#include "CursedSword.h"
#include "CursedLance.h"
#include "EnemyData.h"



class Enemy : public Actor
{
protected:
	const vector<string>* Sprite;
public:
	Enemy(int i)
	{
		const EnemyData& Data = EnemyTable[i];
		Name			 = Data.EnemyName;
		MaxHealth		 = Data.EnemyHP;
		Health			 = MaxHealth;
		EquippedWeapon   = CreateWeapon(Data.Weapon);
		PossessingMoves	 = EquippedWeapon->CreateMoveSet();
		Sprite = Data.EnemySprite;
	}
	const vector<string>* GetSprite()
	{
		return Sprite;
	}
	unique_ptr<Weapon> CreateWeapon(WeaponType Type)
	{
		switch (Type)
		{
		case WeaponType::OneHandedSword:
			return make_unique<OneHandedSword>();

		case WeaponType::CursedSword:
			return make_unique<CursedSword>();

		case WeaponType::CursedLance:
			return make_unique<CursedLance>();

		default:
			return nullptr;
		}
	}
};

