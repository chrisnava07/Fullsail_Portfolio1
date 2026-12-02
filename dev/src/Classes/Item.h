#pragma once
#include <string>
#include "../Utilities/Enums.h"

//items are required for many of the quests to either plant, pickup, turn in, etc
class Item {
private:
	std::string itemID; //item IDs are stored as strings rather than int
	std::string invSlot; //how many slots, what shape. EX "3x2"
	std::string itemName;
	ItemType itemType;
	bool stackable;
	//bool consumable; //probably not necessary for now becasue I dont think any quests rely on you consuming anything


public:
	Item();
	Item(std::string itemID, std::string itemName, ItemType itemType, bool stackable, std::string invSlot = "");
	//destructors not required for how I wrote the classes

	//getters
	bool IsStackable() const;
	//bool IsConsumable() const;
	void DisplayItem() const;
	std::string GetItemID() const;
	std::string GetItemName() const;
	ItemType GetItemType() const;
	std::string GetInvSlot() const;

	//setters
	void SetItemName(std::string itemName);
	void setItemType(ItemType itemType);
	void SetStackable(bool stackable);
	void SetInvSlot(std::string invSlot);
	//void SetConsumable(bool consumable);
};
