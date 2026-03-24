#include <string>
#include <iostream>

class Item
{
public:
	Item() : name_(""), price_(0) {}
	Item(const std::string& name, int price) : name_(name), price_(price) {}

	const std::string& GetName() const { return name_; }
	int GetPrice() const { return price_; }
	void Clear()
	{
		name_ = "";
		price_ = 0;
	}

private:
	std::string name_;
	int price_;
};

template<typename T>
class Inventory
{
public:
	Inventory(int capacity = 10) : capacity_(capacity), size_(0) {
		pItems_ = new T[capacity_];
	}
	~Inventory() {
		delete[] pItems_;
	}

	void AddItem(const T& item) {
		if (size_ < capacity_) {
			pItems_[size_++] = item;
		}
		else {
			std::cout << "인벤토리가 가득 찼습니다!" << std::endl;
		}
	}

	void RemoveLastItem() {
		if (size_ > 0) {
			pItems_[--size_].Clear();
		}
	}

	int GetSize() const { return size_; }
	int GetCapacity() const { return capacity_; }

	void PrintAllItems() const {
		for (int i = 0; i < size_; ++i) {
			std::cout << "[" << pItems_[i].GetName() << " : " << pItems_[i].GetPrice() << "] ";
		}
		std::cout << std::endl;
	}

private:
	T* pItems_;
	int capacity_;
	int size_;
};

int main()
{
	Inventory<Item>* itemInventory = new Inventory<Item>();
	for (int i = 0; i < 11; ++i)
	{
		itemInventory->AddItem(Item("Item" + std::to_string(i), i * 100));
	}

	itemInventory->PrintAllItems();

	delete itemInventory;
	return 0;
}