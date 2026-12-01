#pragma once
#include <iostream>
#include <string>
#include "../Utilities/Enums.h"
#include "Item.h"

//default constructor
Item::Item() : itemID{}, invSlot{}, itemName{}, itemType{ItemType::Unknown}, stackable{false} {}

//overloaded constructor
Item::Item(std::string itemID, std::string invSlot, std::string itemName, ItemType itemType, bool stackable) :
    itemID{ itemID }, itemName{ itemName }, invSlot{ invSlot }, itemType{ itemType }, stackable{ stackable } {}
//destructors not required for how I wrote the classes

//getters
bool Item::IsStackable() const {
	return stackable;
}
std::string Item::GetItemID() const {
	return itemID;
}
std::string Item::GetItemName() const {
	return itemName;
}
ItemType Item::GetItemType() const {
	return itemType;
}
std::string Item::GetInvSlot() const {
	return invSlot;
}

//bool Item::IsConsumable() const{
// return consumeable;
// }

//enum class ItemType { Weapon, Quest, Ammunition, Armor, Food, Medical, Drink, Key, Attachment, Equipment, Miscellaneous, Unknown };
void Item::DisplayItem() const {
	std::string stacking;
	if (IsStackable()) {
		stacking = "Yes";
	}
	else {
		stacking = "No";
	}
    std::string type;

    switch (itemType) { //this should be converted to a function later
    case ItemType::Weapon:
        type = "Weapon";
        break;
    case ItemType::Quest:
        type = "Quest";
        break;
    case ItemType::Ammunition:
        type = "Ammunition";
        break;
    case ItemType::Armor:
        type = "Armor";
        break;
    case ItemType::Food:
        type = "Food";
        break;
    case ItemType::Medical:
        type = "Medical";
        break;
    case ItemType::Drink:
        type = "Drink";
        break;
    case ItemType::Key:
        type = "Key";
        break;
    case ItemType::Attachment:
        type = "Attachment";
        break;
    case ItemType::Equipment:
        type = "Equipment";
        break;
    case ItemType::Miscellaneous:
        type = "Miscellaneous";
        break;
    case ItemType::Unknown:
    default:
        type = "Unknown";
        break;
    }


	std::cout << "Item Name: " << itemName << std::endl;
	std::cout << "Item Type: " << type << std::endl;
	std::cout << "Stackable: " << stacking << std::endl;
	std::cout << "Inventory Slot Layout: " << invSlot << std::endl;
}


//setters
void Item::SetItemName(std::string newItemName) {
	itemName = newItemName;
}
void Item::setItemType(ItemType newItemType) {
	itemType = newItemType;
}
void Item::SetStackable(bool newStackable) {
	stackable = newStackable;
}
void Item::SetInvSlot(std::string newInvSlot) {
	invSlot = newInvSlot;
}
//void Item::SetConsumable(bool newConsumable) {
//  consumable = newConsumable
//}