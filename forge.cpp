#include "otpch.h"
#include "forge.h"
#include "item.h"

ForgeCategory_t Forge::getCategory(const Item* item)
{
	if (!item) {
		return FORGE_CATEGORY_NONE;
	}

	const ItemType& itemType = Item::items[item->getID()];
	switch (itemType.weaponType) {
		case WEAPON_SWORD: return FORGE_CATEGORY_SWORD;
		case WEAPON_AXE: return FORGE_CATEGORY_AXE;
		case WEAPON_CLUB: return FORGE_CATEGORY_CLUB;
		case WEAPON_DISTANCE:
			return itemType.ammoType == AMMO_BOLT ? FORGE_CATEGORY_CROSSBOW : FORGE_CATEGORY_BOW;
		case WEAPON_WAND: return FORGE_CATEGORY_WAND;
		case WEAPON_SHIELD: return FORGE_CATEGORY_SHIELD;
		default: break;
	}

	const int32_t slotPosition = item->getSlotPosition();
	if (slotPosition & SLOTP_HEAD) return FORGE_CATEGORY_HELMET;
	if (slotPosition & SLOTP_ARMOR) return FORGE_CATEGORY_ARMOR;
	if (slotPosition & SLOTP_LEGS) return FORGE_CATEGORY_LEGS;
	if (slotPosition & SLOTP_FEET) return FORGE_CATEGORY_BOOTS;
	return FORGE_CATEGORY_NONE;
}

const char* Forge::getCategoryName(ForgeCategory_t category)
{
	switch (category) {
		case FORGE_CATEGORY_HELMET: return "Helmet";
		case FORGE_CATEGORY_ARMOR: return "Armor";
		case FORGE_CATEGORY_SWORD: return "Sword";
		case FORGE_CATEGORY_AXE: return "Axe";
		case FORGE_CATEGORY_CLUB: return "Club";
		case FORGE_CATEGORY_BOW: return "Bow";
		case FORGE_CATEGORY_CROSSBOW: return "Crossbow";
		case FORGE_CATEGORY_WAND: return "Wand";
		case FORGE_CATEGORY_SHIELD: return "Shield";
		case FORGE_CATEGORY_LEGS: return "Legs";
		case FORGE_CATEGORY_BOOTS: return "Boots";
		default: return "None";
	}
}

const char* Forge::getAttributeName(ForgeAttribute_t attribute)
{
	static const char* names[] = {
		"Attack", "Defense", "Armor", "Fist Fighting", "Sword Fighting",
		"Axe Fighting", "Club Fighting", "Distance Fighting", "Shielding", "Magic Level",
		"Max Health", "Max Mana", "Health Regen", "Mana Regen", "Healing", "Mana Healing",
		"Absorb Health", "Absorb Mana", "Speed", "Protect Physical", "Protect Fire",
		"Protect Energy", "Protect Poison", "Protect Ice", "Protect Death",
		"Protect Mana Drain", "Protect Life Drain", "Protect Elements", "Protect All",
		"Reflect Physical", "Reflect Fire", "Reflect Energy", "Reflect Poison",
		"Reflect Ice", "Reflect Elements", "Damage Physical", "Damage Fire", "Damage Energy",
		"Damage Poison", "Damage Ice", "Damage Death", "Critical Hit", "Critical Spell",
		"Attack Interval", "Life Leech", "Mana Leech", "Hitchance", "Burning", "Poison",
		"Electrify", "Bleeding", "Freeze", "Dodge", "Arrow Guard", "Perfuration",
		"Crushing Blow", "Double Bash", "Berserk", "Destruction", "Momentum",
		"Mitigation", "Vibrancy", "Weight"
	};

	const size_t index = static_cast<size_t>(attribute);
	return index < sizeof(names) / sizeof(names[0]) ? names[index] : "Unknown";
}

const std::vector<ForgeAttributeDefinition>& Forge::getAttributeDefinitions(ForgeCategory_t category)
{
	static const std::vector<ForgeAttributeDefinition> empty;

	// Phase 1 uses only attributes already supported by the current item
	// attribute system. New combat mechanics will be added separately.
	static const std::vector<ForgeAttributeDefinition> defensive = {
		{FORGE_ATTRIBUTE_DEFENSE, "Defense", 1, 2, 10},
		{FORGE_ATTRIBUTE_ARMOR, "Armor", 1, 2, 10},
		{FORGE_ATTRIBUTE_CRITICAL_HIT, "Critical Hit", 1, 2, 10},
		{FORGE_ATTRIBUTE_DODGE, "Dodge", 1, 2, 10},
		{FORGE_ATTRIBUTE_LIFE_LEECH, "Life Leech", 1, 2, 10},
		{FORGE_ATTRIBUTE_MANA_LEECH, "Mana Leech", 1, 2, 10},
	};

	static const std::vector<ForgeAttributeDefinition> melee = {
		{FORGE_ATTRIBUTE_ATTACK, "Attack", 1, 2, 15},
		{FORGE_ATTRIBUTE_DEFENSE, "Defense", 1, 2, 10},
		{FORGE_ATTRIBUTE_CRITICAL_HIT, "Critical Hit", 1, 2, 10},
		{FORGE_ATTRIBUTE_DODGE, "Dodge", 1, 2, 10},
		{FORGE_ATTRIBUTE_LIFE_LEECH, "Life Leech", 1, 2, 10},
		{FORGE_ATTRIBUTE_MANA_LEECH, "Mana Leech", 1, 2, 10},
	};

	static const std::vector<ForgeAttributeDefinition> distance = {
		{FORGE_ATTRIBUTE_ATTACK, "Attack", 1, 2, 15},
		{FORGE_ATTRIBUTE_HIT_CHANCE, "Hitchance", 1, 2, 10},
		{FORGE_ATTRIBUTE_CRITICAL_HIT, "Critical Hit", 1, 2, 10},
		{FORGE_ATTRIBUTE_DODGE, "Dodge", 1, 2, 10},
		{FORGE_ATTRIBUTE_LIFE_LEECH, "Life Leech", 1, 2, 10},
		{FORGE_ATTRIBUTE_MANA_LEECH, "Mana Leech", 1, 2, 10},
	};

	static const std::vector<ForgeAttributeDefinition> magic = {
		{FORGE_ATTRIBUTE_CRITICAL_HIT, "Critical Hit", 1, 2, 10},
		{FORGE_ATTRIBUTE_DODGE, "Dodge", 1, 2, 10},
		{FORGE_ATTRIBUTE_LIFE_LEECH, "Life Leech", 1, 2, 10},
		{FORGE_ATTRIBUTE_MANA_LEECH, "Mana Leech", 1, 2, 10},
	};

	switch (category) {
		case FORGE_CATEGORY_HELMET:
		case FORGE_CATEGORY_ARMOR:
		case FORGE_CATEGORY_LEGS:
		case FORGE_CATEGORY_BOOTS:
		case FORGE_CATEGORY_SHIELD:
			return defensive;

		case FORGE_CATEGORY_SWORD:
		case FORGE_CATEGORY_AXE:
		case FORGE_CATEGORY_CLUB:
			return melee;

		case FORGE_CATEGORY_BOW:
		case FORGE_CATEGORY_CROSSBOW:
			return distance;

		case FORGE_CATEGORY_WAND:
			return magic;

		default:
			return empty;
	}
}
