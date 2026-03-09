#include <iostream>
#include <string>

#include "inventory.h"
#include "Item.h"
using namespace std;

void main()
{
	Inventory<Item>* itemInventory = new Inventory<Item>(5);
	for (int i = 0; i < 6; ++i)
	{
		itemInventory->AddItem(Item("Item" + to_string(i), i * 100));
	}

	itemInventory->PrintAllItems();
	cout << "ÀÎº¥Åä¸®Ä­ : " << itemInventory->GetCapacity() << endl;

	itemInventory->Resize(25);
	for (int i = 0; i < 4; ++i)
	{
		itemInventory->AddItem(Item("Item" + to_string(i), i * 100));
	}

	itemInventory->PrintAllItems();
	cout << "ÀÎº¥Åä¸®Ä­ : " << itemInventory->GetCapacity() << endl;

	itemInventory->SortItems();
	itemInventory->PrintAllItems();

	Inventory<Item>* itemInventory2 = new Inventory<Item>(*itemInventory);
	itemInventory2->PrintAllItems();

	delete itemInventory;
	delete itemInventory2;

}
